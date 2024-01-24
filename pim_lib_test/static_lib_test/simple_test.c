#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// #include "../test_funcs.h"
#include "test_funcs.h"

// int n = 10;

int main(){

    int* a = (int*) malloc (10 * sizeof(int));
    int* b = (int*) malloc (10 * sizeof(int));
    int* c = (int*) malloc (10 * sizeof(int));

    assign_value(a, b);
    display_result(a);
    display_result(b);
    display_result(c);

    result_mul(a, b, c);
    display_result(c);

    return 0;
}