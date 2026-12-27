#include "darray.h"
#include "menu.h"
#include <stdlib.h>
#include <time.h>
int main() {
    DArray arr;
    srand(time(0));
    init_default(&arr);
    menu_loop(&arr);
    clear_memory(&arr);
    return 0;
}