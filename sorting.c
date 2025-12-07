#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int* copy_array(int* original, int size) {
    int* copy = (int*)malloc(size * sizeof(int));
    for(int i = 0; i < size; i++) {
        copy[i] = original[i];
    }
    return copy;
}

void bubble(int arr[], int size, int* swap_count) {
    *swap_count = 0;
    for(int i = 0; i < size - 1; i++) {
        for(int j = 0; j < size - i - 1; j++) {
            if(arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                (*swap_count)++;
            }
        }
    }
}

void insertion(int arr[], int size, int* swap_count) {
    *swap_count = 0;
    for(int i = 1; i < size; i++) {
        int key = arr[i];
        int j = i - 1;
        while(j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
            (*swap_count)++;
        }
        arr[j + 1] = key;
    }
}

void merge_helper(int arr[], int left, int mid, int right, int* swap_count) {
    int i, j, k;
    int sizeA = mid - left + 1;
    int sizeB = right - mid;
    
    int* A = (int*)malloc(sizeA * sizeof(int));
    int* B = (int*)malloc(sizeB * sizeof(int));
    
    for(i = 0; i < sizeA; i++)
        A[i] = arr[left + i];
    for(j = 0; j < sizeB; j++)
        B[j] = arr[mid + 1 + j];
    
    i = 0; j = 0; k = left;
    while(i < sizeA && j < sizeB) {
        if(A[i] <= B[j]) {
            arr[k] = A[i];
            i++;
        } else {
            arr[k] = B[j];
            j++;
            *swap_count += (sizeA - i);
        }
        k++;
    }
    
    while(i < sizeA) {
        arr[k] = A[i];
        i++; k++;
    }
    
    while(j < sizeB) {
        arr[k] = B[j];
        j++; k++;
    }
    
    free(A);
    free(B);
}

void merge_recursive(int arr[], int left, int right, int* swap_count) {
    if(left < right) {
        int mid = left + (right - left) / 2;
        merge_recursive(arr, left, mid, swap_count);
        merge_recursive(arr, mid + 1, right, swap_count);
        merge_helper(arr, left, mid, right, swap_count);
    }
}

void merge(int arr[], int size, int* swap_count) {
    *swap_count = 0;
    merge_recursive(arr, 0, size - 1, swap_count);
}

int is_sorted(int arr[], int size) {
    for(int i = 0; i < size - 1; i++) {
        if(arr[i] > arr[i + 1]) {
            return 0;
        }
    }
    return 1;
}

int main() {
    int sizes[] = {10, 1000, 10000, 100000};
    int num_sizes = 4;
    
    printf("Сравнение сортировок\n");
    printf("====================\n\n");
    
    srand(time(NULL));
    
    printf("Алгоритм       Размер     Время (сек)    Перестановки\n");
    printf("------------------------------------------------------\n");
    
    for(int s = 0; s < num_sizes; s++) {
        int size = sizes[s];
        
        printf("\nМассив из %d элементов:\n", size);
        printf("------------------------------------------------------\n");
        
        int* original_arr = (int*)malloc(size * sizeof(int));
        for(int i = 0; i < size; i++) {
            original_arr[i] = rand() % 10000;
        }
        
        int* arr1 = copy_array(original_arr, size);
        int swap1 = 0;
        clock_t start1 = clock();
        bubble(arr1, size, &swap1);
        clock_t end1 = clock();
        double time1 = ((double)(end1 - start1)) / CLOCKS_PER_SEC;
        printf("Пузырьком     %10d     %10.6f     %10d\n", size, time1, swap1);
        free(arr1);
        
        int* arr2 = copy_array(original_arr, size);
        int swap2 = 0;
        clock_t start2 = clock();
        insertion(arr2, size, &swap2);
        clock_t end2 = clock();
        double time2 = ((double)(end2 - start2)) / CLOCKS_PER_SEC;
        printf("Вставками     %10d     %10.6f     %10d\n", size, time2, swap2);
        free(arr2);
        
        int* arr3 = copy_array(original_arr, size);
        int swap3 = 0;
        clock_t start3 = clock();
        merge(arr3, size, &swap3);
        clock_t end3 = clock();
        double time3 = ((double)(end3 - start3)) / CLOCKS_PER_SEC;
        printf("Слиянием      %10d     %10.6f     %10d\n", size, time3, swap3);
        free(arr3);
        
        free(original_arr);
    }
    
    
    return 0;
}
