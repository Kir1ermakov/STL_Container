/**
 * @file SkipList.h
 * @brief STL-совместимый контейнер Skip List (список с пропусками)
 * 
 * Реализация контейнера Skip List в стиле STL для C++20.
 * Обеспечивает O(log n) среднюю сложность для вставки, поиска и удаления.
 * 
 * @author STL Container Project
 * @date 2024
 * @version 1.0
 */

#ifndef SKIPLIST_H
#define SKIPLIST_H

#include <vector>
#include <stdexcept>
#include <random>
#include <iterator>
#include <concepts>
#include <cstddef>
#include <algorithm>
#include <type_traits>

/**
 * @brief Базовое исключение для всех исключений SkipList
 * 
 * Все исключения, выбрасываемые контейнером SkipList, наследуются от этого класса.
 */
class SkipListException : public std::runtime_error {
public:
    explicit SkipListException(const std::string& message) 
        : std::runtime_error(message) {}
};

/**
 * @brief Исключение, выбрасываемое при попытке добавить дублирующийся ключ
 * 
 * Выбрасывается методом add() при попытке вставить ключ, который уже существует в контейнере.
 */
class DuplicateKeyException : public SkipListException {
public:
    explicit DuplicateKeyException(const std::string& message = "Not unique key!")
        : SkipListException(message) {}
};

/**
 * @brief Исключение, выбрасываемое при отсутствии ключа
 * 
 * Выбрасывается при попытке доступа к несуществующему ключу через operator[] или at().
 */
class KeyNotFoundException : public SkipListException {
public:
    explicit KeyNotFoundException(const std::string& message = "No pair for this key!")
        : SkipListException(message) {}
};

/**
 * @brief Исключение, выбрасываемое при операциях с пустым контейнером
 * 
 * Выбрасывается при попытке выполнить операцию, требующую наличия элементов в пустом контейнере.
 */
class EmptyListException : public SkipListException {
public:
    explicit EmptyListException(const std::string& message = "List is empty!")
        : SkipListException(message) {}
};

/**
 * @brief Исключение, выбрасываемое при работе с невалидным итератором
 * 
 * Выбрасывается при попытке разыменования или доступа к данным невалидного итератора.
 */
class InvalidIteratorException : public SkipListException {
public:
    explicit InvalidIteratorException(const std::string& message = "Invalid iterator!")
        : SkipListException(message) {}
};

/**
 * @brief STL-совместимый контейнер Skip List
 * 
 * @tparam KeyType Тип ключа (должен поддерживать операторы сравнения)
 * @tparam ValueType Тип значения
 * 
 * @requires KeyType должен удовлетворять концепту std::totally_ordered
 * 
 * Skip List - это вероятностная структура данных, которая позволяет
 * эффективно выполнять операции поиска, вставки и удаления за O(log n)
 * в среднем случае. Контейнер поддерживает полную систему итераторов STL
 * и совместим со стандартными алгоритмами.
 * 
 * @note Все операции с итераторами соответствуют стандартам C++20
 * @note Контейнер поддерживает range-based for loops
 * @note Итераторы инвалидируются при изменении контейнера
 * 
 * @example
 * @code
 * SkipList<int, std::string> sl;
 * sl.insert(1, "one");
 * sl.insert(2, "two");
 * 
 * // Итерация
 * for (const auto& [key, value] : sl) {
 *     std::cout << key << ": " << value << std::endl;
 * }
 * 
 * // Поиск
 * auto it = sl.find(1);
 * if (it != sl.end()) {
 *     std::cout << "Found: " << it.value() << std::endl;
 * }
 * @endcode
 */
template <typename KeyType, typename ValueType>
requires std::totally_ordered<KeyType>
class SkipList {
private:
    // Внутренняя структура узла
    struct Node {
        KeyType key;
        ValueType value;
        Node* prev;
        std::vector<Node*> next;
        
