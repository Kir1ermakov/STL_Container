Кирилл Ермаков Б82
st130061@gmail.com
STL-контейнер
# SkipList - STL-совместимый контейнер

Реализация контейнера Skip List (список с пропусками) в стиле STL для C++20.

## Требования

- C++20 или новее
- Компилятор с поддержкой концептов (GCC 10+, Clang 10+)
- Google Test (для запуска тестов)
- Doxygen (опционально, для генерации документации)


## Запуск тестов

```bash
make test
```

## Генерация документации

Для генерации Doxygen документации:

```bash
make docs
```

Для открытия документации в браузере:

```bash
make open-docs
```

Документация будет создана в директории `docs/html/`.

## Реализованные возможности

### Полная система итераторов

- `iterator` и `const_iterator` с поддержкой всех стандартных операций
- Поддержка `iterator_traits` для совместимости со STL
- Операторы: `++`, `--`, `+`, `-`, `+=`, `-=`
- Операторы сравнения: `==`, `!=`, `<`, `>`, `<=`, `>=`
- Поддержка range-based for loops
- Совместимость со стандартными алгоритмами STL

### Поддержка стандартных концептов C++20

- Использование `std::totally_ordered<KeyType>` для ключей
- Поддержка стандартных типов и пользовательских типов с операторами сравнения

### Обработка ошибок

Иерархия исключений:

- `SkipListException` (базовый класс)
- `DuplicateKeyException` - дублирующийся ключ
- `KeyNotFoundException` - ключ не найден
- `EmptyListException` - попытка операции на пустом контейнере
- `InvalidIteratorException` - невалидный итератор

### Поддержка стандартных операторов

- `operator[]` - доступ по ключу
- `operator=` - присваивание
- Операторы итераторов
- `swap()` - обмен содержимого

## Основные методы

### Вставка и удаление

```cpp
SkipList<int, std::string> sl;

// Вставка (возвращает pair<iterator, bool>)
auto [it, inserted] = sl.insert(1, "one");

// Добавление (бросает исключение при дубликате)
sl.add(2, "two");

// Удаление по ключу
sl.erase(1);

// Удаление по итератору
auto it = sl.find(2);
sl.erase(it);
```

### Доступ к элементам

```cpp
// Оператор []
std::string value = sl[1];

// Метод at() с проверкой
try {
    value = sl.at(1);
} catch (const KeyNotFoundException& e) {
    // обработка ошибки
}

// Проверка наличия
if (sl.contains(1)) {
    // ...
}
```

### Итераторы

```cpp
// Обычная итерация
for (auto it = sl.begin(); it != sl.end(); ++it) {
    std::cout << it.key() << " -> " << it.value() << std::endl;
}

// Range-based for
for (const auto& [key, value] : sl) {
    std::cout << key << " -> " << value << std::endl;
}

// Обратная итерация
auto it = sl.end();
--it;
while (it != sl.end()) {
    // ...
    if (it == sl.begin()) break;
    --it;
}
```

### STL алгоритмы

```cpp
// Поиск
auto it = std::find_if(sl.begin(), sl.end(), 
    [](const auto& pair) { return pair.second == "target"; });

// Подсчет
int count = std::count_if(sl.begin(), sl.end(),
    [](const auto& pair) { return pair.first > 10; });

// Преобразование
std::for_each(sl.begin(), sl.end(),
    [](auto& pair) { pair.second += " modified"; });
```

## Параметры конструктора

```cpp
SkipList(size_t maxLevel = 16, double skipProbability = 0.5)
```

- `maxLevel` - максимальный уровень списка (по умолчанию 16)
- `skipProbability` - вероятность повышения уровня (по умолчанию 0.5)

## Производительность

Skip List обеспечивает следующие временные сложности:

- Вставка: O(log n) в среднем
- Поиск: O(log n) в среднем
- Удаление: O(log n) в среднем
- Итерация: O(n)

## Структура проекта

```
.
├── SkipList.h              # Основной заголовочный файл
├── test_skiplist_gtest.cpp # Тестовый файл (Google Test)
├── Makefile                # Файл сборки
├── Doxyfile                # Конфигурация Doxygen
├── README.md               # Документация
└── docs/                   # Сгенерированная документация
    ├── html/               # HTML документация
    └── latex/              # LaTeX документация
```

## Пример использования

```cpp
#include "SkipList.h"
#include <iostream>

int main() {
    SkipList<int, std::string> sl;
    
    // Вставка элементов
    sl.insert(3, "three");
    sl.insert(1, "one");
    sl.insert(2, "two");
    
    // Итерация
    for (const auto& [key, value] : sl) {
        std::cout << key << ": " << value << std::endl;
    }
    
    // Поиск
    auto it = sl.find(2);
    if (it != sl.end()) {
        std::cout << "Found: " << it.value() << std::endl;
    }
    
    return 0;
}
```

## Дополнительная информация

Подробная API документация доступна после генерации через Doxygen:

```bash
make docs
make open-docs
```
