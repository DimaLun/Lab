#include "darray.h"
#include <stdlib.h>
#include <stdio.h>
void ensure_capacity(DArray* arr, int needed) {
    int new_capacity;
    if (needed <= arr->capacity) return;
    new_capacity = arr->capacity;
    if (new_capacity < 15) new_capacity = 15;
    while (new_capacity < needed) new_capacity *= 2;
    resize_array(arr, new_capacity);
}
void shrink_array(DArray* arr) {
    int new_capacity = arr->capacity;
    while (new_capacity > 15 && arr->size * 4 <= new_capacity) new_capacity /= 2;
    if (new_capacity < 15) new_capacity = 15;
    if (new_capacity < arr->size) new_capacity = arr->size;
    if (new_capacity >= arr->capacity) return;
    resize_array(arr, new_capacity);
}
void swap_double(double* a, double* b) {
    double temp = *a;
    *a = *b;
    *b = temp;
}
static void quick_sort_rec(DArray* arr, int left, int right, Comparator cmp, unsigned long long* swps_count, unsigned long long* cmps_count) {
    int i, j;
    double pivot;
    if (left >= right) return;
    pivot = arr->data[right];
    i = left;
    for (j = left; j < right; j++) {
        (*cmps_count)++;
        if (cmp(arr->data[j], pivot) == 0) {
            if (i != j) {
                swap_double(&arr->data[i], &arr->data[j]);
                (*swps_count)++;
            }
            i++;
        }
    }
    if (i != right) {
        swap_double(&arr->data[i], &arr->data[right]);
        (*swps_count)++;
    }
    quick_sort_rec(arr, left, i - 1, cmp, swps_count, cmps_count);
    quick_sort_rec(arr, i + 1, right, cmp, swps_count, cmps_count);
}
void init_default(DArray* arr) {
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
    set_memory(arr, 15);
}
void clear_memory(DArray* arr) {
    if (arr->data != NULL) free(arr->data);
    init_default(arr);
}
void set_memory(DArray* arr, int capacity) {
    if (arr->data != NULL) free(arr->data);
    arr->data = NULL;
    arr->size = 0;
    arr->capacity = 0;
    if (capacity > 0) {
        arr->data = (double*)malloc((size_t)capacity * sizeof(double));
        if (arr->data == NULL) exit(1);
        arr->capacity = capacity;
    }
}
void resize_array(DArray* arr, int new_capacity) {
    double* new_data;
    int i, copy_count;
    if (new_capacity == arr->capacity) return;
    if (new_capacity <= 0) {
        clear_memory(arr);
        return;
    }
    new_data = (double*)malloc((size_t)new_capacity * sizeof(double));
    if (new_data == NULL) exit(1);
    copy_count = arr->size;
    if (copy_count > new_capacity) copy_count = new_capacity;
    for (i = 0; i < copy_count; i++) new_data[i] = arr->data[i];
    if (arr->data != NULL) free(arr->data);
    arr->data = new_data;
    arr->capacity = new_capacity;
    if (arr->size > new_capacity) arr->size = new_capacity;
}
void clear_array(DArray* arr)
{
    clear_memory(arr);
    set_memory(arr, 15);
}
void create_natural(DArray* arr, int size) {int i;
    if (size < 0) size = 0;
    set_memory(arr, size);
    for (i = 0; i < size; i++) arr->data[i] = (double)(i + 1);
    arr->size = size;
}
void fill_array_randomly(DArray* arr, int size, double min_val, double max_val) {
    int i; double r;
    if (size < 0) size = 0;
    ensure_capacity(arr, size);
    for (i = 0; i < size; i++) {
        r = (double)rand() / (double)RAND_MAX;
        arr->data[i] = min_val + r * (max_val - min_val);
    }
    arr->size = size;
}
void create_random(DArray* arr, int size, double min_val, double max_val) {
    if (size < 0) size = 0;
    set_memory(arr, size);
    fill_array_randomly(arr, size, min_val, max_val);
}
void create_from_values(DArray* arr, const double* values, int count) {int i;
    if (count < 0) count = 0;
    set_memory(arr, count);
    for (i = 0; i < count; i++) arr->data[i] = values[i];
    arr->size = count;
}
void push_front_elems(DArray* arr, int count, const double* values) {int i;
    if (count <= 0) return;
    ensure_capacity(arr, arr->size + count);
    for (i = arr->size - 1; i >= 0; i--) arr->data[i + count] = arr->data[i];
    for (i = 0; i < count; i++) arr->data[i] = values[i];
    arr->size += count;
}
void push_back_elems(DArray* arr, int count, const double* values) {int i;
    if (count <= 0) return;
    ensure_capacity(arr, arr->size + count);
    for (i = 0; i < count; i++) arr->data[arr->size + i] = values[i];
    arr->size += count;
}
void push_middle_elems(DArray* arr, int pos, int count, const double* values) {int i;
    if (count <= 0) return;
    if (pos < 0) pos = 0;
    if (pos > arr->size) pos = arr->size;
    ensure_capacity(arr, arr->size + count);
    for (i = arr->size - 1; i >= pos; i--) arr->data[i + count] = arr->data[i];
    for (i = 0; i < count; i++) arr->data[pos + i] = values[i];
    arr->size += count;
}
void erase_middle(DArray* arr, int pos, int count) {int i;
    if (count <= 0 || pos < 0 || pos >= arr->size) return;
    if (count > arr->size - pos) count = arr->size - pos;
    for (i = pos + count; i < arr->size; i++) arr->data[i - count] = arr->data[i];
    arr->size -= count;
    shrink_array(arr);
}
void erase_front(DArray* arr, int count) {erase_middle(arr, 0, count);}
void erase_back(DArray* arr, int count) {
    if (count <= 0) return;
    if (count > arr->size) count = arr->size;
    if (count <= 0) return;
    erase_middle(arr, arr->size - count, count);
}
int count_value(DArray* arr, double value) {
    int i, count = 0;
    for (i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) count++;
    }
    return count;
}
int first_index(DArray* arr, double value) {int i;
    for (i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) return i;
    }
    return -1;
}
int last_index(DArray* arr, double value) {int i;
    for (i = arr->size - 1; i >= 0; i--) {
        if (arr->data[i] == value) return i;
    }
    return -1;
}
int find_all(DArray* arr, double value, int* indices, int max_indices) {
    int i, total = 0;
    if (max_indices < 0) max_indices = 0;
    for (i = 0; i < arr->size; i++) {
        if (arr->data[i] == value) {
            if (total < max_indices) indices[total] = i;
            total++;
        }
    }
    return total;
}
void shuffle_array(DArray* arr) {
    int i, j;
    for (i = 1; i < arr->size; i++) {
        j = rand() % (i + 1);
        swap_double(&arr->data[i], &arr->data[j]);
    }
}
int compare_asc(double a, double b) { return (a > b); }
int compare_desc(double a, double b) { return (a < b); }
void bubble_sort(DArray* arr, Comparator cmp, unsigned long long* swps_count, unsigned long long* cmps_count) {
    int i, j, swapped;
    for (i = 0; i < arr->size - 1; i++) {
        swapped = 0;
        for (j = 0; j < arr->size - 1 - i; j++) {
            (*cmps_count)++;
            if (cmp(arr->data[j], arr->data[j + 1])) {
                swap_double(&arr->data[j], &arr->data[j + 1]);
                (*swps_count)++;
                swapped = 1;
            }
        }
        if (!swapped) break;
    }
}
void quick_sort(DArray* arr, Comparator cmp, unsigned long long* swps_count, unsigned long long* cmps_count) {quick_sort_rec(arr, 0, arr->size - 1, cmp, swps_count, cmps_count);}
void insertion_sort(DArray* arr, Comparator cmp, unsigned long long* swps_count, unsigned long long* cmps_count) {
    int i, j;
    double key;
    for (i = 1; i < arr->size; i++) {
        key = arr->data[i];
        j = i - 1;
        while (j >= 0) {
            (*cmps_count)++;
            if (cmp(arr->data[j], key)) {
                arr->data[j + 1] = arr->data[j];
                (*swps_count)++;
                j--;
            }
            else break;
        }
        if (j + 1 != i) {
            arr->data[j + 1] = key;
            (*swps_count)++;
        }
        else arr->data[j + 1] = key;
    }
}
int is_sorted_array(DArray* arr, Comparator cmp) {int i;
    for (i = 1; i < arr->size; i++) {
        if (cmp(arr->data[i - 1], arr->data[i]) > 0) return 0;
    }
    return 1;
}
int write_file(DArray* arr, const char* path) {
    FILE* file = NULL;
    int i;
    if (fopen_s(&file, path, "w") != 0 || file == NULL) {return 0;}
    fprintf(file, "%d\n", arr->size);
    for (i = 0; i < arr->size; i++) {fprintf(file, "%.2lf ", arr->data[i]);}
    fprintf(file, "\n");
    fclose(file);
    return 1;
}
int read_file(DArray* arr, const char* path) {
    FILE* file = NULL;
    int i, size;
    if (fopen_s(&file, path, "r") != 0 || file == NULL) return 0;
    if (fscanf_s(file, "%d", &size) != 1) {
        fclose(file);
        return 0;
    }
    if (size < 0) size = 0;
    set_memory(arr, size);
    for (i = 0; i < size; i++) {
        if (fscanf_s(file, "%lf", &arr->data[i]) != 1) {
            arr->size = i;
            fclose(file);
            return 0;
        }
    }
    arr->size = size;
    fclose(file);
    return 1;
}