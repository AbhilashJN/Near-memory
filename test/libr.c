#include "libr.h"

pthread_mutex_t shared_mutex = PTHREAD_MUTEX_INITIALIZER;
void display_result_matrix(const float* matrix, const int matrix_size){
    printf("printf out the current matrix: \n");
    for (int i = 0; i < matrix_size * matrix_size; i++) {
        printf("%f ", matrix[i]);
        if((i+1) % matrix_size == 0)
            printf("\n");
    }
    printf("\n");
}

void execute_wrapped_function(FunctionEntry function, Function_Params* params) {

    int status = -1;

    pid_t child_pid;
    child_pid = fork();

    if (child_pid == -1) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (child_pid == 0) { 
        if (params->result_type == INT) {
            function.func(params->a, params->b, params->result);
        } else {
            printf("This type is not supported in this version\n");
        }
        exit(EXIT_SUCCESS);
    } else { 
        if (wait(&status) == -1) {
            perror("Wait failed");
            exit(EXIT_FAILURE);
        }

        status = 0;
    }
}

void execute_wrapped_function_mm(FunctionEntry_mm function, Function_Params_mm* params) {

    int BLOCK_SIZE = params->batch_size;
    int matrix_size = params->matrix_size;
    int best_number = sqrt(params->process_num);
    if(best_number != 4)
      best_number++;
    int process_num = best_number * best_number;
    int chunk_size = matrix_size / best_number;  
    if(chunk_size % BLOCK_SIZE != 0){
      BLOCK_SIZE -= chunk_size % BLOCK_SIZE;
    //   printf("it's not a good block size, shrinking to %d.\n", BLOCK_SIZE);
    }

    // #ifdef DEBUG 
    //     printf("the matrix size is: %d\n", matrix_size);
    //     printf("the chunk size is: %d\n", chunk_size);
    //     printf("the best number is %d\n", best_number);
    //     printf("the process number is: %d\n", process_num);
    //     printf("the block size %d.\n", BLOCK_SIZE);
    // #endif

    for (int chnum = 0; chnum < process_num; chnum++) {

        pid_t child_pid;
        child_pid = fork();

        if (child_pid == -1) {
            perror("fork failed\n");
            exit(EXIT_FAILURE);
        }

        if (child_pid == 0) {

        //devide tasks for each process
        int row = (chnum / best_number) * chunk_size; 
        int col = (chnum % best_number) * chunk_size;

        function.func(params->a, params->b, params->result, row, col, chunk_size, matrix_size, BLOCK_SIZE);

        exit(EXIT_SUCCESS);
        } else if (child_pid < 0) {
            perror("FORK FAILURE!\n");
            exit(EXIT_FAILURE);
        }
    }

    int status;
    pid_t all_child_pid;
    while((all_child_pid = wait(&status)) > 0);
    // display_result_matrix(params->result, matrix_size);

}

// void execute_wrapped_nsh_function(FunctionEntry function, Function_Params* params) {
//     int pipe_fd[2];
//     int status = -1;

//     if (pipe(pipe_fd) == -1) {
//         perror("Pipe creation failed");
//         exit(EXIT_FAILURE);
//     }

//     pid_t child_pid;
//     child_pid = fork();
//     printf("fork complete\n");

//     if (child_pid == -1) {
//         perror("Fork failed");
//         exit(EXIT_FAILURE);
//     }

//     if (child_pid == 0) { // Child process
//         close(pipe_fd[0]);

//         // Execute the wrapped function in the child
//         int* child_result = function.func(params->a, params->b);
//         display_result(child_result);

//         // Write the result to the pipe
//         write(pipe_fd[1], child_result, n * sizeof(int));
//         close(pipe_fd[1]);

//         // Clean up memory and exit the child process
//         free(child_result);
//         exit(EXIT_SUCCESS);
//     } else { // Parent process
//         close(pipe_fd[1]);

//         if (wait(&status) == -1) {
//             perror("Wait failed");
//             exit(EXIT_FAILURE);
//         }

//         // Check if child process exited successfully
//         if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
//             // Read the result from the pipe and store it in params->result
//             read(pipe_fd[0], params->result, n * sizeof(int));
//             display_result(params->result);
//         } else {
//             printf("Child process failed.\n");
//             // Handle the error appropriately
//         }

//         close(pipe_fd[0]);
//     }
// }
// void execute_wrapped_function(FunctionEntry function, Function_Params* params) {
//     int pipe_fd[2];

//     if (pipe(pipe_fd) == -1){
//         perror("Pipe creation failed");
//         exit(EXIT_FAILURE);
//     }

//     pid_t child_pid;
//     child_pid = fork();

//     if (child_pid == -1) {
//         perror("Fork failed");
//         exit(EXIT_FAILURE);
//     }

//     if (child_pid == 0) { // Child process
//         close(pipe_fd[0]);

//         // Execute the wrapped function in the child
//         int* child_result = function.func(params->a, params->b);
//         // display_result(child_result);

//         // Write the result to the pipe
//         write(pipe_fd[1], child_result, n * sizeof(int));
//         close(pipe_fd[1]);

//         // Clean up memory and exit the child process
//         free(child_result);
//         exit(EXIT_SUCCESS);
//     } else { // Parent process
//         close(pipe_fd[1]);

//         int status;
//         if (wait(&status) == -1) {
//             perror("Wait failed");
//             exit(EXIT_FAILURE);
//         }

//         // Read the result from the pipe and store it in params->result
//         read(pipe_fd[0], params->result, n * sizeof(int));
//         close(pipe_fd[0]);
//     }
// }

void* execute_wrapped_alloc_function(FunctionEntry_alloc function, Function_Params* params) {
    size_t result_size = 0;

    switch (params->result_type) {
        case INT:
            result_size = sizeof(int);
            break;
        case DOUBLE:
            result_size = sizeof(double);
            break;
        case FLOAT:
            result_size = sizeof(float);
            break;
        case CHAR:
            result_size = sizeof(char);
            break;
        default:
            printf("this type is not supported in this version");
            break;
    }

    params->shared_pointer = mmap(NULL, params->size * result_size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

    if (params->shared_pointer == MAP_FAILED) {
        perror("mmap");
        exit(EXIT_FAILURE);
    }
    return params->shared_pointer;
}
