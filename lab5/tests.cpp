#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "binary_tree.h"
#include "car.h"
#include "criteria.h"
#include "specific_criteria.h"
#include "selection.h"

namespace {
    // Вспомогательная функция для извлечения объёмов из Selection
    std::vector<double> extract_volumes(const Selection& sel) {
        std::vector<double> result;
        result.reserve(sel.size());
        for (std::size_t i = 0; i < sel.size(); ++i) {
            if (auto ptr = sel[i].lock()) {
                result.push_back(ptr->volume());
            }
        }
        return result;
    }
} // namespace

// Фикстура гарантирует, что перед каждым тестом и после него нет утечек экземпляров Car
class CarTreeTest : public ::testing::Test {
protected:
    void SetUp() override {
        ASSERT_EQ(Car::alive_count(), 0u);
    }

    void TearDown() override {
        EXPECT_EQ(Car::alive_count(), 0u);
    }
};

// 1. Вставка элементов и отказ при дубликате ключа
TEST_F(CarTreeTest, InsertAndRejectDuplicateKey) {
    BinaryTree tree;
    EXPECT_EQ(tree.size(), 0u);

    EXPECT_TRUE(tree.insert(Car("Toyota", "Camry", 2.5, 8.5)));
    EXPECT_TRUE(tree.insert(Car("BMW", "320i", 2.0, 7.2)));
    EXPECT_TRUE(tree.insert(Car("Audi", "A6", 3.0, 9.8)));
    EXPECT_EQ(tree.size(), 3u);

    // Дубликат по ключу (объём 2.0), несмотря на другую марку и расход
    EXPECT_FALSE(tree.insert(Car("Mazda", "3", 2.0, 6.9)));
    EXPECT_EQ(tree.size(), 3u);

    // Убеждаемся, что старая запись не перезаписалась
    auto found = tree.find(Car(2.0)).lock();
    ASSERT_NE(found, nullptr);
    EXPECT_EQ(found->brand(), "BMW");
}

// 2. Поиск по эталону ключа: существующего, отсутствующего и удалённого элемента
TEST_F(CarTreeTest, FindExistingMissingAndRemoved) {
    BinaryTree tree;
    tree.insert(Car("Honda", "Civic", 1.8, 6.8));
    tree.insert(Car("Subaru", "Outback", 2.5, 9.1));

    // Поиск существующего по эталону (задан только объём)
    auto found = tree.find(Car(1.8));
    EXPECT_FALSE(found.expired());
    if (auto sp = found.lock()) {
        EXPECT_EQ(sp->brand(), "Honda");
        EXPECT_EQ(sp->model(), "Civic");
        EXPECT_DOUBLE_EQ(sp->consumption(), 6.8);
    }

    // Поиск отсутствующего
    auto missing = tree.find(Car(4.2));
    EXPECT_TRUE(missing.expired());

    // Поиск после удаления
    EXPECT_TRUE(tree.remove(Car(1.8)));
    EXPECT_TRUE(tree.find(Car(1.8)).expired());
}

// 3. Высота пустого дерева, дерева из одного элемента и сбалансированного/вытянутого дерева
TEST_F(CarTreeTest, HeightCalculation) {
    BinaryTree tree;
    EXPECT_EQ(tree.height(), 0u);

    tree.insert(Car("Kia", "Rio", 1.6, 6.5));
    EXPECT_EQ(tree.height(), 1u);

    tree.insert(Car("Hyundai", "Solaris", 1.4, 6.1));
    tree.insert(Car("Skoda", "Octavia", 1.8, 7.0));
    EXPECT_EQ(tree.height(), 2u);

    tree.insert(Car("Ford", "Mustang", 5.0, 14.5));
    EXPECT_EQ(tree.height(), 3u);
}

