#include <iostream>

#include "binary_tree.h"
#include "car.h"
#include "selection.h"
#include "specific_criteria.h"

int main() {
    BinaryTree tree;

    tree.insert(Car("Toyota", "Camry", 2.5, 8.5));
    tree.insert(Car("Kia", "Rio", 1.6, 6.5));
    tree.insert(Car("BMW", "320i", 2.0, 7.2));
    tree.insert(Car("Audi", "A6", 3.0, 9.8));
    tree.insert(Car("Skoda", "Octavia", 1.8, 6.8));
    tree.insert(Car("Mazda", "CX-5", 2.2, 8.9));
    tree.insert(Car("Hyundai", "Solaris", 1.4, 6.1));

    const bool duplicate_inserted = tree.insert(Car("Honda", "Accord", 2.0, 7.9));
    std::cout << "Duplicate key (2.0) inserted: " << std::boolalpha << duplicate_inserted << "\n";
    std::cout << "Tree size: " << tree.size() << ", height: " << tree.height() << "\n\n";

    std::cout << "=== In-order traversal (all cars) ===\n";
    AllCriteria all_criteria;
    Selection all_cars = tree.select(all_criteria);
    std::cout << all_cars << "\n\n";

    std::cout << "=== Selection: volume in [1.6, 2.5) and consumption < 8.5 ===\n";
    CarVariant9Criteria variant_criteria(1.6, 2.5, 8.5);
    Selection filtered = tree.select(variant_criteria);
    std::cout << filtered << "\n\n";

    std::cout << "Removing car with volume 2.0...\n";
    tree.remove(Car(2.0));
    std::cout << "Tree size after removal: " << tree.size() << "\n\n";

    std::cout << "=== Same selection after removal (expired weak_ptr demo) ===\n";
    std::cout << filtered << "\n";

    return 0;
}
