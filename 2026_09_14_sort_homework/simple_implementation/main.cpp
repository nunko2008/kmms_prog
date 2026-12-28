#include <iostream>

void my_sort(int *arr, const int size);

int main() {
    setlocale(LC_ALL, "Russian"); // или можно без него, т.к. в bat стоит chcp 1251

    int size = 0;
    std::cout << "Введите размер массива: ";
    std::cin >> size;

    if (size <= 0) {
        std::cout << "Некорректный размер массива.\n";
        return 1;
    }

    int* arr = new int[size];

    std::cout << "Введите элементы массива (" << size << " шт.):\n";
    for (int i = 0; i < size; ++i) {
        std::cout << "Элемент [" << i << "]: ";
        std::cin >> arr[i];
    }

    std::cout << "\nПервоначальный массив: ";
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";

    my_sort(arr, size);

    std::cout << "Отсортированный массив: ";
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";

    delete[] arr;
    return 0;
}

void my_sort(int *arr, const int size) {
    for (int i = 0; i < size - 1; ++i) {
        for (int j = 0; j < size - 1 - i; ++j) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