        Node(const KeyType& k, const ValueType& v, Node* p, size_t level)
            : key(k), value(v), prev(p), next(level + 1, nullptr) {}
        
        explicit Node(size_t level) 
            : prev(nullptr), next(level + 1, nullptr) {}
        
        ~Node() {
            // Связи обновляются в erase перед удалением
        }
        
        Node* previousOnLevel(size_t level) const {
            if (!this) return nullptr;
            Node* current = prev;
            while (current && current->next.size() < level + 1) {
                current = current->prev;
            }
            return current;
        }
        
        Node* nextOnLevel(size_t level) const {
            if (!this || level == 0) return nullptr;
            if (next.size() < level) return nullptr;
            Node* current = next[level - 1];
            while (current && current->next.size() < level + 1) {
                if (current->next.size() < level) break;
                current = current->next[level - 1];
            }
            return current;
        }
    };
    
    size_t maxLevel;
    double skipProbability;
    Node head;
    size_t elementCount;
    mutable std::mt19937 rng;
    
    // Найти узлы для обновления при вставке/удалении
    void findUpdateNodes(const KeyType& key, std::vector<Node*>& update) const {
        update.resize(maxLevel + 1);
        Node* current = const_cast<Node*>(&head);
        
        for (int level = static_cast<int>(maxLevel); level >= 0; --level) {
            while (current->next[level] && current->next[level]->key < key) {
                current = current->next[level];
            }
            update[level] = current;
        }
    }
    
    // Найти узел, перед которым нужно вставить новый элемент
    Node* findInsertPosition(const KeyType& key) const {
        Node* current = const_cast<Node*>(&head);
        
        for (int level = static_cast<int>(maxLevel); level >= 0; --level) {
            while (current->next[level] && current->next[level]->key < key) {
                current = current->next[level];
            }
        }
        return current;
    }
    
    // Найти узел по ключу
    Node* findNode(const KeyType& key) const {
        Node* prev = findInsertPosition(key);
        Node* current = prev->next[0];
        if (current && current->key == key) {
            return current;
        }
        return nullptr;
    }
    
    // Генерация случайного уровня для нового узла
    size_t generateLevel() {
        size_t level = 0;
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        while (dist(rng) < skipProbability && level < maxLevel) {
            ++level;
        }
        return level;
    }

public:
    /**
     * @brief Итератор для SkipList
     * 
     * Полностью совместим со стандартными итераторами STL.
     * Поддерживает bidirectional iterator концепт C++20.
     * 
     * @note Итератор инвалидируется при изменении контейнера
     * @note Поддерживает все стандартные операции: ++, --, +, -, +=, -=
     */
    class iterator {
    private:
        SkipList* container;
        Node* node;
        
        friend class SkipList;
        
    public:
        // Iterator traits для совместимости со STL
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = std::pair<const KeyType, ValueType>;
        using difference_type = std::ptrdiff_t;
        using pointer = value_type*;
        using reference = value_type&;
        
        iterator() : container(nullptr), node(nullptr) {}
        
        iterator(SkipList* cont, Node* n) : container(cont), node(n) {}
        
        iterator(const iterator& other) 
            : container(other.container), node(other.node) {}
        
        iterator& operator=(const iterator& other) {
            if (this != &other) {
                container = other.container;
                node = other.node;
            }
            return *this;
        }
        
        // Операторы разыменования
        value_type operator*() const {
            if (!node || !container) {
                throw InvalidIteratorException("Dereferencing invalid iterator!");
            }
            return std::make_pair(std::cref(node->key), std::ref(node->value));
        }
        
        value_type* operator->() const {
            if (!node || !container) {
                throw InvalidIteratorException("Accessing invalid iterator!");
            }
            // Возвращаем временный объект, так как value_type не может быть указателем
            static thread_local value_type temp;
            temp = std::make_pair(std::cref(node->key), std::ref(node->value));
            return &temp;
        }
        
