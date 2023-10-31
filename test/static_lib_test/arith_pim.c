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

// #include "../libr.h"
#include "../libr.h"
#include "../shlib.h"

#define PRINT(fmt, ...)             printf(fmt "\n", ##__VA_ARGS__)

int n = 1047483647;
// int n = 10;
// float total_time = 0;
// float allocate_time = 0;

void ex_pointer(int* a, int* b){
    int* tmp = a;
    a = b;
    b = tmp;
}



void validation(const int* c, const int* d, int* result, int* result_checker){
    struct timeval startall, stopall;
    // clock_t end_new = clock();
    gettimeofday(&startall, NULL);
    result_add(c, d, result_checker);
    // result_checker = result_addn(c, d, result_checker);
    // display_result(result_checker);
    result_mul(result_checker, d, result_checker);
    // result_checker = result_muln(result_checker, d, result_checker);
    // display_result(result_checker);

    result_min(result_checker, d, result_checker);
    // result_checker = result_minn(result_checker, d, result_checker);
    // display_result(result);
    // display_result(result_checker);

    gettimeofday(&stopall, NULL);
    double runtimeall = getdetlatimeofday(&startall, &stopall);
    printf("Duration of all is: %.3f s\n", runtimeall);

    for(int i = 0; i < n; i++)
        assert(result_checker[i] == result[i]);
}

int main() {
    //allocate memory for shared or not, but for pim conputation
    struct timeval startall, stopall;
    //allocate space all at once
    int* a = allocate_space_shared(n);
    int* b = allocate_space_shared(n);
    int* result = allocate_space_shared(n);
    // int* result = (int*)mmap(NULL, n * sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    assign_value(a, b);
    // display_result(a);

    //allocate memory for verification, who never shares
    // int* c = allocate_space(n);
    // int* d = allocate_space(n);
    // int* result_checker = allocate_space(n);
    // assign_value(c, d);

    // clock_t start = clock();
    // startTimer(&timer);
    // gettimeofday(&startall, NULL);
    // display_result(result);
    // display_result(resultmp);
    // result[0] = 5703;
    // display_result(result);display_result(resultmp);

    // result = result_addn_pim_nsh(a, b);
    result_add_pim(a, b, result);
    // ex_pointer(result, resultmp);
    // display_result(a);
    // display_result(result);
    // display_result(resu///lt_checker);

    result_mul_pim(result, b, result);
    // display_result(a);
    // result = result_muln(result, b);
    // display_result(result);
    // display_result(result_checker);

    result_min_pim(result, b, result);
    // display_result(a);
    // result = result_minn(result, b);
    // display_result(result);
    // display_result(result_checker);

    // gettimeofday(&stopall, NULL);
    // double runtimeall = getdetlatimeofday(&startall, &stopall);
    // printf("Duration of all is: %.3f s\n", runtimeall);

    //check function

    // validation(c, d, result, result_checker);
    // printf("that's it");
    
    return 0;
}