// 4. Симметричный обход даёт строго неубывающую (возрастающую) последовательность ключей
TEST_F(CarTreeTest, InOrderTraversalSortedByVolume) {
    BinaryTree tree;
    tree.insert(Car("A", "M1", 2.5, 8.0));
    tree.insert(Car("B", "M2", 1.4, 6.0));
    tree.insert(Car("C", "M3", 3.5, 11.0));
    tree.insert(Car("D", "M4", 1.8, 7.0));
    tree.insert(Car("E", "M5", 2.0, 7.5));

    AllCriteria all;
    Selection sel = tree.select(all);

    std::vector<double> expected = {1.4, 1.8, 2.0, 2.5, 3.5};
    EXPECT_EQ(extract_volumes(sel), expected);
}

// 5. Удаление во всех трёх случаях: лист, узел с одним ребёнком, узел с двумя детьми
TEST_F(CarTreeTest, RemoveAllThreeCases) {
    BinaryTree tree;
    // Структура дерева:
    //        2.0
    //       /   \
    //     1.4   3.0
    //       \   / \
    //      1.6 2.5 4.0
    tree.insert(Car("Root", "M", 2.0, 7.5));
    tree.insert(Car("Left", "M", 1.4, 6.0));
    tree.insert(Car("LeftRight", "M", 1.6, 6.5));
    tree.insert(Car("Right", "M", 3.0, 9.5));
    tree.insert(Car("RightLeft", "M", 2.5, 8.5));
    tree.insert(Car("RightRight", "M", 4.0, 12.0));
    ASSERT_EQ(tree.size(), 6u);

    // Случай 1: удаление листа (4.0)
    EXPECT_TRUE(tree.remove(Car(4.0)));
    EXPECT_EQ(tree.size(), 5u);
    EXPECT_TRUE(tree.find(Car(4.0)).expired());

    // Случай 2: удаление узла с одним ребёнком (1.4 имеет только правого ребёнка 1.6)
    EXPECT_TRUE(tree.remove(Car(1.4)));
    EXPECT_EQ(tree.size(), 4u);
    EXPECT_TRUE(tree.find(Car(1.4)).expired());
    EXPECT_FALSE(tree.find(Car(1.6)).expired());

    // Случай 3: удаление узла с двумя детьми (корень 2.0 имеет левое 1.6 и правое 3.0)
    EXPECT_TRUE(tree.remove(Car(2.0)));
    EXPECT_EQ(tree.size(), 3u);
    EXPECT_TRUE(tree.find(Car(2.0)).expired());

    // Удаление несуществующего элемента
    EXPECT_FALSE(tree.remove(Car(9.9)));
    EXPECT_EQ(tree.size(), 3u);

    // Проверка сохранения инварианта BST после всех удалений
    AllCriteria all;
    std::vector<double> expected = {1.6, 2.5, 3.0};
    EXPECT_EQ(extract_volumes(tree.select(all)), expected);
}

// 6. Выборка по критерию варианта 9: объём в [lo, hi) и расход < max
TEST_F(CarTreeTest, SelectByVariant9Criteria) {
    BinaryTree tree;
    // Граничные значения для [1.6, 2.5) и расход < 8.5:
    tree.insert(Car("Car1", "LowVol", 1.5, 6.0)); // Не подходит: объём < 1.6
    tree.insert(Car("Car2", "LeftBound", 1.6, 7.0)); // Подходит: 1.6 входит в [1.6, 2.5), 7.0 < 8.5
    tree.insert(Car("Car3", "HighCons", 2.0, 8.5)); // Не подходит: расход == 8.5 (не строго <)
    tree.insert(Car("Car4", "MiddleOk", 2.2, 8.4)); // Подходит: 2.2 в [1.6, 2.5), 8.4 < 8.5
    tree.insert(Car("Car5", "RightBound", 2.5, 6.0)); // Не подходит: 2.5 не входит в [1.6, 2.5)

    CarVariant9Criteria criteria(1.6, 2.5, 8.5);
    Selection sel = tree.select(criteria);

    ASSERT_EQ(sel.size(), 2u);
    std::vector<double> expected = {1.6, 2.2};
    EXPECT_EQ(extract_volumes(sel), expected);
}