        // Префиксные операторы
        iterator& operator++() {
            if (node) {
                node = node->next[0];
            }
            return *this;
        }
        
        iterator& operator--() {
            if (!container) {
                return *this;
            }
            if (!node) {
                // Если мы в end(), находим последний элемент
                Node* last = container->head.next[0];
                if (last) {
                    while (last->next[0]) {
                        last = last->next[0];
                    }
                    node = last;
                }
            } else if (node == container->head.next[0]) {
                // Если мы в begin(), переходим в end()
                node = nullptr;
            } else {
                node = node->prev;
            }
            return *this;
        }
        
        // Постфиксные операторы
        iterator operator++(int) {
            iterator temp = *this;
            ++(*this);
            return temp;
        }
        
        iterator operator--(int) {
            iterator temp = *this;
            --(*this);
            return temp;
        }
        
        // Операторы сравнения
        bool operator==(const iterator& other) const {
            return container == other.container && node == other.node;
        }
        
        bool operator!=(const iterator& other) const {
            return !(*this == other);
        }
        
        // Операторы арифметики
        iterator& operator+=(difference_type n) {
            if (n > 0) {
                for (difference_type i = 0; i < n && node; ++i) {
                    node = node->next[0];
                }
            } else if (n < 0) {
                for (difference_type i = 0; i > n && node; --i) {
                    if (node == container->head.next[0]) {
                        node = nullptr;
                        break;
                    }
                    node = node->prev;
                }
            }
            return *this;
        }
        
        iterator& operator-=(difference_type n) {
            return *this += (-n);
        }
        
        iterator operator+(difference_type n) const {
            iterator result = *this;
            return result += n;
        }
        
        iterator operator-(difference_type n) const {
            iterator result = *this;
            return result -= n;
        }
        
        difference_type operator-(const iterator& other) const {
            if (container != other.container) {
                throw InvalidIteratorException("Iterators from different containers!");
            }
            difference_type count = 0;
            Node* current = node;
            while (current && current != other.node) {
                current = current->prev;
                ++count;
            }
            if (current == other.node) {
                return count;
            }
            current = other.node;
            count = 0;
            while (current && current != node) {
                current = current->next[0];
                --count;
            }
            return count;
        }
        
        // Оператор сравнения для упорядочения
        bool operator<(const iterator& other) const {
            if (container != other.container) return false;
            if (!node) return false;
            if (!other.node) return true;
            return node->key < other.node->key;
        }
        
        bool operator>(const iterator& other) const {
            return other < *this;
        }
        
        bool operator<=(const iterator& other) const {
            return !(other < *this);
        }
        
        bool operator>=(const iterator& other) const {
            return !(*this < other);
        }
        
        // Явное преобразование в bool
        explicit operator bool() const {
            return node != nullptr && container != nullptr;
        }
        
        // Получить ключ и значение отдельно
        const KeyType& key() const {
            if (!node) {
                throw InvalidIteratorException("Accessing key of invalid iterator!");
            }
            return node->key;
        }
        
        ValueType& value() {
            if (!node) {
                throw InvalidIteratorException("Accessing value of invalid iterator!");
            }
            return node->value;
        }
    };
    
    // Const итератор
    class const_iterator {
    private:
        const SkipList* container;
        const Node* node;
        
        friend class SkipList;
        
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = std::pair<const KeyType, const ValueType>;
        using difference_type = std::ptrdiff_t;
        using pointer = const value_type*;
        using reference = const value_type&;
        
        const_iterator() : container(nullptr), node(nullptr) {}
        
        const_iterator(const SkipList* cont, const Node* n) 
            : container(cont), node(n) {}
        
        const_iterator(const const_iterator& other) 
            : container(other.container), node(other.node) {}
        
        const_iterator(const iterator& other) 
            : container(other.container), node(other.node) {}
        
