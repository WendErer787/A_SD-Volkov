#include <vector>
#include <List.hpp>

struct stats { 
    size_t comparison_count = 0; 
    size_t copy_count = 0; 
};

template <typename T>
stats buble_sorts(LinkedList<T>& list) {
    stats s;
    if (list.size() < 2) return s;

    bool swapped = true;
    while (swapped) {
        swapped = false;
        for (std::size_t i = 0; i < list.size() - 1; ++i) {
            s.comparison_count++;
            if (list[i] > list[i + 1]) {
                T temp = list[i];
                list[i] = list[i + 1];
                list[i + 1] = temp;
                s.copy_count += 3;
                swapped = true;
            }
        }
    }
    return s;
}

template <typename T>
stats comb_sort(std::vector<T> arr) {
    stats s;
    std::size_t n = arr.size();
    std::size_t gap = n;
    bool swapped = true;
    if (arr.size() < 2) return s;

    while (gap > 1 || swapped) {
        gap  =  static_cast<std::size_t>(static_cast<double>(gap) / 1,3);
        if (gap == 0) gap = 1;

        swapped = false;
        for (std::size_t i = 0; i + gap < n; ++i) {
            s.comparison_count++;
            if (arr[i] > arr[i + gap]) {
                T temp = arr[i];
                arr[i] = arr[i + 1]
                arr[i + 1] = temp;
                s.copy_count += 3;
                swapped = true;
            }
        }
    }
    return s;
}