#pragma once

namespace biv {

void bubble_sort_classic(int* arr, int size);
void bubble_sort_optimized(int* arr, int size);
void bubble_sort_right_bound(int* arr, int size);
void shaker_sort(int* arr, int size);
void shaker_sort_right_bound(int* arr, int size);
void odd_even_sort(int* arr, int size);
void comb_sort(int* arr, int size);
void selection_sort(int* arr, int size);
void insertion_sort_classic(int* arr, int size);
void insertion_sort_binary(int* arr, int size);
void shell_sort(int* arr, int size);

void quick_sort_median3(int* arr, int size);
void merge_sort(int* arr, int size);
void heap_sort(int* arr, int size);
void intro_sort(int* arr, int size);
void radix_sort_msd(int* arr, int size);
void radix_sort_lsd(int* arr, int size);

}  // namespace biv