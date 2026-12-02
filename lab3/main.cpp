#include <Sort.hpp>
#include <List.hpp>
#include <vector>
#include <iostream>

int main() {

    std::vector<std::size_t> sizes = {1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000,
        10000, 25000, 50000};
    unsigned int seed = 42;
    std::mt19937 generator(seed);
    for (std::size_t n : sizes) {
        double buble_comp = 0, buble_copy = 0;
        double comb_comp = 0, comb_copy = 0;
        double heap_comp = 0, heap_copy = 0;

        std::uniform_int_distribution<int> dist(0, static_cast<int>(n));

        for (int iter = 0; iter < 100; ++iter) {
            std::vector<int> vec(n);
            LinkedList<int> list;

            for (std::size_t i = 0; i < n; ++i) {
                int val = dist(generator);
                vec[i] = val;
                list.push_tail(val);
            }

            std::vector<int> vec_comb = vec;
            std::vector<int> vec_heap = vec;

            stats s_comb = comb_sort(vec_comb);
            stats s_heap = heap_sort(vec_heap);
            stats s_buble = buble_sort(list);

            comb_comp += static_cast<double>(s_comb.comparison_count);
            comb_copy += static_cast<double>(s_comb.copy_count);
            heap_comp += static_cast<double>(s_heap.comparison_count);
            heap_copy += static_cast<double>(s_heap.copy_count);
            buble_comp += static_cast<double>(s_buble.comparison_count);
            buble_copy += static_cast<double>(s_buble.copy_count);
        }


        std::cout << "CombSort," << n << ",Random," << comb_comp / 100.0 << "," << comb_copy / 100.0 << "\n";
        std::cout << "HeapSort," << n << ",Random," << heap_comp / 100.0 << "," << heap_copy / 100.0 << "\n";
        std::cout << "BubleSort," << n << ",Random," << buble_comp / 100.0 << "," << buble_copy / 100.0 << "\n";
    }
    return 0;
}