// 7. Пустая выборка (если ни одна запись не подошла или дерево пустое)
TEST_F(CarTreeTest, EmptySelection) {
    BinaryTree empty_tree;
    CarVariant9Criteria criteria(1.0, 5.0, 20.0);
    Selection sel1 = empty_tree.select(criteria);
    EXPECT_TRUE(sel1.is_empty());
    EXPECT_EQ(sel1.size(), 0u);

    empty_tree.insert(Car("Hummer", "H2", 6.2, 22.0));
    Selection sel2 = empty_tree.select(criteria);
    EXPECT_TRUE(sel2.is_empty());
    EXPECT_EQ(sel2.size(), 0u);
}

// 8. Независимость дерева от конкретного класса критерия (полиморфизм)
TEST_F(CarTreeTest, PolymorphicCriteriaSupport) {
    class BrandPrefixCriteria final : public Criteria {
        char first_letter_;

    public:
        explicit BrandPrefixCriteria(char letter) : first_letter_(letter) {}

        [[nodiscard]] bool check(const Car& car) const override {
            return !car.brand().empty() && car.brand()[0] == first_letter_;
        }
    };

    BinaryTree tree;
    tree.insert(Car("Toyota", "Corolla", 1.6, 6.5));
    tree.insert(Car("Tesla", "Model3", 0.1, 1.0));
    tree.insert(Car("Ford", "Focus", 1.8, 7.2));

    BrandPrefixCriteria t_criteria('T');
    Selection sel = tree.select(t_criteria);
    ASSERT_EQ(sel.size(), 2u);
    std::vector<double> expected = {0.1, 1.6};
    EXPECT_EQ(extract_volumes(sel), expected);
}

// 9. Неизменность дерева после обхода (размер, высота, элементы не меняются)
TEST_F(CarTreeTest, TreeUnchangedAfterSelect) {
    BinaryTree tree;
    tree.insert(Car("A", "1", 2.0, 7.0));
    tree.insert(Car("B", "2", 1.5, 6.0));
    tree.insert(Car("C", "3", 2.5, 8.0));

    const std::size_t size_before = tree.size();
    const std::size_t height_before = tree.height();

    CarVariant9Criteria criteria(1.0, 3.0, 10.0);
    Selection sel1 = tree.select(criteria);
    Selection sel2 = tree.select(criteria);

    EXPECT_EQ(tree.size(), size_before);
    EXPECT_EQ(tree.height(), height_before);
    EXPECT_EQ(extract_volumes(sel1), extract_volumes(sel2));
}

// 10. Копирование и перемещение выборки Selection (проверка правила пяти)
TEST_F(CarTreeTest, SelectionCopyAndMoveSemantics) {
    BinaryTree tree;
    for (int i = 1; i <= 10; ++i) {
        tree.insert(Car("Brand", "Model", static_cast<double>(i), 5.0));
    }

    AllCriteria all;
    Selection original = tree.select(all);
    ASSERT_EQ(original.size(), 10u);

    // Копирование
    Selection copy(original);
    EXPECT_EQ(copy.size(), 10u);
    EXPECT_EQ(original.size(), 10u);
    EXPECT_EQ(extract_volumes(copy), extract_volumes(original));

    // Копирующее присваивание и самоприсваивание
    Selection assigned;
    assigned = copy;
    EXPECT_EQ(assigned.size(), 10u);
    assigned = assigned;
    EXPECT_EQ(assigned.size(), 10u);

    // Перемещение
    Selection moved(std::move(original));
    EXPECT_EQ(moved.size(), 10u);
    EXPECT_TRUE(original.is_empty());
    EXPECT_EQ(original.size(), 0u);
}

