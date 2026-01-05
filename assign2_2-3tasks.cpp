#include <iostream>
#include <vector>
#include <omp.h>
#include <algorithm>

using namespace std;

// Задача 2: Поиск Min/Max
void task2() {
    int size = 10000; // [cite: 34]
    vector<int> arr(size);
    for(int i = 0; i < size; i++) arr[i] = rand() % 10000;

    // Последовательно [cite: 37]
    double start = omp_get_wtime();
    int min_v = arr[0], max_v = arr[0];
    for(int i = 0; i < size; i++) {
        if(arr[i] < min_v) min_v = arr[i];
        if(arr[i] > max_v) max_v = arr[i];
    }
    cout << "Task 2 Seq Time: " << omp_get_wtime() - start << "s" << endl;

    // OpenMP [cite: 38]
    start = omp_get_wtime();
    int p_min = arr[0], p_max = arr[0];
    #pragma omp parallel for reduction(min:p_min) reduction(max:p_max)
    for(int i = 0; i < size; i++) {
        if(arr[i] < p_min) p_min = arr[i];
        if(arr[i] > p_max) p_max = arr[i];
    }
    cout << "Task 2 OMP Time: " << omp_get_wtime() - start << "s" << endl;
}

// Задача 3: Сортировка выбором [cite: 42]
void selectionSortParallel(vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        #pragma omp parallel
        {
            int local_min = min_idx;
            #pragma omp for nowait
            for (int j = i + 1; j < n; j++) {
                if (a[j] < a[local_min]) local_min = j;
            }
            #pragma omp critical
            {
                if (a[local_min] < a[min_idx]) min_idx = local_min;
            }
        }
        swap(a[i], a[min_idx]);
    }
}

void task3() {
    int sizes[] = {1000, 10000}; // [cite: 45]
    for(int size : sizes) {
        vector<int> arr(size);
        for(int i = 0; i < size; i++) arr[i] = rand();
        double start = omp_get_wtime();
        selectionSortParallel(arr);
        cout << "Task 3 (Size " << size << ") Time: " << omp_get_wtime() - start << "s" << endl;
    }
}

int main() {
    task2();
    task3();
    return 0;
}
