#include "SkipList.h"
#include <gtest/gtest.h>
#include <string>
#include <algorithm>
#include <vector>

// Тестовый класс для базовых операций
class SkipListBasicTest : public ::testing::Test {
protected:
    void SetUp() override {
        sl.insert(1, "one");
        sl.insert(2, "two");
        sl.insert(3, "three");
    }
    
    SkipList<int, std::string> sl;
};

// Тест конструктора
TEST(SkipListTest, DefaultConstructor) {
    SkipList<int, std::string> sl;
    EXPECT_TRUE(sl.empty());
    EXPECT_EQ(sl.size(), 0);
}

// Тест вставки элементов
TEST_F(SkipListBasicTest, Insert) {
    EXPECT_EQ(sl.size(), 3);
    EXPECT_FALSE(sl.empty());
}

// Тест доступа по ключу
TEST_F(SkipListBasicTest, AccessOperator) {
    EXPECT_EQ(sl[1], "one");
    EXPECT_EQ(sl[2], "two");
    EXPECT_EQ(sl[3], "three");
}

// Тест метода at()
TEST_F(SkipListBasicTest, AtMethod) {
    EXPECT_EQ(sl.at(1), "one");
    EXPECT_EQ(sl.at(2), "two");
    EXPECT_EQ(sl.at(3), "three");
}

// Тест метода contains()
TEST_F(SkipListBasicTest, Contains) {
    EXPECT_TRUE(sl.contains(1));
    EXPECT_TRUE(sl.contains(2));
    EXPECT_TRUE(sl.contains(3));
    EXPECT_FALSE(sl.contains(4));
    EXPECT_FALSE(sl.contains(0));
}

// Тест поиска
TEST_F(SkipListBasicTest, Find) {
    auto it = sl.find(2);
    ASSERT_NE(it, sl.end());
    EXPECT_EQ(it.key(), 2);
    EXPECT_EQ(it.value(), "two");
    
    auto it_not_found = sl.find(999);
    EXPECT_EQ(it_not_found, sl.end());
}

// Тест итераторов - прямая итерация
TEST(SkipListTest, IteratorForward) {
    SkipList<int, int> sl;
    for (int i = 1; i <= 10; ++i) {
        sl.insert(i, i * 10);
    }
    
    int count = 0;
    int expected_key = 1;
    for (auto it = sl.begin(); it != sl.end(); ++it) {
        EXPECT_EQ(it.key(), expected_key);
        EXPECT_EQ(it.value(), expected_key * 10);
        ++count;
        ++expected_key;
    }
    EXPECT_EQ(count, 10);
}

// Тест range-based for
TEST(SkipListTest, RangeBasedFor) {
    SkipList<int, int> sl;
    for (int i = 1; i <= 10; ++i) {
        sl.insert(i, i * 10);
    }
    
    int count = 0;
    int expected_key = 1;
    for (const auto& pair : sl) {
        EXPECT_EQ(pair.first, expected_key);
        EXPECT_EQ(pair.second, expected_key * 10);
        ++count;
        ++expected_key;
    }
    EXPECT_EQ(count, 10);
}

// Тест обратной итерации
TEST(SkipListTest, IteratorReverse) {
    SkipList<int, int> sl;
    for (int i = 1; i <= 10; ++i) {
        sl.insert(i, i * 10);
    }
    
    int count = 0;
    int expected_key = 10;
    auto it = sl.end();
    --it; // переходим к последнему элементу
    while (it != sl.end()) {
        EXPECT_EQ(it.key(), expected_key);
        EXPECT_EQ(it.value(), expected_key * 10);
        ++count;
        if (it == sl.begin()) break;
        --it;
        --expected_key;
    }
    EXPECT_EQ(count, 10);
}

// Тест арифметики итераторов
TEST(SkipListTest, IteratorArithmetic) {
    SkipList<int, int> sl;
    for (int i = 1; i <= 10; ++i) {
        sl.insert(i, i * 10);
    }
    
    auto it1 = sl.begin();
    auto it2 = sl.begin();
    ++it2;
    ++it2;
    
    EXPECT_EQ(it2 - it1, 2);
    EXPECT_EQ(it1 + 2, it2);
    EXPECT_EQ(it2 - 2, it1);
    
    it1 += 3;
    EXPECT_EQ(it1.key(), 4);
    
    it1 -= 2;
    EXPECT_EQ(it1.key(), 2);
}

// Тест операторов сравнения итераторов
TEST(SkipListTest, IteratorComparison) {
    SkipList<int, int> sl;
    for (int i = 1; i <= 5; ++i) {
        sl.insert(i, i * 10);
    }
    
    auto it1 = sl.begin();
    auto it2 = sl.begin();
    ++it2;
    
    EXPECT_TRUE(it1 < it2);
    EXPECT_TRUE(it2 > it1);
    EXPECT_TRUE(it1 <= it2);
    EXPECT_TRUE(it2 >= it1);
    EXPECT_FALSE(it1 == it2);
    EXPECT_TRUE(it1 != it2);
}

