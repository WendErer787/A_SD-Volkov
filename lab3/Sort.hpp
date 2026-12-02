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