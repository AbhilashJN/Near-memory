#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>
#include "../lib.h"
#include "../shlib.h"

static int n = 10;

int* result_add(int* a, int* b){
    int* c = (int*) malloc (n * sizeof(int));
    for(int i = 0; i < n; i++){
        c[i] = a[i] + b[i];
    }
    return c;
}

int* result_mul(int* a, int* b){
    int* c = (int*) malloc (n * sizeof(int));
    for(int i = 0; i < n; i++){
        c[i] = a[i] * b[i];
    }
    return c;
}

int* result_min(int* a, int* b){
    int* c = (int*) malloc (n * sizeof(int));
    for(int i = 0; i < n; i++){
        c[i] = a[i] * b[i];
    }
    return c;
}

void display_result(const int* re){
    pid_t pid = getpid();
    printf("PID %d: \n", pid);
    for (int i = 0; i < n; i++)
        printf("%d ", re[i]);
    printf("\n");
}

int main() {
    int* a = (int*)malloc(n * sizeof(int));
    int* b = (int*)malloc(n * sizeof(int));
    int* result = (int*)malloc(n * sizeof(int));
    int* resultmp = (int*)malloc(n * sizeof(int));

    for (int i = 0; i < n; i++) {
        a[i] = i+1;
        b[i] = i+1;
    }

    FunctionEntry functions[] = {
        {"result_add", result_add},
        {"result_mul_pim", result_mul},
        {"result_min", result_min},
    };

    result = result_add(a, b);
    display_result(result);

    result = result_mul_pim(result, b);
    display_result(result);

    result = result_min(result, b);
    display_result(result);

    Function_Params params;
    params.a = a;
    params.b = b;
    params.result = result;

    for(int i = 0; i < sizeof(functions) / sizeof(functions[0]); i++){
        const char* fuct_name = functions[i].name;
        FunctionPtr fuct = functions[i].func;

        if(strstr(fuct_name, "pim") != NULL) {

            fuct(&params);
            display_result(params.result);
        }else{

            fuct(&params);
            display_result(params.result);
        }

    }

    free(a);
    free(b);
    free(result);

    return 0;
}
