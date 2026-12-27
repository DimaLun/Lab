#include "menu.h"
#include "darray.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
void clear_screen() { system("cls"); }
void clear_input_buffer() {int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}
void wait_for_enter() {system("pause");}
void print_array(DArray* arr) {int i;
    if (arr->size == 0) {
        printf("  { (empty data) }\n");
        return;
    }
    printf("  { ");
    for (i = 0; i < arr->size; i++) printf("%.2lf ", arr->data[i]);
    printf("}\n");
}
void print_array_header(DArray* arr) {
    printf("Your array:\n");
    print_array(arr);
    printf("\n");
}
int read_int_safe(int* value) {
    if (scanf_s("%d", value) != 1) {
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();
    return 1;
}
int read_double_safe(double* value) {
    if (scanf_s("%lf", value) != 1) {
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();
    return 1;
}
int read_char_safe(char* value) {
    if (scanf_s(" %c", value, 1) != 1) {
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();
    return 1;
}
int read_string_safe(char* buf, size_t size) {
    if (scanf_s("%255s", buf, (unsigned)size) != 1) {
        clear_input_buffer();
        return 0;
    }
    clear_input_buffer();
    return 1;
}
int input_int(DArray* arr, const char* prompt, int* value) {
    while (1) {
        printf("%s", prompt);
        if (read_int_safe(value)) {return 1;}
        clear_screen();
        printf("Invalid input. Please enter an integer.\n\n");
        print_array_header(arr);
    }
}
int input_double(DArray* arr, const char* prompt, double* value) {
    while (1) {
        printf("%s", prompt);
        if (read_double_safe(value)) {return 1;}
        clear_screen();
        printf("Invalid input. Please enter a number.\n\n");
        print_array_header(arr);
    }
}
int input_char(DArray* arr, const char* prompt, char* value) {
    while (1) {
        printf("%s", prompt);
        if (read_char_safe(value)) {return 1;}
        clear_screen();
        printf("Invalid input. Please enter a character.\n\n");
        print_array_header(arr);
    }
}
int input_string(DArray* arr, const char* prompt, char* buf, size_t size) {
    while (1) {
        printf("%s", prompt);
        if (read_string_safe(buf, size)) {return 1;}
        clear_screen();
        printf("Invalid input. Please enter a string.\n\n");
        print_array_header(arr);
    }
}
void print_main_menu(DArray* arr) {
    printf("================ MAIN MENU ================\n");
    print_array_header(arr);
    printf("1. Create array\n");
    printf("2. Insert element(-s)\n");
    printf("3. Erase element(-s)\n");
    printf("4. Find element\n");
    printf("5. Shuffle an array\n");
    printf("6. Sort an array\n");
    printf("7. Clear an array\n");
    printf("8. Write an array to file\n");
    printf("9. Read an array from file\n");
    printf("0. Exit\n");
}
Characteristics start_sort(SortFunc sort, DArray* arr, Comparator cmp) {
    Characteristics result;
    unsigned long long swaps = 0;
    unsigned long long compares = 0;
    clock_t begin, end;
    begin = clock();
    sort(arr, cmp, &swaps, &compares);
    end = clock();
    result.is_sorted = is_sorted_array(arr, cmp);
    result.swps_count = swaps;
    result.cmps_count = compares;
    result.time = (unsigned long long)((double)(end - begin) * 1000.0 / CLOCKS_PER_SEC);
    return result;
}
void command_create(DArray* arr) {
    int type, size;
    double min_val, max_val;
    char again;
    while (1) {
        printf("1. Natural numbers\n");
        printf("2. Random numbers\n");
        printf("3. Manual input\n");
        input_int(arr, ">> ", &type);
        if (type >= 1 && type <= 3) break;
        clear_screen();
        printf("Invalid choice. Please select 1-3.\n\n");
        print_array_header(arr);
    }
    if (type == 1) {
        while (1) {
            input_int(arr, "Input size: ", &size);
            if (size >= 0) break;
            clear_screen();
            printf("Size must be >= 0.\n\n");
            print_array_header(arr);
        }
        create_natural(arr, size);
    }
    else if (type == 2) {
        while (1) {
            input_int(arr, "Input size: ", &size);
            if (size >= 0) break;
            clear_screen();
            printf("Size must be >= 0.\n\n");
            print_array_header(arr);
        }
        input_double(arr, "Input min value: ", &min_val);
        input_double(arr, "Input max value: ", &max_val);
        do {
            create_random(arr, size, min_val, max_val);
            printf("Result of generation:\n");
            print_array(arr);
            input_char(arr, "Regenerate? (press y/n): ", &again);
            if (again != 'y' && again != 'Y' && again != 'n' && again != 'N') {
                clear_screen();
                printf("Invalid input. Please enter y or n.\n\n");
                print_array_header(arr);
                again = 'n';
            }
        } while (again == 'y' || again == 'Y');
    }
    else if (type == 3) {
        double* values = NULL;
        int i;
        while (1) {
            input_int(arr, "Input size: ", &size);
            if (size >= 0) break;
            clear_screen();
            printf("Size must be >= 0.\n\n");
            print_array_header(arr);
        }
        if (size > 0) {
            values = (double*)malloc((size_t)size * sizeof(double));
            if (values == NULL) exit(1);
            for (i = 0; i < size; i++) {
                printf("Value %d: ", i + 1);
                input_double(arr, "", &values[i]);
            }
        }
        create_from_values(arr, values, size);
        if (values != NULL) free(values);
    }
}
void command_insert(DArray* arr) {
    int place, count, pos, i;
    double* values = NULL;
    while (1) {
        printf("1. Front\n2. Back\n3. Middle\n");
        input_int(arr, ">> ", &place);
        if (place >= 1 && place <= 3) break;
        clear_screen();
        printf("Invalid choice. Please select 1-3.\n\n");
        print_array_header(arr);
    }
    while (1) {
        input_int(arr, "Input count: ", &count);
        if (count > 0) break;
        clear_screen();
        printf("Count must be > 0.\n\n");
        print_array_header(arr);
    }
    values = (double*)malloc((size_t)count * sizeof(double));
    if (values == NULL) exit(1);
    for (i = 0; i < count; i++) {
        printf("Value %d: ", i + 1);
        input_double(arr, "", &values[i]);
    }
    if (place == 1) push_front_elems(arr, count, values);
    else if (place == 2) push_back_elems(arr, count, values);
    else {
        while (1) {
            input_int(arr, "Input index (0..size): ", &pos);
            if (pos >= 0 && pos <= arr->size) break;
            clear_screen();
            printf("Index must be in range 0..%d.\n\n", arr->size);
            print_array_header(arr);
        }
        push_middle_elems(arr, pos, count, values);
    }
    free(values);
}
void command_erase(DArray* arr) {
    int place, count, pos;
    if (arr->size == 0) {
        printf("Array is empty.\n");
        return;
    }
    while (1) {
        printf("1. Front\n2. Back\n3. Middle\n");
        input_int(arr, ">> ", &place);
        if (place >= 1 && place <= 3) break;
        clear_screen();
        printf("Invalid choice. Please select 1-3.\n\n");
        print_array_header(arr);
    }
    while (1) {
        input_int(arr, "Input count: ", &count);
        if (count > 0) break;
        clear_screen();
        printf("Count must be > 0.\n\n");
        print_array_header(arr);
    }
    if (place == 1) erase_front(arr, count);
    else if (place == 2) {
        erase_back(arr, count);
    }
    else {
        while (1) {
            input_int(arr, "Input index (0..size-1): ", &pos);
            if (pos >= 0 && pos < arr->size) break;
            clear_screen();
            printf("Index must be in range 0..%d.\n\n", arr->size - 1);
            print_array_header(arr);
        }
        erase_middle(arr, pos, count);
    }
}
void command_find(DArray* arr) {
    int mode;
    double value;
    while (1) {
        printf("1. Count\n2. First index\n3. Last index\n4. All indices\n");
        input_int(arr, ">> ", &mode);
        if (mode >= 1 && mode <= 4) break;
        clear_screen();
        printf("Invalid choice. Please select 1-4.\n\n");
        print_array_header(arr);
    }
    input_double(arr, "Input value: ", &value);
    if (mode == 1) printf("Count: %d\n", count_value(arr, value));
    else if (mode == 2) printf("First index: %d\n", first_index(arr, value));
    else if (mode == 3) printf("Last index: %d\n", last_index(arr, value));
    else {
        int total, limit, i;
        int* indices = NULL;
        if (arr->size > 0) {
            indices = (int*)malloc((size_t)arr->size * sizeof(int));
            if (indices == NULL) {exit(1);}
        }
        total = find_all(arr, value, indices, arr->size);
        printf("Occurrences: %d\n", total);
        if (total > 0) {
            limit = total;
            if (limit > arr->size) limit = arr->size;
            printf("Indices: ");
            for (i = 0; i < limit; i++) printf("%d ", indices[i]);
            printf("\n");
        }
        if (indices != NULL) {free(indices);}
    }
}
static void command_sort(DArray* arr) {
    int type, direction;
    Comparator cmp;
    SortFunc sort_func;
    Characteristics ch;
    while (1) {
        printf("1. Bubble sort\n2. Quick sort\n3. Insertion sort\n");
        input_int(arr, ">> ", &type);
        if (type >= 1 && type <= 3) break;
        clear_screen();
        printf("Invalid choice. Please select 1-3.\n\n");
        print_array_header(arr);
    }
    while (1) {
        printf("1. Ascending\n2. Descending\n");
        input_int(arr, ">> ", &direction);
        if (direction == 1 || direction == 2) break;
        clear_screen();
        printf("Invalid choice. Please select 1-2.\n\n");
        print_array_header(arr);
    }
    cmp = (direction == 1) ? compare_asc : compare_desc;
    if (type == 1) sort_func = bubble_sort;
    else if (type == 2) sort_func = quick_sort;
    else sort_func = insertion_sort;
    ch = start_sort(sort_func, arr, cmp);
    printf("Sorted: %s\n", ch.is_sorted ? "yes" : "no");
    printf("Swaps: %llu\n", ch.swps_count);
    printf("Comparisons: %llu\n", ch.cmps_count);
    printf("Time: %llu ms\n", ch.time);
}
void menu_loop(DArray* arr) {
    int choice;
    while (1) {
        clear_screen();
        print_main_menu(arr);
        printf("\n>> ");
        if (!read_int_safe(&choice)) {
            clear_screen();
            printf("Invalid input. Please enter a number.\n\n");
            print_array_header(arr);
            wait_for_enter();
            continue;
        }
        if (choice == 0) {
            clear_screen();
            print_array_header(arr);
            printf("Program finished.\n");
            break;
        }
        if (choice < 1 || choice > 9) {
            clear_screen();
            printf("Invalid choice. Please select 0-9.\n\n");
            print_array_header(arr);
            wait_for_enter();
            continue;
        }
        clear_screen();
        print_array_header(arr);
        switch (choice) {
        case 1:
            command_create(arr);
            break;
        case 2:
            command_insert(arr);
            break;
        case 3:
            command_erase(arr);
            break;
        case 4:
            command_find(arr);
            break;
        case 5:
            shuffle_array(arr);
            printf("Array shuffled.\n");
            break;
        case 6:
            command_sort(arr);
            break;
        case 7:
            clear_array(arr);
            printf("Array cleared.\n");
            break;
        case 8: {
            char path[256];
            input_string(arr, "Input file path: ", path, sizeof(path));
            if (write_file(arr, path)) printf("File written.\n");
            else printf("File write error.\n");
            break;
        }
        case 9: {
            char path[256];
            input_string(arr, "Input file path: ", path, sizeof(path));
            if (read_file(arr, path)) printf("File read.\n");
            else printf("File read error.\n");
            break;
        }
        default:
            break;
        }
        wait_for_enter();
    }
}