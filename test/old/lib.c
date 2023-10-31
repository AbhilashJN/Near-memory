#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <string.h>

#include "structs.h"

#define n 10

// void fun(void){
//     printf("fun() called from a static library\n");
// }



// int* result_min(int* a, int* b){
//     int* c = (int*) malloc (n * sizeof(int));
//     for(int i = 0; i < n; i++){
//         c[i] = a[i] - b[i];
//     }
//     return c;
// }

// int* result_mul(Function_Params* params){
//     int* c = (int*) malloc (n * sizeof(int));
//     // printf("in result_mul: \n");
//     // display_result(params->result);
//     for(int i = 0; i < n; i++){
//         c[i] = params->result[i] * params->b[i];
//     }
//     return c;
// }

// int* result_min(Function_Params* params){
//     // int* c = (int*) malloc (n * sizeof(int))
//     for(int i = 0; i < n; i++){
//         params->result[i] = params->result[i] - params->b[i];
//     }
    
//     // params->result = c;
// }

// void display_result(const int* re){
//     pid_t pid = getpid();
//     printf("PID %d: \n", pid);
//     for (int i = 0; i < n; i++)
//         printf("%d ", re[i]);
//     printf("\n");
// }

#define WRAP_FUNCTION(func) int* func##_pim(int* a, int* b) {\
    int* result = func(a, b); \
    display_result(result); \
    return result; \
}

WRAP_FUNCTION(result_add)
WRAP_FUNCTION(result_mul)
WRAP_FUNCTION(result_min)

#define WRAP_FUNCTION(func) int* func##_pim(int* a, int* b) {

    FunctionEntry functions;
    const char* fuct_name = functions.name;
    FunctionPtr fuct = functions.func;

    Function_Params params;
    params.a = a;
    params.b = b;

    int pipe_fd[2];

    if (pipe(pipe_fd) == -1) {
        perror("Pipe creation failed");
        exit(EXIT_FAILURE);
    }

    pid_t child_pid;
    child_pid = fork();

    if (child_pid == -1) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (child_pid == 0) { // Child process
        close(pipe_fd[0]); 

        // Execute the result_mul function in the child
        int* child_result = fuct(&params);; // Assuming result_mul takes 'a' and 'b' arguments

        // Write the result to the pipe
        write(pipe_fd[1], child_result, n * sizeof(int));
        close(pipe_fd[1]);

        // Clean up memory and exit the child process
        free(child_result);
        exit(EXIT_SUCCESS);
    } else { 
        close(pipe_fd[1]); 

        int status;
        if (wait(&status) == -1) {
            perror("Wait failed");
            exit(EXIT_FAILURE);
        }

        // Read the result from the pipe and store it in params->result
        read(pipe_fd[0], params->result, n * sizeof(int));
        close(pipe_fd[0]);

        // Display the result in the parent process
        // printf("Result in parent process:\n");
        // display_result(params->result);
    }
}