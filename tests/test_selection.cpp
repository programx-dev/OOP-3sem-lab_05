#include "tree.h"
#include <gtest/gtest.h>
#include <memory>
#include <utility>

TEST(SelectionTest, RangeAndConsumption) {
    BST tree;
    tree.insert("Mazda", "3", 2000, 8);
    tree.insert("Toyota", "Corolla", 1600, 7);
    tree.insert("Honda", "Civic", 1800, 6);
    tree.insert("Skoda", "Fabia", 1200, 5);
    tree.insert("Kia", "Sorento", 2400, 7);

    CarSelection cars = tree.select(CarCriterion(1600, 2400, 8));

    ASSERT_EQ(cars.size(), 2u);
    std::shared_ptr<Car> first = cars[0].lock();
    std::shared_ptr<Car> second = cars[1].lock();
    ASSERT_TRUE(first);
    ASSERT_TRUE(second);
    EXPECT_EQ(first->volume(), 1600);
    EXPECT_EQ(second->volume(), 1800);
}

TEST(SelectionTest, NoMatches) {
    BST tree;
    tree.insert("Toyota", "Corolla", 1600, 7);
    EXPECT_TRUE(tree.select(CarCriterion(1600, 2000, 7)).empty());
}

TEST(SelectionTest, CopySelection) {
    BST tree;
    tree.insert("Toyota", "Corolla", 1600, 7);
    CarSelection original = tree.select(AllCriterion());
    CarSelection copy(original);
    CarSelection assigned;
    assigned = original;
    ASSERT_TRUE(tree.remove(Car(1600)));
    ASSERT_EQ(original.size(), 1u);
    ASSERT_EQ(copy.size(), 1u);
    ASSERT_EQ(assigned.size(), 1u);
    EXPECT_FALSE(original[0].lock());
    EXPECT_FALSE(copy[0].lock());
    EXPECT_FALSE(assigned[0].lock());
    original.clear();
    EXPECT_EQ(copy.size(), 1u);
    EXPECT_EQ(assigned.size(), 1u);
}

TEST(SelectionTest, MoveSelection) {
    BST tree;
    tree.insert("Toyota", "Corolla", 1600, 7);
    CarSelection original = tree.select(AllCriterion());
    ASSERT_EQ(original.size(), 1u);
    std::shared_ptr<Car> car = original[0].lock();
    ASSERT_TRUE(car);
    CarSelection moved(std::move(original));
    EXPECT_TRUE(original.empty());
    ASSERT_EQ(moved.size(), 1u);
    EXPECT_EQ(moved[0].lock(), car);
}
