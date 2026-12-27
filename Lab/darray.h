#ifndef DARRAY_H
#define DARRAY_H
typedef struct DArray {
    double* data;
    int size;
    int capacity;
} DArray;
typedef struct Characteristics {
    int is_sorted;
    unsigned long long swps_count;
    unsigned long long cmps_count;
    unsigned long long time;
} Characteristics;
typedef int (*Comparator)(double, double);
typedef void (*SortFunc)(DArray*, Comparator, unsigned long long*, unsigned long long*);
void ensure_capacity(DArray* arr, int needed);
void shrink_array(DArray* arr);
void swap_double(double* a, double* b);
void init_default(DArray* arr);
void clear_memory(DArray* arr);
void set_memory(DArray* arr, int capacity);
void resize_array(DArray* arr, int new_capacity);
void clear_array(DArray* arr);
void create_natural(DArray* arr, int size);
void create_random(DArray* arr, int size, double min_val, double max_val);
void create_from_values(DArray* arr, const double* values, int count);
void fill_array_randomly(DArray* arr, int size, double min_val, double max_val);
void push_front_elems(DArray* arr, int count, const double* values);
void push_back_elems(DArray* arr, int count, const double* values);
void push_middle_elems(DArray* arr, int pos, int count, const double* values);
void erase_front(DArray* arr, int count);
void erase_back(DArray* arr, int count);
void erase_middle(DArray* arr, int pos, int count);
int count_value(DArray* arr, double value);
int first_index(DArray* arr, double value);
int last_index(DArray* arr, double value);
int find_all(DArray* arr, double value, int* indices, int max_indices);
void shuffle_array(DArray* arr);
int compare_asc(double a, double b);
int compare_desc(double a, double b);
void bubble_sort(DArray* arr, Comparator cmp, unsigned long long* swps_count, unsigned long long* cmps_count);
void quick_sort(DArray* arr, Comparator cmp, unsigned long long* swps_count, unsigned long long* cmps_count);
void insertion_sort(DArray* arr, Comparator cmp, unsigned long long* swps_count, unsigned long long* cmps_count);
int is_sorted_array(DArray* arr, Comparator cmp);
int write_file(DArray* arr, const char* path);
int read_file(DArray* arr, const char* path);
#endif