// Тест STL алгоритмов - find_if
TEST(SkipListTest, STLFindIf) {
    SkipList<int, std::string> sl;
    sl.insert(3, "three");
    sl.insert(1, "one");
    sl.insert(2, "two");
    sl.insert(5, "five");
    sl.insert(4, "four");
    
    auto it = std::find_if(sl.begin(), sl.end(), 
        [](const auto& pair) { return pair.second == "three"; });
    ASSERT_NE(it, sl.end());
    EXPECT_EQ(it.key(), 3);
}

// Тест STL алгоритмов - count_if
TEST(SkipListTest, STLCountIf) {
    SkipList<int, std::string> sl;
    sl.insert(3, "three");
    sl.insert(1, "one");
    sl.insert(2, "two");
    sl.insert(5, "five");
    sl.insert(4, "four");
    
    int count = std::count_if(sl.begin(), sl.end(),
        [](const auto& pair) { return pair.first > 2; });
    EXPECT_EQ(count, 3);
}

// Тест STL алгоритмов - for_each
TEST(SkipListTest, STLForEach) {
    SkipList<int, int> sl;
    sl.insert(1, 10);
    sl.insert(2, 20);
    sl.insert(3, 30);
    
    int sum = 0;
    std::for_each(sl.begin(), sl.end(),
        [&sum](const auto& pair) { sum += pair.first; });
    EXPECT_EQ(sum, 6);
}

// Тест удаления по ключу
TEST(SkipListTest, EraseByKey) {
    SkipList<int, std::string> sl;
    sl.insert(1, "one");
    sl.insert(2, "two");
    sl.insert(3, "three");
    
    sl.erase(2);
    EXPECT_EQ(sl.size(), 2);
    EXPECT_FALSE(sl.contains(2));
    EXPECT_TRUE(sl.contains(1));
    EXPECT_TRUE(sl.contains(3));
}

// Тест удаления по итератору
TEST(SkipListTest, EraseByIterator) {
    SkipList<int, std::string> sl;
    sl.insert(1, "one");
    sl.insert(2, "two");
    sl.insert(3, "three");
    
    auto it = sl.find(1);
    ASSERT_NE(it, sl.end());
    sl.erase(it);
    
    EXPECT_EQ(sl.size(), 2);
    EXPECT_FALSE(sl.contains(1));
    EXPECT_TRUE(sl.contains(2));
    EXPECT_TRUE(sl.contains(3));
}

// Тест исключения при дубликате ключа
TEST(SkipListTest, DuplicateKeyException) {
    SkipList<int, std::string> sl;
    sl.insert(1, "one");
    
    EXPECT_THROW(sl.add(1, "duplicate"), DuplicateKeyException);
}

// Тест исключения при отсутствии ключа
TEST(SkipListTest, KeyNotFoundException) {
    SkipList<int, std::string> sl;
    sl.insert(1, "one");
    
    EXPECT_THROW(sl[999], KeyNotFoundException);
    EXPECT_THROW(sl.at(999), KeyNotFoundException);
    EXPECT_THROW(sl.erase(999), KeyNotFoundException);
}

// Тест исключения при пустом списке
TEST(SkipListTest, EmptyListException) {
    SkipList<int, std::string> emptySl;
    
    EXPECT_THROW(emptySl.erase(1), EmptyListException);
    EXPECT_THROW(emptySl[1], EmptyListException);
}

// Тест исключения при невалидном итераторе
TEST(SkipListTest, InvalidIteratorException) {
    SkipList<int, std::string> sl;
    auto it = sl.end();
    
    EXPECT_THROW(*it, InvalidIteratorException);
    EXPECT_THROW(it.key(), InvalidIteratorException);
    EXPECT_THROW(it.value(), InvalidIteratorException);
}

// Тест копирующего конструктора
TEST(SkipListTest, CopyConstructor) {
    SkipList<int, std::string> sl1;
    sl1.insert(1, "one");
    sl1.insert(2, "two");
    
    SkipList<int, std::string> sl2(sl1);
    EXPECT_EQ(sl2.size(), sl1.size());
    EXPECT_EQ(sl2[1], sl1[1]);
    EXPECT_EQ(sl2[2], sl1[2]);
    
    // Изменение оригинала не должно влиять на копию
    sl1.insert(3, "three");
    EXPECT_EQ(sl1.size(), 3);
    EXPECT_EQ(sl2.size(), 2);
}

// Тест оператора присваивания
TEST(SkipListTest, AssignmentOperator) {
    SkipList<int, std::string> sl1;
    sl1.insert(1, "one");
    sl1.insert(2, "two");
    
    SkipList<int, std::string> sl3;
    sl3 = sl1;
    EXPECT_EQ(sl3.size(), sl1.size());
    EXPECT_EQ(sl3[1], sl1[1]);
    EXPECT_EQ(sl3[2], sl1[2]);
}

