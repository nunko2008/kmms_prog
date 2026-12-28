#include "sort.hpp"

#include <cstdint>
#include <utility>

namespace biv {

void bubble_sort_classic(int* arr, int size) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - 1 - i; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void bubble_sort_optimized(int* arr, int size) {
    for (int i = 0; i < size - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < size - 1 - i; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void bubble_sort_right_bound(int* arr, int size) {
    int right = size - 1;
    while (right > 0) {
        int last_swap = 0;
        bool swapped = false;
        for (int j = 0; j < right; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                last_swap = j;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
        right = last_swap;
    }
}

void shaker_sort(int* arr, int size) {
    int left = 0;
    int right = size - 1;
    while (left < right) {
        for (int j = left; j < right; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
            }
        }
        --right;
        for (int j = right; j > left; --j) {
            if (arr[j - 1] > arr[j]) {
                std::swap(arr[j - 1], arr[j]);
            }
        }
        ++left;
    }
}

void shaker_sort_right_bound(int* arr, int size) {
    int left = 0;
    int right = size - 1;
    while (left < right) {
        int last_swap = left;
        for (int j = left; j < right; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                last_swap = j;
            }
        }
        right = last_swap;

        if (left >= right) {
            break;
        }

        last_swap = right;
        for (int j = right; j > left; --j) {
            if (arr[j - 1] > arr[j]) {
                std::swap(arr[j - 1], arr[j]);
                last_swap = j - 1;
            }
        }
        left = last_swap;
    }
}

void odd_even_sort(int* arr, int size) {
    bool sorted = false;
    while (!sorted) {
        sorted = true;

        for (int i = 1; i < size - 1; i += 2) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                sorted = false;
            }
        }

        for (int i = 0; i < size - 1; i += 2) {
            if (arr[i] > arr[i + 1]) {
                std::swap(arr[i], arr[i + 1]);
                sorted = false;
            }
        }
    }
}

void comb_sort(int* arr, int size) {
    int gap = size;
    bool swapped = true;

    while (gap > 1 || swapped) {
        gap = (gap * 10) / 13;
        if (gap < 1) {
            gap = 1;
        }

        swapped = false;
        for (int i = 0; i + gap < size; ++i) {
            if (arr[i] > arr[i + gap]) {
                std::swap(arr[i], arr[i + gap]);
                swapped = true;
            }
        }
    }
}

void selection_sort(int* arr, int size) {
    for (int i = 0; i < size - 1; ++i) {
        int min_index = i;
        for (int j = i + 1; j < size; ++j) {
            if (arr[j] < arr[min_index]) {
                min_index = j;
            }
        }
        if (min_index != i) {
            std::swap(arr[i], arr[min_index]);
        }
    }
}

void insertion_sort_classic(int* arr, int size) {
    for (int i = 1; i < size; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

void insertion_sort_binary(int* arr, int size) {
    for (int i = 1; i < size; ++i) {
        int key = arr[i];
        int left = 0;
        int right = i;

        while (left < right) {
            int mid = left + (right - left) / 2;
            if (arr[mid] <= key) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }

        for (int j = i; j > left; --j) {
            arr[j] = arr[j - 1];
        }
        arr[left] = key;
    }
}

void shell_sort(int* arr, int size) {
    for (int gap = size / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < size; ++i) {
            int key = arr[i];
            int j = i;
            while (j >= gap && arr[j - gap] > key) {
                arr[j] = arr[j - gap];
                j -= gap;
            }
            arr[j] = key;
        }
    }
}

namespace {

void quick_sort_median3_impl(int* arr, int left, int right) {
    while (left < right) {
        int mid = left + (right - left) / 2;

        if (arr[mid] < arr[left]) std::swap(arr[mid], arr[left]);
        if (arr[right] < arr[left]) std::swap(arr[right], arr[left]);
        if (arr[right] < arr[mid]) std::swap(arr[right], arr[mid]);

        int pivot = arr[mid];
        int i = left;
        int j = right;

        while (i <= j) {
            while (arr[i] < pivot) ++i;
            while (arr[j] > pivot) --j;
            if (i <= j) {
                std::swap(arr[i], arr[j]);
                ++i;
                --j;
            }
        }

        if (left < j) quick_sort_median3_impl(arr, left, j);
        if (i < right) quick_sort_median3_impl(arr, i, right);
        break;
    }
}

void merge_sort_impl(int* arr, int* temp, int left, int right) {
    if (right - left <= 1) return;

    int mid = left + (right - left) / 2;
    merge_sort_impl(arr, temp, left, mid);
    merge_sort_impl(arr, temp, mid, right);

    int i = left;
    int j = mid;
    int k = left;

    while (i < mid && j < right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];
        }
    }
    while (i < mid) temp[k++] = arr[i++];
    while (j < right) temp[k++] = arr[j++];

    for (int p = left; p < right; ++p) {
        arr[p] = temp[p];
    }
}

