#include "tree.h"
#include <iostream>

static void print_selection(const CarSelection &selection) {
    std::cout << "Count: " << selection.size() << '\n';
    for (std::size_t i = 0; i < selection.size(); ++i) {
        if (auto car = selection[i].lock()) {
            std::cout << *car << '\n';
        } else {
            std::cout << "[car removed]\n";
        }
    }
}

int main() {
    BST tree;
    tree.insert("Lada", "2107", 1600, 7);
    tree.insert("Rolls-Royce", "Phantom", 1200, 6);
    tree.insert("Maybach", "62", 2000, 8);
    tree.insert("Lada", "Niva", 1800, 7);
    tree.insert("Zhigulini", "Aventador", 2400, 10);

    std::cout << "Cars in ascending order\n";
    print_selection(tree.select(AllCriterion()));

    std::cout << "Volume in [1600, 2400) and fuel < 8\n";
    auto selected = tree.select(CarCriterion(1600, 2400, 8));
    print_selection(selected);

    tree.remove(Car(1600));
    std::cout << "\nAfter remove car with volume = 1600\n";
    print_selection(selected);
}
