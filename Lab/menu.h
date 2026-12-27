#ifndef MENU_H
#define MENU_H
#include "darray.h"
void clear_screen();
void clear_input_buffer();
void wait_for_enter();
void print_array(DArray* arr);
void print_array_header(DArray* arr);
int input_int(DArray* arr, const char* prompt, int* value);
int input_double(DArray* arr, const char* prompt, double* value);
int input_char(DArray* arr, const char* prompt, char* value);
int input_string(DArray* arr, const char* prompt, char* buf, size_t size);
int read_int_safe(int* value);
int read_double_safe(double* value);
int read_char_safe(char* value);
int read_string_safe(char* buf, size_t size);
void command_create(DArray* arr);
void command_insert(DArray* arr);
void command_erase(DArray* arr);
void command_find(DArray* arr);
void print_main_menu(DArray* arr);
void menu_loop(DArray* arr);
Characteristics start_sort(SortFunc sort, DArray* arr, Comparator cmp);
#endif