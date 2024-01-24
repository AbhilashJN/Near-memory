#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <limits.h>
#include <time.h>
#include <assert.h>
#include "../structs.h"
#include "../timer.h"
#include "../test_funcs.h"

#define PRINT(fmt, ...)             printf(fmt "\n", ##__VA_ARGS__)

int n = 1047483647;

void ex_pointer(int* a, int* b){
    int* tmp = a;
    a = b;
    b = tmp;
}

int* allocate_s(int size){
    int* tmp = (int*)malloc(size * sizeof(int));
    return tmp;
}

int main() {

    int* c = allocate_s(n);
    int* d = allocate_s(n);
    int* result_checker = allocate_s(n);

    assign_value(c, d);

    result_add(c, d, result_checker);

    result_mul(result_checker, d, result_checker);

    result_min(result_checker, d, result_checker);

    return 0;
}