        const_iterator& operator=(const const_iterator& other) {
            if (this != &other) {
                container = other.container;
                node = other.node;
            }
            return *this;
        }
        
        const value_type operator*() const {
            if (!node || !container) {
                throw InvalidIteratorException("Dereferencing invalid iterator!");
            }
            return std::make_pair(std::cref(node->key), std::cref(node->value));
        }
        
        const value_type* operator->() const {
            if (!node || !container) {
                throw InvalidIteratorException("Accessing invalid iterator!");
            }
            static thread_local value_type temp;
            temp = std::make_pair(std::cref(node->key), std::cref(node->value));
            return &temp;
        }
        
        const_iterator& operator++() {
            if (node) {
                node = node->next[0];
            }
            return *this;
        }
        
        const_iterator& operator--() {
            if (!container) {
                return *this;
            }
            if (!node) {
                // Если мы в end(), находим последний элемент
                const Node* last = container->head.next[0];
                if (last) {
                    while (last->next[0]) {
                        last = last->next[0];
                    }
                    node = last;
                }
            } else if (node == container->head.next[0]) {
                // Если мы в begin(), переходим в end()
                node = nullptr;
            } else {
                node = node->prev;
            }
            return *this;
        }
        
        const_iterator operator++(int) {
            const_iterator temp = *this;
            ++(*this);
            return temp;
        }
        
        const_iterator operator--(int) {
            const_iterator temp = *this;
            --(*this);
            return temp;
        }
        
        bool operator==(const const_iterator& other) const {
            return container == other.container && node == other.node;
        }
        
        bool operator!=(const const_iterator& other) const {
            return !(*this == other);
        }
        
        explicit operator bool() const {
            return node != nullptr && container != nullptr;
        }
        
        const KeyType& key() const {
            if (!node) {
                throw InvalidIteratorException("Accessing key of invalid iterator!");
            }
            return node->key;
        }
        
        const ValueType& value() const {
            if (!node) {
                throw InvalidIteratorException("Accessing value of invalid iterator!");
            }
            return node->value;
        }
    };
    
    /**
     * @brief Конструктор SkipList
     * 
     * @param maxLevel Максимальный уровень списка (по умолчанию 16)
     * @param skipProb Вероятность повышения уровня (0 < skipProb < 1, по умолчанию 0.5)
     * 
     * @throws std::invalid_argument если skipProb не в диапазоне (0, 1)
     * 
     * @note Больший maxLevel увеличивает скорость поиска, но требует больше памяти
     * @note skipProb влияет на баланс между скоростью и использованием памяти
     */
    explicit SkipList(size_t maxLevel = 16, double skipProb = 0.5)
        : maxLevel(maxLevel), skipProbability(skipProb), 
          head(maxLevel), elementCount(0), rng(std::random_device{}()) {
        if (skipProb <= 0.0 || skipProb >= 1.0) {
            throw std::invalid_argument("Skip probability must be in (0, 1)");
        }
    }
    
    /**
     * @brief Деструктор
     * 
     * Автоматически очищает все элементы контейнера.
     */
    ~SkipList() {
        clear();
    }
    
    /**
     * @brief Копирующий конструктор
     * 
     * @param other Контейнер для копирования
     * 
     * Создает копию контейнера со всеми элементами.
     */
    SkipList(const SkipList& other)
        : maxLevel(other.maxLevel), skipProbability(other.skipProbability),
          head(maxLevel), elementCount(0), rng(std::random_device{}()) {
        for (const auto& pair : other) {
            insert(pair.first, pair.second);
        }
    }
    
    /**
     * @brief Оператор присваивания
     * 
     * @param other Контейнер для копирования
     * @return Ссылка на текущий контейнер
     * 
     * Копирует содержимое другого контейнера в текущий.
     */
    SkipList& operator=(const SkipList& other) {
        if (this != &other) {
            clear();
            maxLevel = other.maxLevel;
            skipProbability = other.skipProbability;
            for (const auto& pair : other) {
                insert(pair.first, pair.second);
            }
        }
        return *this;
    }
    
