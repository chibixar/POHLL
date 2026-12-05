#include "../src/Algorithms.h"
#include "../src/VectorContainer.h"
#include "../src/tree.h"
#include <iostream>
#include <string>

int main()
{
    VectorContainer<int> values;
    values.push_back(42);
    values.push_back(15);
    values.push_back(88);
    values.push_back(7);

    auto found = find_if_own(values.begin(), values.end(), [](int x) { return x > 50; });
    std::cout << "First > 50: " << (found != values.end() ? std::to_string(*found) : "none") << "\n";

    size_t small_count = count_if_own(values.begin(), values.end(), [](int x) { return x < 50; });
    std::cout << "Count < 50: " << small_count << "\n";

    sort_own(values.data(), values.data() + values.size(), [](int a, int b) { return a < b; });
    std::cout << "Sorted:";
    for (auto it = values.begin(); it != values.end(); ++it)
        std::cout << ' ' << *it;
    std::cout << "\n";

    BinaryTree<std::string> skus;
    skus.add("M-001");
    skus.add("CPU-9");
    skus.add("RAM-1");
    skus.remove("M-001");
    std::cout << "Tree in-order: ";
    skus.printList(std::cout);
    return 0;
}
