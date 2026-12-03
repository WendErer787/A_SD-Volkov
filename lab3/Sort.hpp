#pragma once

#include <cstddef>
#include <vector>
#include "List.hpp"

struct stats { 
    std::size_t comparison_count = 0; 
    std::size_t copy_count = 0; 
};

template <typename T>
stats buble_sort(LinkedList<T>& list) {
    stats s;
    if (list.size() < 2) return s;

    bool swapped = true;
    while (swapped) {

        auto current = list.head;
        swapped = false;
        while (current != nullptr && current->next != nullptr) {
            s.comparison_count++;
            if (current->value > current->next->value) {
                T temp = current->value;
                current->value = current->next->value;
                current->next->value = temp;
                s.copy_count += 3;
                swapped = true;
            }
            current = current->next;
        }
    }
    return s;
}


template <typename T>
stats comb_sort(std::vector<T>& arr) {
    stats s;
    if (arr.size() < 2) return s;
    
    std::size_t n = arr.size();
    std::size_t gap = n;
    bool swapped = true;

    while (gap > 1 || swapped) {
        gap  =  static_cast<std::size_t>(static_cast<double>(gap) / 1.3);
        if (gap == 0) gap = 1;

        swapped = false;
        for (std::size_t i = 0; i + gap < n; ++i) {
            s.comparison_count++;
            if (arr[i] > arr[i + gap]) {
                T temp = arr[i];
                arr[i] = arr[i + gap];
                arr[i + gap] = temp;
                s.copy_count += 3;
                swapped = true;
            }
        }
    }
    return s;
}


template <typename T>
void sift_down(std::vector<T>& arr, std::size_t root,  std::size_t end, stats& s) {
    while (2*root + 1 <= end) {
        std::size_t child = 2*root + 1;
        std::size_t swap_idx = root;

        s.comparison_count++;
        if (arr[swap_idx] < arr[child]) {
            swap_idx = child;
        }

        if (child +  1 <= end) {
            s.comparison_count++;
            if (arr[swap_idx] < arr[child + 1]) {
                swap_idx = child + 1;
            }
        }

        if (swap_idx == root) {
            return;
        } else {
            T temp = arr[root];
            arr[root] = arr[swap_idx];
            arr[swap_idx] = temp;
            s.copy_count += 3;
            root = swap_idx;
        }

    }
} 

template <typename T>
stats heap_sort(std::vector<T>& arr) {
    stats s;
    std::size_t n = arr.size();
    if (n < 2) return s;

    for (long long i = static_cast<long long>(n) / 2 - 1; i >= 0; --i) {
        sift_down(arr, static_cast<std::size_t>(i), n - 1, s);
    }

    for (long long i = static_cast<long long>(n) - 1; i > 0; --i) {
        T temp = arr[0];
        arr[0] = arr[static_cast<std::size_t>(i)];
        arr[static_cast<std::size_t>(i)] = temp;
        s.copy_count += 3;

        sift_down(arr, 0, static_cast<std::size_t>(i) - 1, s);
    }
    return s;
}