    /**
     * @brief Возвращает итератор на первый элемент
     * @return iterator указывающий на первый элемент
     */
    iterator begin() {
        return iterator(this, head.next[0]);
    }
    
    /**
     * @brief Возвращает итератор на элемент после последнего
     * @return iterator указывающий на end()
     */
    iterator end() {
        return iterator(this, nullptr);
    }
    
    /**
     * @brief Возвращает const итератор на первый элемент
     * @return const_iterator указывающий на первый элемент
     */
    const_iterator begin() const {
        return const_iterator(this, head.next[0]);
    }
    
    /**
     * @brief Возвращает const итератор на элемент после последнего
     * @return const_iterator указывающий на end()
     */
    const_iterator end() const {
        return const_iterator(this, nullptr);
    }
    
    /**
     * @brief Возвращает const итератор на первый элемент
     * @return const_iterator указывающий на первый элемент
     */
    const_iterator cbegin() const {
        return const_iterator(this, head.next[0]);
    }
    
    /**
     * @brief Возвращает const итератор на элемент после последнего
     * @return const_iterator указывающий на end()
     */
    const_iterator cend() const {
        return const_iterator(this, nullptr);
    }
    
    /**
     * @brief Вставляет элемент в контейнер
     * 
     * @param key Ключ элемента
     * @param value Значение элемента
     * @return std::pair<iterator, bool> где:
     *         - iterator указывает на вставленный/обновленный элемент
     *         - bool = true если элемент был вставлен, false если обновлен
     * 
     * @note Если ключ уже существует, значение обновляется
     * @note Сложность: O(log n) в среднем
     * 
     * @example
     * @code
     * auto [it, inserted] = sl.insert(1, "one");
     * if (inserted) {
     *     std::cout << "Element inserted" << std::endl;
     * }
     * @endcode
     */
    std::pair<iterator, bool> insert(const KeyType& key, const ValueType& value) {
        std::vector<Node*> update(maxLevel + 1);
        findUpdateNodes(key, update);
        
        Node* next = update[0]->next[0];
        
        if (next && next->key == key) {
            // Ключ уже существует - обновляем значение
            next->value = value;
            return std::make_pair(iterator(this, next), false);
        }
        
        size_t level = generateLevel();
        Node* newNode = new Node(key, value, update[0], level);
        
        // Обновляем связи на всех уровнях
        for (size_t i = 0; i <= level && i <= maxLevel; ++i) {
            // Убеждаемся, что update[i] имеет достаточный уровень
            while (update[i]->next.size() < i + 1) {
                // Расширяем вектор next для update[i]
                update[i]->next.resize(i + 1, nullptr);
            }
            newNode->next[i] = update[i]->next[i];
            update[i]->next[i] = newNode;
        }
        
        // Обновляем prev для следующего узла
        if (newNode->next[0]) {
            newNode->next[0]->prev = newNode;
        }
        
        ++elementCount;
        return std::make_pair(iterator(this, newNode), true);
    }
    
    /**
     * @brief Добавляет элемент в контейнер
     * 
     * @param key Ключ элемента
     * @param value Значение элемента
     * 
     * @throws DuplicateKeyException если ключ уже существует
     * 
     * @note Отличается от insert() тем, что бросает исключение при дубликате
     * @note Сложность: O(log n) в среднем
     */
    void add(const KeyType& key, const ValueType& value) {
        auto result = insert(key, value);
        if (!result.second) {
            throw DuplicateKeyException();
        }
    }
    