// Тест метода swap
TEST(SkipListTest, Swap) {
    SkipList<int, std::string> sl1;
    sl1.insert(1, "one");
    sl1.insert(2, "two");
    
    SkipList<int, std::string> sl4;
    sl4.insert(3, "three");
    
    size_t size1 = sl1.size();
    size_t size2 = sl4.size();
    
    sl1.swap(sl4);
    
    EXPECT_EQ(sl1.size(), size2);
    EXPECT_EQ(sl4.size(), size1);
    EXPECT_TRUE(sl1.contains(3));
    EXPECT_TRUE(sl4.contains(1));
    EXPECT_TRUE(sl4.contains(2));
}

// Тест метода clear
TEST(SkipListTest, Clear) {
    SkipList<int, std::string> sl;
    sl.insert(1, "one");
    sl.insert(2, "two");
    sl.insert(3, "three");
    
    EXPECT_FALSE(sl.empty());
    sl.clear();
    EXPECT_TRUE(sl.empty());
    EXPECT_EQ(sl.size(), 0);
}

// Тест концептов - разные типы ключей
TEST(SkipListTest, ConceptsDifferentTypes) {
    SkipList<int, int> intSl;
    intSl.insert(1, 100);
    EXPECT_EQ(intSl.size(), 1);
    EXPECT_EQ(intSl[1], 100);
    
    SkipList<std::string, int> stringSl;
    stringSl.insert("key1", 1);
    EXPECT_EQ(stringSl.size(), 1);
    EXPECT_EQ(stringSl["key1"], 1);
    
    SkipList<double, std::string> doubleSl;
    doubleSl.insert(1.5, "value");
    EXPECT_EQ(doubleSl.size(), 1);
    EXPECT_EQ(doubleSl[1.5], "value");
}

// Тест большого набора данных
TEST(SkipListTest, LargeDataset) {
    SkipList<int, int> sl;
    const int N = 1000;
    
    // Вставка
    for (int i = 0; i < N; ++i) {
        sl.insert(i, i * 2);
    }
    
    EXPECT_EQ(sl.size(), N);
    
    // Поиск
    for (int i = 0; i < N; i += 100) {
        EXPECT_TRUE(sl.contains(i));
        EXPECT_EQ(sl[i], i * 2);
    }
    
    // Удаление
    for (int i = 0; i < N; i += 2) {
        sl.erase(i);
    }
    
    EXPECT_EQ(sl.size(), N / 2);
    
    // Проверка, что удаленные элементы отсутствуют
    for (int i = 0; i < N; i += 2) {
        EXPECT_FALSE(sl.contains(i));
    }
    
    // Проверка, что оставшиеся элементы присутствуют
    for (int i = 1; i < N; i += 2) {
        EXPECT_TRUE(sl.contains(i));
    }
}

// Тест вставки с обновлением значения
TEST(SkipListTest, InsertUpdateValue) {
    SkipList<int, std::string> sl;
    
    auto [it1, inserted1] = sl.insert(1, "one");
    EXPECT_TRUE(inserted1);
    EXPECT_EQ(sl[1], "one");
    
    auto [it2, inserted2] = sl.insert(1, "updated");
    EXPECT_FALSE(inserted2);
    EXPECT_EQ(sl[1], "updated");
}

// Тест const итератора
TEST(SkipListTest, ConstIterator) {
    SkipList<int, std::string> sl;
    sl.insert(1, "one");
    sl.insert(2, "two");
    
    const SkipList<int, std::string>& constSl = sl;
    
    int count = 0;
    for (auto it = constSl.begin(); it != constSl.end(); ++it) {
        ++count;
        // Проверяем, что можем читать, но не изменять
        const auto& key = it.key();
        const auto& value = it.value();
        EXPECT_GT(key, 0);
        EXPECT_FALSE(value.empty());
    }
    EXPECT_EQ(count, 2);
}

// Тест cbegin/cend
TEST(SkipListTest, ConstBeginEnd) {
    SkipList<int, std::string> sl;
    sl.insert(1, "one");
    sl.insert(2, "two");
    
    int count = 0;
    for (auto it = sl.cbegin(); it != sl.cend(); ++it) {
        ++count;
    }
    EXPECT_EQ(count, 2);
}

// Тест параметров конструктора
TEST(SkipListTest, ConstructorParameters) {
    SkipList<int, int> sl1(10, 0.25);
    EXPECT_TRUE(sl1.empty());
    
    SkipList<int, int> sl2(5, 0.75);
    EXPECT_TRUE(sl2.empty());
}

// Тест некорректных параметров конструктора
TEST(SkipListTest, InvalidConstructorParameters) {
    using IntSkipList = SkipList<int, int>;
    
    EXPECT_THROW(IntSkipList(10, 0.0), std::invalid_argument);
    EXPECT_THROW(IntSkipList(10, 1.0), std::invalid_argument);
    EXPECT_THROW(IntSkipList(10, -0.5), std::invalid_argument);
    EXPECT_THROW(IntSkipList(10, 1.5), std::invalid_argument);
}

// Главная функция для запуска тестов
int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

