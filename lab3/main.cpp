#include "Sort.hpp"
#include "List.hpp"
#include <vector>
#include <iostream>
#include <random>
#include <cstddef>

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

        std::cout << "CombSort, " << n << ",Random, " << comb_comp / 100.0 << ", " << comb_copy / 100.0 << "\n";
        std::cout << "HeapSort, " << n << ",Random, " << heap_comp / 100.0 << ", " << heap_copy / 100.0 << "\n";
        std::cout << "BubbleSort, " << n << ",Random, " << buble_comp / 100.0 << ", " << buble_copy / 100.0 << "\n";
    



        std::vector<int> sorted_vec(n);
        LinkedList<int> sorted_list;
        for (std::size_t i = 0; i < n; ++i) {
            sorted_vec[i] = static_cast<int>(i);
            sorted_list.push_tail(static_cast<int>(i));
        }

        std::vector<int> sorted_vec_comb = sorted_vec;
        std::vector<int> sorted_vec_heap = sorted_vec;

        stats s_comb_sorted = comb_sort(sorted_vec_comb);
        stats s_heap_sorted = heap_sort(sorted_vec_heap);
        stats s_buble_sorted = buble_sort(sorted_list);

        std::cout << "CombSort, " << n << ", Sorted," << s_comb_sorted.comparison_count << ", " << s_comb_sorted.copy_count << "\n";
        std::cout << "HeapSort, " << n << ", Sorted," << s_heap_sorted.comparison_count << ", " << s_heap_sorted.copy_count << "\n";
        std::cout << "BubbleSort, " << n << ", Sorted," << s_buble_sorted.comparison_count << ", " << s_buble_sorted.copy_count << "\n";
        


        std::vector<int> rev_vec(n);
        LinkedList<int> rev_list;
        for (std::size_t i = 0; i < n; ++i) {
            int val = static_cast<int>(n - i);
            rev_vec[i] = val;
            rev_list.push_tail(val);
        }

        std::vector<int> rev_vec_comb = rev_vec;
        std::vector<int> rev_vec_heap = rev_vec;

        stats s_comb_rev = comb_sort(rev_vec_comb);
        stats s_heap_rev = heap_sort(rev_vec_heap);
        stats s_buble_rev = buble_sort(rev_list);

        std::cout << "CombSort, " << n << ", Reversed," << s_comb_rev.comparison_count << ", " << s_comb_rev.copy_count << "\n";
        std::cout << "HeapSort, " << n << ", Reversed," << s_heap_rev.comparison_count << ", " << s_heap_rev.copy_count << "\n";
        std::cout << "BubbleSort, " << n << ", Reversed," << s_buble_rev.comparison_count << ", " << s_buble_rev.copy_count << "\n";
    }

    return 0;
}