// 11. Перемещение дерева BinaryTree (источник остаётся пустым с size() == 0)
TEST_F(CarTreeTest, BinaryTreeMoveSemantics) {
    BinaryTree tree1;
    tree1.insert(Car("Volvo", "XC60", 2.0, 7.8));
    tree1.insert(Car("Volvo", "XC90", 2.5, 9.2));
    ASSERT_EQ(tree1.size(), 2u);

    BinaryTree tree2(std::move(tree1));
    EXPECT_EQ(tree2.size(), 2u);
    EXPECT_EQ(tree1.size(), 0u);
    EXPECT_EQ(tree1.height(), 0u);
    EXPECT_TRUE(tree1.find(Car(2.0)).expired());

    BinaryTree tree3;
    tree3 = std::move(tree2);
    EXPECT_EQ(tree3.size(), 2u);
    EXPECT_EQ(tree2.size(), 0u);
    EXPECT_EQ(tree2.height(), 0u);
}

// 12. Истечение weak_ptr в выборке после удаления записи из дерева
TEST_F(CarTreeTest, WeakPtrExpiresAfterElementRemoval) {
    BinaryTree tree;
    tree.insert(Car("Nissan", "Qashqai", 2.0, 7.4));
    tree.insert(Car("Renault", "Duster", 1.6, 7.8));
    AllCriteria all;
    Selection sel = tree.select(all);
    ASSERT_EQ(sel.size(), 2u);
    EXPECT_FALSE(sel[0].expired());
    EXPECT_FALSE(sel[1].expired());
    // Удаляем запись с объёмом 1.6 (она первая в симметричном обходе)
    EXPECT_TRUE(tree.remove(Car(1.6)));
    EXPECT_TRUE(sel[0].expired());
    EXPECT_EQ(sel[0].lock(), nullptr);
    EXPECT_FALSE(sel[1].expired());
    EXPECT_NE(sel[1].lock(), nullptr);
    // Проверка безопасного вывода выборки с истёкшей ссылкой в поток
    std::ostringstream oss;
    oss << sel;
    EXPECT_FALSE(oss.str().empty());
}

// 13. Проверка счётчика живых экземпляров Car при операциях и полном разрушении дерева
TEST_F(CarTreeTest, AliveCountTracking) {
    EXPECT_EQ(Car::alive_count(), 0u);
    {
        BinaryTree tree;
        tree.insert(Car("Lada", "Vesta", 1.6, 6.9));
        tree.insert(Car("Lada", "Granta", 1.4, 6.5));
        EXPECT_EQ(Car::alive_count(), 2u);
        AllCriteria all;
        Selection sel = tree.select(all);
        // Выборка хранит weak_ptr, новые объекты Car не создаются
        EXPECT_EQ(Car::alive_count(), 2u);
        tree.remove(Car(1.4));
        // Объект уничтожается сразу при удалении из дерева, даже если weak_ptr ещё жив в sel
        EXPECT_EQ(Car::alive_count(), 1u);
    }
    // После выхода из блока дерево и выборка разрушены, счётчик обязан вернуться в 0
    EXPECT_EQ(Car::alive_count(), 0u);
}

// 14. Проверка формата вывода Car и Selection (дополнительный тест на контракт ввода-вывода)
TEST_F(CarTreeTest, OutputFormattingContract) {
    Car car("Toyota", "Prius", 1.8, 4.2);
    std::ostringstream car_oss;
    car_oss << car;
    EXPECT_EQ(car_oss.str(), "Toyota Prius 1.8 4.2");
    BinaryTree tree;
    tree.insert(car);
    AllCriteria all;
    Selection sel = tree.select(all);
    std::ostringstream sel_oss;
    sel_oss << sel;
    std::string output = sel_oss.str();
    // Проверяем, что в выводе есть размер выборки и сама строка автомобиля
    EXPECT_NE(output.find('1'), std::string::npos);
    EXPECT_NE(output.find("Toyota Prius 1.8 4.2"), std::string::npos);
}