void sift_down(int* arr, int root, int size) {
    while (true) {
        int child = 2 * root + 1;
        if (child >= size) break;

        if (child + 1 < size && arr[child] < arr[child + 1]) {
            ++child;
        }

        if (arr[root] < arr[child]) {
            std::swap(arr[root], arr[child]);
            root = child;
        } else {
            break;
        }
    }
}

int floor_log2(int n) {
    int res = 0;
    while (n > 1) {
        n >>= 1;
        ++res;
    }
    return res;
}

void intro_sort_impl(int* arr, int left, int right, int depth_limit) {
    int size = right - left;
    if (size <= 1) return;

    if (size <= 16) {
        insertion_sort_classic(arr + left, size);
        return;
    }

    if (depth_limit == 0) {
        heap_sort(arr + left, size);
        return;
    }

    int mid = left + (right - left) / 2;
    if (arr[mid] < arr[left]) std::swap(arr[mid], arr[left]);
    if (arr[right - 1] < arr[left]) std::swap(arr[right - 1], arr[left]);
    if (arr[right - 1] < arr[mid]) std::swap(arr[right - 1], arr[mid]);

    int pivot = arr[mid];
    int i = left;
    int j = right - 1;

    while (i <= j) {
        while (arr[i] < pivot) ++i;
        while (arr[j] > pivot) --j;
        if (i <= j) {
            std::swap(arr[i], arr[j]);
            ++i;
            --j;
        }
    }

    intro_sort_impl(arr, left, j + 1, depth_limit - 1);
    intro_sort_impl(arr, i, right, depth_limit - 1);
}

std::uint32_t to_sortable_uint(int x) {
    return static_cast<std::uint32_t>(x) ^ 0x80000000u;
}

void radix_sort_msd_impl(int* arr, int* temp, int left, int right, int shift) {
    if (right - left <= 1 || shift < 0) return;

    int count[256] = {0};
    for (int i = left; i < right; ++i) {
        std::uint32_t key = to_sortable_uint(arr[i]);
        ++count[(key >> shift) & 0xFF];
    }

    int start[256];
    start[0] = left;
    for (int i = 1; i < 256; ++i) {
        start[i] = start[i - 1] + count[i - 1];
    }

    int pos[256];
    for (int i = 0; i < 256; ++i) {
        pos[i] = start[i];
    }

    for (int i = left; i < right; ++i) {
        std::uint32_t key = to_sortable_uint(arr[i]);
        int bucket = (key >> shift) & 0xFF;
        temp[pos[bucket]++] = arr[i];
    }

    for (int i = left; i < right; ++i) {
        arr[i] = temp[i];
    }

    for (int i = 0; i < 256; ++i) {
        int b_start = start[i];
        int b_end = b_start + count[i];
        if (b_end - b_start > 1) {
            radix_sort_msd_impl(arr, temp, b_start, b_end, shift - 8);
        }
    }
}

}  // namespace

void quick_sort_median3(int* arr, int size) {
    if (size <= 1) return;
    quick_sort_median3_impl(arr, 0, size - 1);
}

void merge_sort(int* arr, int size) {
    if (size <= 1) return;
    int* temp = new int[size];
    merge_sort_impl(arr, temp, 0, size);
    delete[] temp;
}

void heap_sort(int* arr, int size) {
    if (size <= 1) return;

    for (int i = size / 2 - 1; i >= 0; --i) {
        sift_down(arr, i, size);
    }

    for (int i = size - 1; i > 0; --i) {
        std::swap(arr[0], arr[i]);
        sift_down(arr, 0, i);
    }
}

void intro_sort(int* arr, int size) {
    if (size <= 1) return;
    intro_sort_impl(arr, 0, size, 2 * floor_log2(size));
}

void radix_sort_msd(int* arr, int size) {
    if (size <= 1) return;
    int* temp = new int[size];
    radix_sort_msd_impl(arr, temp, 0, size, 24);
    delete[] temp;
}

void radix_sort_lsd(int* arr, int size) {
    if (size <= 1) return;

    int* temp = new int[size];
    int count[256];
    int pos[256];

    for (int shift = 0; shift < 32; shift += 8) {
        for (int i = 0; i < 256; ++i) count[i] = 0;

        for (int i = 0; i < size; ++i) {
            std::uint32_t key = to_sortable_uint(arr[i]);
            ++count[(key >> shift) & 0xFF];
        }

        pos[0] = 0;
        for (int i = 1; i < 256; ++i) {
            pos[i] = pos[i - 1] + count[i - 1];
        }

        for (int i = 0; i < size; ++i) {
            std::uint32_t key = to_sortable_uint(arr[i]);
            int bucket = (key >> shift) & 0xFF;
            temp[pos[bucket]++] = arr[i];
        }

        for (int i = 0; i < size; ++i) {
            arr[i] = temp[i];
        }
    }

    delete[] temp;
}

}  // namespace biv