    /**
     * @brief Удаляет элемент по ключу
     * 
     * @param key Ключ элемента для удаления
     * 
     * @throws KeyNotFoundException если ключ не найден
     * @throws EmptyListException если контейнер пуст
     * 
     * @note Сложность: O(log n) в среднем
     */
    void erase(const KeyType& key) {
        if (empty()) {
            throw EmptyListException();
        }
        
        std::vector<Node*> update(maxLevel + 1);
        findUpdateNodes(key, update);
        
        Node* node = update[0]->next[0];
        if (!node || node->key != key) {
            throw KeyNotFoundException();
        }
        
        // Обновляем связи на всех уровнях
        size_t nodeLevel = node->next.size() - 1;
        for (size_t i = 0; i <= nodeLevel && i <= maxLevel; ++i) {
            // Убеждаемся, что update[i] имеет достаточный уровень
            if (update[i]->next.size() < i + 1) {
                update[i]->next.resize(i + 1, nullptr);
            }
            // update[i] должен указывать на node или на узел перед ним
            // Если update[i]->next[i] == node, обновляем напрямую
            if (update[i]->next[i] == node) {
                update[i]->next[i] = node->next[i];
            } else {
                // Ищем узел, который указывает на node на уровне i
                // Начинаем с предыдущего узла на уровне i
                Node* current = update[i];
                // Идем вперед, пока не найдем node или не выйдем за пределы
                while (current && current->next.size() > i && current->next[i] && 
                       current->next[i]->key <= key) {
                    if (current->next[i] == node) {
                        current->next[i] = node->next[i];
                        break;
                    }
                    current = current->next[i];
                }
            }
        }
        
        // Обновляем prev для следующего узла
        if (node->next[0]) {
            node->next[0]->prev = node->prev;
        }
        
        delete node;
        --elementCount;
    }
    
    /**
     * @brief Удаляет элемент по итератору
     * 
     * @param pos Итератор указывающий на элемент для удаления
     * @return iterator указывающий на элемент после удаленного
     * 
     * @note Если pos == end(), возвращает end()
     * @note Сложность: O(log n) в среднем
     */
    iterator erase(iterator pos) {
        if (pos == end()) {
            return end();
        }
        
        KeyType key = pos.key();
        iterator next = pos;
        ++next;
        
        erase(key);
        
        return next;
    }
    
    /**
     * @brief Находит элемент по ключу
     * 
     * @param key Ключ для поиска
     * @return iterator указывающий на найденный элемент, или end() если не найден
     * 
     * @note Сложность: O(log n) в среднем
     */
    iterator find(const KeyType& key) {
        Node* node = findNode(key);
        return iterator(this, node);
    }
    
    /**
     * @brief Находит элемент по ключу (const версия)
     * 
     * @param key Ключ для поиска
     * @return const_iterator указывающий на найденный элемент, или end() если не найден
     * 
     * @note Сложность: O(log n) в среднем
     */
    const_iterator find(const KeyType& key) const {
        const Node* node = const_cast<SkipList*>(this)->findNode(key);
        return const_iterator(this, node);
    }
    
    /**
     * @brief Оператор доступа по ключу
     * 
     * @param key Ключ элемента
     * @return Ссылка на значение элемента
     * 
     * @throws KeyNotFoundException если ключ не найден
     * @throws EmptyListException если контейнер пуст
     * 
     * @note Сложность: O(log n) в среднем
     */
    ValueType& operator[](const KeyType& key) {
        Node* node = findNode(key);
        if (!node) {
            if (empty()) {
                throw EmptyListException();
            }
            throw KeyNotFoundException();
        }
        return node->value;
    }
    
    /**
     * @brief Оператор доступа по ключу (const версия)
     * 
     * @param key Ключ элемента
     * @return Константная ссылка на значение элемента
     * 
     * @throws KeyNotFoundException если ключ не найден
     * @throws EmptyListException если контейнер пуст
     */
    const ValueType& operator[](const KeyType& key) const {
        return const_cast<SkipList*>(this)->operator[](key);
    }
    
