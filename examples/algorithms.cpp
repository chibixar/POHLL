#include "../src/Algorithms.h"
#include "../src/VectorContainer.h"
#include "../src/tree.h"
#include <iostream>
#include <string>

int main()
{
    VectorContainer<int> values;    // Стварэнне ўласнага дынамічнага кантэйнера.
    values.push_back(42);
    values.push_back(15);
    values.push_back(88);
    values.push_back(7);

    auto found = find_if_own(values.begin(), values.end(), [](int x) { return x > 50; });   // Пошук першага элемента большага за 50.
    std::cout << "First > 50: " << (found != values.end() ? std::to_string(*found) : "none") << "\n";

    size_t small_count = count_if_own(values.begin(), values.end(), [](int x) { return x < 50; });  // Падлік элементаў меншых за 50.
    std::cout << "Count < 50: " << small_count << "\n";

    sort_own(values.data(), values.data() + values.size(), [](int a, int b) { return a < b; });     // Сартаванне кантэйнера ўласным алгарытмам.
    std::cout << "Sorted:";
    for (auto it = values.begin(); it != values.end(); ++it)
        std::cout << ' ' << *it;
    std::cout << "\n";

    BinaryTree<std::string> skus;   // Стварэнне бінарнага дрэва пошуку артыкулаў.
    skus.add("M-001");              // Устаўка тэставых артыкулаў у дрэва.
    skus.add("CPU-9");
    skus.add("RAM-1");
    skus.remove("M-001");           // Выдаленне элемента з бінарнага дрэва.
    std::cout << "Tree in-order: ";
    skus.printList(std::cout);      // Вывад дрэва ў сіметрычным парадку.
    return 0;
}
