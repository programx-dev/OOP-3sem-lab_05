#include "tree.h"
#include <cstddef>
#include <gtest/gtest.h>
#include <memory>
#include <sstream>
#include <utility>

TEST(TreeTest, EmptyTree) {
    BST tree;
    EXPECT_EQ(tree.size(), 0u);
    EXPECT_EQ(tree.height(), 0u);
    EXPECT_FALSE(tree.find(Car(1600)).lock());
    EXPECT_TRUE(tree.select(AllCriterion()).empty());
    EXPECT_TRUE(tree.reverse_select(AllCriterion()).empty());
}

TEST(TreeTest, InsertDuplicate) {
    BST tree;
    EXPECT_TRUE(tree.insert("Toyota", "Corolla", 1600, 7));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_FALSE(tree.insert("Kia", "Rio", 1600, 9));
    EXPECT_EQ(tree.size(), 1u);
}

TEST(TreeTest, FindByVolume) {
    BST tree;
    tree.insert("Toyota", "Corolla", 1600, 7);
    std::shared_ptr<Car> car = tree.find(Car(1600)).lock();
    ASSERT_TRUE(car);
    std::ostringstream out;
    out << *car;
    EXPECT_EQ(out.str(), "Toyota Corolla 1600 7");
    EXPECT_FALSE(tree.find(Car(2000)).lock());
}

TEST(TreeTest, Height) {
    BST tree;
    tree.insert("Toyota", "Corolla", 1600, 7);
    EXPECT_EQ(tree.height(), 1u);
    tree.insert("Skoda", "Fabia", 1200, 6);
    tree.insert("Mazda", "3", 2000, 8);
    tree.insert("Honda", "Civic", 1800, 7);
    EXPECT_EQ(tree.height(), 3u);
}

TEST(TreeTest, TraversalOrder) {
    BST tree;
    for (int volume : {1600, 1200, 2000, 1800, 2400}) {
        tree.insert("A", "B", volume, 7);
    }
    CarSelection ascending = tree.select(AllCriterion());
    CarSelection descending = tree.reverse_select(AllCriterion());
    CarSelection filtered = tree.reverse_select(CarCriterion(1600, 2400, 8));

    const int ascending_volumes[] = {1200, 1600, 1800, 2000, 2400};
    const int descending_volumes[] = {2400, 2000, 1800, 1600, 1200};
    ASSERT_EQ(ascending.size(), 5u);
    for (std::size_t i = 0; i < ascending.size(); ++i) {
        std::shared_ptr<Car> car = ascending[i].lock();
        ASSERT_TRUE(car);
        EXPECT_EQ(car->volume(), ascending_volumes[i]);
    }
    ASSERT_EQ(descending.size(), 5u);
    for (std::size_t i = 0; i < descending.size(); ++i) {
        std::shared_ptr<Car> car = descending[i].lock();
        ASSERT_TRUE(car);
        EXPECT_EQ(car->volume(), descending_volumes[i]);
    }
    const int filtered_volumes[] = {2000, 1800, 1600};
    ASSERT_EQ(filtered.size(), 3u);
    for (std::size_t i = 0; i < filtered.size(); ++i) {
        std::shared_ptr<Car> car = filtered[i].lock();
        ASSERT_TRUE(car);
        EXPECT_EQ(car->volume(), filtered_volumes[i]);
    }
}

TEST(TreeTest, RemoveLeaf) {
    BST tree;
    tree.insert("Toyota", "Corolla", 1600, 7);
    tree.insert("Skoda", "Fabia", 1200, 6);
    EXPECT_TRUE(tree.remove(Car(1200)));
    EXPECT_FALSE(tree.find(Car(1200)).lock());
    EXPECT_EQ(tree.size(), 1u);

    CarSelection remaining = tree.select(AllCriterion());
    ASSERT_EQ(remaining.size(), 1u);
    std::shared_ptr<Car> car = remaining[0].lock();
    ASSERT_TRUE(car);
    EXPECT_EQ(car->volume(), 1600);
}

TEST(TreeTest, RemoveNodeWithOneChild) {
    BST tree;
    for (int volume : {1600, 2000, 1800}) {
        tree.insert("A", "B", volume, 7);
    }
    EXPECT_TRUE(tree.remove(Car(2000)));
    EXPECT_EQ(tree.size(), 2u);

    CarSelection remaining = tree.select(AllCriterion());
    ASSERT_EQ(remaining.size(), 2u);
    std::shared_ptr<Car> first = remaining[0].lock();
    std::shared_ptr<Car> second = remaining[1].lock();
    ASSERT_TRUE(first);
    ASSERT_TRUE(second);
    EXPECT_EQ(first->volume(), 1600);
    EXPECT_EQ(second->volume(), 1800);
}

TEST(TreeTest, RemoveRootWithTwoChildren) {
    BST tree;
    for (int volume : {1600, 1200, 2400, 1800, 2000}) {
        tree.insert("A", "B", volume, 7);
    }
    std::weak_ptr<Car> removed = tree.find(Car(1600));
    std::weak_ptr<Car> successor = tree.find(Car(1800));
    EXPECT_TRUE(tree.remove(Car(1600)));
    EXPECT_FALSE(removed.lock());
    EXPECT_TRUE(successor.lock());
    EXPECT_EQ(tree.size(), 4u);

    CarSelection remaining = tree.select(AllCriterion());
    const int expected_volumes[] = {1200, 1800, 2000, 2400};
    ASSERT_EQ(remaining.size(), 4u);
    for (std::size_t i = 0; i < remaining.size(); ++i) {
        std::shared_ptr<Car> car = remaining[i].lock();
        ASSERT_TRUE(car);
        EXPECT_EQ(car->volume(), expected_volumes[i]);
    }
}

TEST(TreeTest, RemoveMissingKey) {
    BST tree;
    tree.insert("Toyota", "Corolla", 1600, 7);
    EXPECT_FALSE(tree.remove(Car(2000)));
    EXPECT_EQ(tree.size(), 1u);
    EXPECT_TRUE(tree.find(Car(1600)).lock());
}

TEST(TreeTest, MoveTree) {
    BST source;
    source.insert("Toyota", "Corolla", 1600, 7);
    std::weak_ptr<Car> car = source.find(Car(1600));
    BST moved(std::move(source));
    EXPECT_EQ(source.size(), 0u);
    EXPECT_EQ(source.height(), 0u);

    EXPECT_EQ(moved.size(), 1u);
    EXPECT_EQ(moved.height(), 1u);
}

TEST(TreeTest, LiveCars) {
    EXPECT_EQ(Car::alive_cnt(), 0u);
    std::weak_ptr<Car> remaining;
    {
        BST tree;
        tree.insert("Toyota", "Corolla", 1600, 7);
        tree.insert("Skoda", "Fabia", 1200, 6);
        EXPECT_EQ(Car::alive_cnt(), 2u);
        EXPECT_TRUE(tree.remove(Car(1200)));
        EXPECT_EQ(Car::alive_cnt(), 1u);
        remaining = tree.find(Car(1600));
    }
    EXPECT_FALSE(remaining.lock());
    EXPECT_EQ(Car::alive_cnt(), 0u);
}