    /**
     * @brief Доступ к элементу по ключу с проверкой
     * 
     * @param key Ключ элемента
     * @return Ссылка на значение элемента
     * 
     * @throws KeyNotFoundException если ключ не найден
     * 
     * @note Отличается от operator[] тем, что всегда бросает исключение при отсутствии ключа
     * @note Сложность: O(log n) в среднем
     */
    ValueType& at(const KeyType& key) {
        Node* node = findNode(key);
        if (!node) {
            throw KeyNotFoundException();
        }
        return node->value;
    }
    
    /**
     * @brief Доступ к элементу по ключу с проверкой (const версия)
     * 
     * @param key Ключ элемента
     * @return Константная ссылка на значение элемента
     * 
     * @throws KeyNotFoundException если ключ не найден
     */
    const ValueType& at(const KeyType& key) const {
        return const_cast<SkipList*>(this)->at(key);
    }
    
    /**
     * @brief Проверяет наличие ключа в контейнере
     * 
     * @param key Ключ для проверки
     * @return true если ключ найден, false иначе
     * 
     * @note Сложность: O(log n) в среднем
     */
    bool contains(const KeyType& key) const {
        return findNode(key) != nullptr;
    }
    
    /**
     * @brief Возвращает количество элементов в контейнере
     * 
     * @return Количество элементов
     * 
     * @note Сложность: O(1)
     */
    size_t size() const {
        return elementCount;
    }
    
    /**
     * @brief Проверяет, пуст ли контейнер
     * 
     * @return true если контейнер пуст, false иначе
     * 
     * @note Сложность: O(1)
     */
    bool empty() const {
        return elementCount == 0;
    }
    
    /**
     * @brief Очищает контейнер, удаляя все элементы
     * 
     * @note Сложность: O(n)
     */
    void clear() {
        Node* current = head.next[0];
        while (current) {
            Node* next = current->next[0];
            delete current;
            current = next;
        }
        
        for (size_t i = 0; i <= maxLevel; ++i) {
            head.next[i] = nullptr;
        }
        
        elementCount = 0;
    }
    
    /**
     * @brief Обменивает содержимое двух контейнеров
     * 
     * @param other Контейнер для обмена
     * 
     * @note Операция выполняется за O(1)
     * @note Итераторы остаются валидными после обмена
     */
    void swap(SkipList& other) noexcept {
        std::swap(maxLevel, other.maxLevel);
        std::swap(skipProbability, other.skipProbability);
        std::swap(elementCount, other.elementCount);
        std::swap(head.next, other.head.next);
        
        // Обновляем связи prev для всех узлов
        auto updatePrev = [](SkipList& sl) {
            Node* current = sl.head.next[0];
            Node* prev = &sl.head;
            while (current) {
                current->prev = prev;
                prev = current;
                current = current->next[0];
            }
        };
        
        updatePrev(*this);
        updatePrev(other);
    }
};

/**
 * @brief Глобальный оператор сложения для итератора SkipList
 * 
 * @tparam KeyType Тип ключа
 * @tparam ValueType Тип значения
 * @param n Смещение
 * @param it Итератор
 * @return Новый итератор, смещенный на n позиций
 * 
 * @note Позволяет использовать синтаксис: n + it
 */
template <typename KeyType, typename ValueType>
typename SkipList<KeyType, ValueType>::iterator operator+(
    typename SkipList<KeyType, ValueType>::iterator::difference_type n,
    const typename SkipList<KeyType, ValueType>::iterator& it) {
    return it + n;
}

/**
 * @brief Глобальная функция обмена для SkipList
 * 
 * @tparam KeyType Тип ключа
 * @tparam ValueType Тип значения
 * @param lhs Первый контейнер
 * @param rhs Второй контейнер
 * 
 * @note Вызывает метод swap() контейнера
 */
template <typename KeyType, typename ValueType>
void swap(SkipList<KeyType, ValueType>& lhs, SkipList<KeyType, ValueType>& rhs) noexcept {
    lhs.swap(rhs);
}

#endif // SKIPLIST_H

