#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <limits.h>
#include <time.h>
#include <assert.h>
#include "../dymstatic_lib/lib_files/structs.h"
#include "../dymstatic_lib/timer.h"

// #include "../libr.h"
#include "../dymstatic_lib/lib_files/libr.h"
#include "../dymstatic_lib/lib_files/shlib.h"

#define PRINT(fmt, ...)             printf(fmt "\n", ##__VA_ARGS__)

// int n = INT_MAX;
int n = 500000000;
// float total_time = 0;
// float allocate_time = 0;

void ex_pointer(int* a, int* b){
    int* tmp = a;
    a = b;
    b = tmp;
}

void assign_value(int* a, int* b){
    for (int i = 0; i < n; i++) {
        a[i] = i+1;
        b[i] = i+1;
    }
}

void validation_real(const int* result, const int* result_checker){
    for(int i = 0; i < n; i++)
        assert(result_checker[i] == result[i]);
}

void validation(const int* c, const int* d, int* result, int* result_checker){
    Timer timer1;
    // clock_t end_new = clock();
    startTimer(&timer1);
    result_checker = result_addn(c, d);
    // validation_real(result, result_checker);
    // display_result(result);

    result_checker = result_muln(result_checker, d);
    // validation_real(result, result_checker);
    // display_result(result_checker);

    result_checker = result_minn(result_checker, d);
    validation_real(result, result_checker);
    // display_result(result);
    // display_result(result_checker);

    stopTimer(&timer1);
    PRINT("Time: %f", getElapsedTime(timer1));

    
}

int main() {
    //allocate memory for shared or not, but for pim conputation
    Timer timer;
    int* a = allocate_space(n);
    int* b = allocate_space(n);
    int* result = allocate_space(n);
    assign_value(a, b);
    // display_result(a);

    //allocate memory for verification, who never shares
    int* c = allocate_space(n);
    int* d = allocate_space(n);
    int* result_checker = allocate_space(n);
    assign_value(c, d);

    // clock_t start = clock();
    startTimer(&timer);
    // display_result(result);
    // display_result(resultmp);
    // result[0] = 5703;
    // display_result(result);display_result(resultmp);

    // result = result_addn_pim_nsh(a, b);
    result = result_add_pim(a, b);
    // ex_pointer(result, resultmp);
    // display_result(result);
    // display_result(result_checker);

    result = result_mul(result, b);
    // result = result_muln(result, b);
    // display_result(result);
    // display_result(result_checker);

    result = result_min(result, b);
    // result = result_minn(result, b);
    // display_result(result);
    // display_result(result_checker);

    stopTimer(&timer);
    PRINT("Time: %f", getElapsedTime(timer));

    validation(c, d, result, result_checker);

    //check function

    // clock_t end_new = clock();
    // startTimer(&timer1);
    // result_checker = result_add(c, d);
    // // display_result(result_checker);

    // result_checker = result_mul(result_checker, d);
    // // display_result(result_checker);

    // result_checker = result_min(result_checker, d);
    // // display_result(result);
    // // display_result(result_checker);

    // stopTimer(&timer1);
    // PRINT("Time: %f", getElapsedTime(timer1));


    // for(int i = 0; i < n; i++)
    //     assert(result_checker[i] == result[i]);

    return 0;
}
