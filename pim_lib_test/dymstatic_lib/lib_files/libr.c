#include "libr.h"

#define CHUNK_SIZE 3000
#define TRANSFER_SIZE 15000

volatile sig_atomic_t child_ready = 0;
volatile sig_atomic_t parent_ready = 0;

void childSignalHandler(int signo) {
    if (signo == SIGUSR1) {
        child_ready = 1;
    }
}

void parentSignalHandler(int signo) {
    if (signo == SIGUSR2) {
        parent_ready = 1;
    }
}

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

#define TYPE int
void* execute_wrapped_function(FunctionEntry function, Function_Params* params) {

    int status = -1;
    int proc_num = params->proc;
    int n = params->size;
    if(n < proc_num){
        printf("too much process than data to process!\n");
        return;
    }
    int chunk_size = n / proc_num;
    size_t result_size;

    switch (params->result_type) {
        case INT:
            #undef TYPE
            #define TYPE int
            result_size = sizeof(int);
            break;
        case DOUBLE:
            #undef TYPE
            #define TYPE double
            result_size = sizeof(double);
            break;
        case FLOAT:
            #undef TYPE
            #define TYPE float
            result_size = sizeof(float);
            break;
        case CHAR:
            #undef TYPE
            #define TYPE char
            result_size = sizeof(char);
            break;
        case INT64_T:
            #undef TYPE
            #define TYPE int64_t
            result_size = sizeof(int64_t);
            break;
        default:
            printf("This type is not supported in this version\n");
            return NULL;
    }

    for(int proc = 0; proc < proc_num; proc++){
        pid_t child_pid;
        child_pid = fork();

        if (child_pid == -1) {
            perror("Fork failed");
            exit(EXIT_FAILURE);
        }

        if (child_pid == 0) { 
            int start_index = proc * chunk_size;
            int end_index = (proc == proc_num - 1) ? n : (proc + 1) * chunk_size;

            // handle boundary
            if (proc == proc_num - 1) {
                chunk_size = end_index - start_index;
            }

            int shared_mem_size = chunk_size * result_size;

            TYPE* shared_a = mmap(NULL, shared_mem_size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
            TYPE* shared_b = mmap(NULL, shared_mem_size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
            TYPE* shared_result = mmap(NULL, shared_mem_size, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);

            for (int i = start_index; i < end_index; i++) {
                (shared_a)[i - start_index] = ((TYPE*)params->a)[i];
                (shared_b)[i - start_index] = ((TYPE*)params->b)[i];
            }

            if (params->result_type != UNKNOWN) {
                function.func(shared_a, shared_b, shared_result);
            } else {
                printf("This type is not supported in this version\n");
            }

            for (int i = start_index; i < end_index; i++) {
                ((TYPE*)params->result)[i] = (shared_result)[i - start_index];
            }

            // Clean up shared memory for this child
            munmap(shared_a, shared_mem_size);
            munmap(shared_b, shared_mem_size);
            munmap(shared_result, shared_mem_size);

            exit(EXIT_SUCCESS);
        }
    }

    pid_t all_child_pid;
    while((all_child_pid = wait(&status)) > 0);
}


void* execute_wrapped_function_knn(FunctionEntry_knn function, Function_Params* params) {

    // int status = -1;

    // pid_t child_pid;
    // child_pid = fork();

    // if (child_pid == -1) {
    //     perror("Fork failed");
    //     exit(EXIT_FAILURE);
    // }

    // if (child_pid == 0) { 
        if (params->result_type == UNKNOWN) {
            function.func(params->a, params->b, params->c, params->d, params->result);
        } else {
            printf("This type is not supported in this version\n");
        }
    //     exit(EXIT_SUCCESS);
    // } else { 
    //     if (wait(&status) == -1) {
    //         perror("Wait failed");
    //         exit(EXIT_FAILURE);
    //     }

    //     status = 0;
    // }
}

void* execute_wrapped_function_mm(FunctionEntry_mm function, Function_Params_mm* params) {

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
        case INT64_T:
            result_size = sizeof(int);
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

struct SharedData {
    int64_t result;
    sem_t semaphore;
};

void execute_wrapped_function_old_64(FunctionEntry_diff function, Function_Params_diff* params) {
    int status = -1;
    int pos = 0;
    // Create a shared memory segment
    struct SharedData* shared_data = (struct SharedData*)mmap(NULL, sizeof(struct SharedData), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (shared_data == MAP_FAILED) {
        perror("Shared memory creation failed");
        exit(EXIT_FAILURE);
    }

    // Initialize the semaphore in shared memory
    if (sem_init(&(shared_data->semaphore), 1, 0) != 0) {
        perror("Semaphore initialization failed");
        exit(EXIT_FAILURE);
    }

    pid_t child_pid;
    child_pid = fork();

    if (child_pid == -1) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (child_pid == 0) { 
        params->resultmp[pos] = (int64_t)function.func(params->a, params->b);
        sem_post(&(shared_data->semaphore));
        exit(EXIT_SUCCESS);
    } else { 
        if (wait(&status) == -1) {
            perror("Wait failed");
            exit(EXIT_FAILURE);
        }
        sem_wait(&(shared_data->semaphore));
        // params->resultmp[pos] = shared_data->result;

        munmap(shared_data, sizeof(struct SharedData));
        sem_destroy(&(shared_data->semaphore));
    }
}

// old version
void execute_wrapped_function_old_pipe(FunctionEntry_diff function, Function_Params* params) {
    int pipe_fd[2];
    int status = -1;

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

        // Execute the wrapped function in the child
        int* child_result = function.func(params->a, params->b);

        // Write the result to the pipe
        write(pipe_fd[1], child_result, params->size * sizeof(int));
        close(pipe_fd[1]);
        // printf("got here!\n");
        status = 0;

        // Clean up memory and exit the child process
        free(child_result);
        exit(EXIT_SUCCESS);
    } else { // Parent process
        close(pipe_fd[1]);

        if (wait(&status) == -1) {
            perror("Wait failed");
            exit(EXIT_FAILURE);
        }

        // Read the result from the pipe and store it in params->result
        read(pipe_fd[0], params->result, params->size * sizeof(int));
        close(pipe_fd[0]);
    }
}

void execute_wrapped_function_pipe(FunctionEntry_diff function, Function_Params* params) {
    int pipe_fd[2];
    signal(SIGUSR1, childSignalHandler);
    signal(SIGUSR2, parentSignalHandler);

    if (pipe(pipe_fd) == -1) {
        perror("Pipe creation failed");
        exit(EXIT_FAILURE);
    }

    pid_t child_pid = fork();

    if (child_pid == -1) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }

    if (child_pid == 0) { // Child process
        close(pipe_fd[0]);

        int* child_result = (int*) malloc (params->size * sizeof(int));
        child_result = function.func(params->a, params->b);

        long total_written = 0;
        int chunk_size1 = 0;
        

        //child first chunk
        if(TRANSFER_SIZE <= params->size)
            chunk_size1 = TRANSFER_SIZE;
        else
            chunk_size1 = params->size;
        // printf("%d\n", chunk_size1);

        // int* child_result1 = (int*)malloc(chunk_size1 * sizeof(int));

        // Execute the wrapped function in the child for the current chunk
        // int* chunk_data1 = child_result;
        // display_result(chunk_data1);
        // printf("chunk size is: %d\n", chunk_size1);
        // display_result(child_result1);

        
        int num_written1 = write(pipe_fd[1], child_result, chunk_size1 * sizeof(int));
        // display_result(chunk_data1);
        // free(chunk_data1);

        if (num_written1 == -1) {
            perror("Write failed");
            exit(EXIT_FAILURE);
        }

        total_written += num_written1; 
        // printf("child write: %d\n", total_written);
        // printf("child write: %d\n", total_written/sizeof(int));
        kill(getppid(), SIGUSR2);
        if(total_written/sizeof(int) >= params->size)
            goto end;

        while (total_written/sizeof(int) < params->size) {
            while(!child_ready)
                pause();
            
            // printf("Child: Parent is ready. Proceeding...\n");

            int chunk_size = CHUNK_SIZE;
            if (params->size - total_written/sizeof(int) < chunk_size) {
                chunk_size = params->size - total_written/sizeof(int);
            }
            // printf("chunk size is: %d\n", CHUNK_SIZE);
            // printf("total is: %d\n", n);
            printf("total_written is: %d\n", total_written/sizeof(int));
            // printf("chunk_size is: %d\n", chunk_size);
            // printf("I'm here\n");
            // printf("I'm here\n");
            // printf("total is: %d\n", n);
            // printf("chunk size is: %d", chunk_size);
            // int* child_result = (int*)malloc(chunk_size * sizeof(int));

            // Execute the wrapped function in the child for the current chunk
            
            // printf("I'm here\n");
            // Copy the chunk result into child_result
            // memcpy(child_result + (total_written / sizeof(int)), chunk_data, chunk_size);
            // memcpy(child_result, chunk_data, chunk_size);

            int bytes_written = write(pipe_fd[1], child_result + (total_written / sizeof(int)), chunk_size * sizeof(int));
            // free(chunk_data);

            if (bytes_written == -1) {
                perror("Write failed");
                exit(EXIT_FAILURE);
            }

            total_written += bytes_written; 
            
            int total_num = total_written / sizeof(int);

            // printf("write integers: %ld\n", total_num);

            // If we've written a chunk of 16000 integers, wait for the parent to acknowledge
            if (total_num % TRANSFER_SIZE == 0 || total_num == params->size) {
                // printf("Child: Waiting for parent's signal...\n");
                fflush(stdout);
                kill(getppid(), SIGUSR2); // Send a signal to the parent

                // Wait for the parent's signal to continue
                // while (!parent_ready) {
                //     pause();
                // }
                // printf("Child: parent's signal is back.\n");

                child_ready = 0;
            }
            if(total_num == params->size)
                goto end;
        }

        // Close and exit the child process when less than 16000 integers are left
        end:
        close(pipe_fd[1]);
        exit(EXIT_SUCCESS);
    } else { // Parent process
        close(pipe_fd[1]);
        // signal(SIGUSR1, parentSignalHandler);

        // Wait for the child to signal readiness
        // printf("Parent: Child is ready. Proceeding...\n");

        // Read the result from the pipe and store it in params->result
        // int* result = (int*)malloc(n * sizeof(int));
        long total_read = 0;
        // char child_ack;

        while (total_read / sizeof(int) < params->size) {

            while (!parent_ready) {
                pause();
            }
            // printf("Parent: Child is ready. Proceeding...\n");
            int chunk_size = CHUNK_SIZE;

            // if(CHUNK_SIZE <= n)
            //     chunk_size = CHUNK_SIZE;
            // else    
            //     chunk_size = n;

            if (params->size - total_read/sizeof(int) < chunk_size) {
                chunk_size = params->size - total_read/sizeof(int);
            }
            // printf("chunk_size parent: %d\n", chunk_size);

            // read(pipe_fd[0], &child_ack, 1);

            // int number_read = read(pipe_fd[0], result + total_read, chunk_size);
            int bytes_read = read(pipe_fd[0], params->result + total_read / sizeof(int), chunk_size * sizeof(int));
            // display_result(params->result);
            // printf("byte_Read parent: %d\n", number_read);

            if (bytes_read == -1) {
                perror("Read failed");
                exit(EXIT_FAILURE);
            }

            total_read += bytes_read;
            int total_num = total_read / sizeof(int);
            // printf("read: %ld\n", total_num);

            // If the child has written 15000 integers, acknowledge to let it continue
            if (total_num % TRANSFER_SIZE == 0 || total_num == params->size) {
                printf("Parent: Sending signal to child to continue.\n");
                // printf("I'm here\n");
                // fflush(stdout);
                //  printf("I'm here\n");

                // child_ready = 1; // Set the flag to indicate the child is ready

                // kill(child_pid, SIGUSR1); // Send a signal to the child
                // while (!parent_ready) {
                //     pause();
                // }
                kill(child_pid, SIGUSR1);

                parent_ready = 0;
                // printf("I'm here\n");
            }
            if(total_num >= params->size)
                break;
        }

        // Close the read end of the pipe in the parent
        close(pipe_fd[0]);

        // Store the result in params->result
        // params->result = result;
        // display_result(params->result);
        // display_result(result);

        // Clean up memory
        // free(result);
    }

}


// void execute_wrapped_function_old_64(FunctionEntry_diff function, Function_Params_diff* params) {

//     int status = -1;
//     int pos = 0;
//     sem_t semaphore;

//     if (sem_init(&semaphore, 1, 0) != 0) {
//         perror("Semaphore initialization failed");
//         exit(EXIT_FAILURE);
//     }

//     pid_t child_pid;
//     child_pid = fork();

//     if (child_pid == -1) {
//         perror("Fork failed");
//         exit(EXIT_FAILURE);
//     }

//     if (child_pid == 0) { 

        
//         params->resultmp[pos] = (int64_t)function.func(params->a, params->b);
//         sem_post(&semaphore);

//         exit(EXIT_SUCCESS);
//     } else { 

//         if (wait(&status) == -1) {
//             perror("Wait failed");
//             exit(EXIT_FAILURE);
//         }
//         sem_wait(&semaphore);
//         sem_destroy(&semaphore);
//     }
// }


// void* execute_wrapped_alloc_function(FunctionEntry_alloc function, Function_Params* params) {
//     // Allocate memory using mmap with MAP_SHARED flag for shared memory
//     params->result = (int*)mmap(NULL, params->size * sizeof(int), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
//     printf("shared memory success!\n");

//     if (params->result == MAP_FAILED) {
//         perror("mmap");
//         exit(EXIT_FAILURE);
//     }

//     params->result = function.func(params->size);
// }

// void execute_wrap

// void execute_wrapped_function(FunctionEntry function, Function_Params* params) {
//     int pipe_fd[2];
//     int write_pipe_fd[2]; // Separate pipe for writing in the child

//     if (pipe(pipe_fd) == -1 || pipe(write_pipe_fd) == -1) {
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
//         close(pipe_fd[1]); // Close the write end of the read pipe in the child
//         close(write_pipe_fd[0]); // Close the read end of the write pipe in the child

        // int total_written = 0;
        // int* child_result = (int*)malloc(n * sizeof(int));

        // while (total_written < n * sizeof(int)) {
        //     int chunk_size = CHUNK_SIZE * sizeof(int);
        //     if (n * sizeof(int) - total_written < chunk_size) {
        //         chunk_size = n * sizeof(int) - total_written;
        //     }

        //     // Execute the wrapped function in the child for the current chunk
        //     int* chunk_data = function.func(params->a + (total_written / sizeof(int)), params->b + (total_written / sizeof(int)));

        //     // Copy the chunk result into child_result
        //     memcpy(child_result + (total_written / sizeof(int)), chunk_data, chunk_size);

        //     free(chunk_data);

        //     int bytes_written = write(write_pipe_fd[1], child_result + (total_written / sizeof(int)), chunk_size);
        //     if (bytes_written == -1) {
        //         perror("Write failed");
        //         exit(EXIT_FAILURE);
        //     }

        //     total_written += bytes_written;
        //     printf("%d\n", total_written);
        // }

//         // Process the data in child_result as needed

//         close(write_pipe_fd[1]); // Close the write end of the write pipe in the child
//         free(child_result);
//         exit(EXIT_SUCCESS);
//     } else {
//         close(pipe_fd[0]); // Close the read end of the read pipe in the parent
//         close(write_pipe_fd[1]); // Close the write end of the write pipe in the parent
        
//         // Read the results from the child process through pipe_fd
//         read(pipe_fd[0], params->result, n * sizeof(int));
//         // display_result(params->result);

//         close(write_pipe_fd[0]);
//     }
// }

// void execute_wrapped_function_old_bit(FunctionEntry_diff_bit function, Function_Params_diff* params) {
//     int status = -1;
//     int pos = 1;

//     // // Create a shared memory segment
//     // struct SharedData* shared_data = (struct SharedData*)mmap(NULL, sizeof(struct SharedData), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
//     // if (shared_data == MAP_FAILED) {
//     //     perror("Shared memory creation failed");
//     //     exit(EXIT_FAILURE);
//     // }

//     // // Initialize the semaphore in shared memory
//     // if (sem_init(&(shared_data->semaphore), 1, 0) != 0) {
//     //     perror("Semaphore initialization failed");
//     //     exit(EXIT_FAILURE);
//     // }

//     // pid_t child_pid;
//     // child_pid = fork();

//     // if (child_pid == -1) {
//     //     perror("Fork failed");
//     //     exit(EXIT_FAILURE);
//     // }

//     // if (child_pid == 0) { 
//         params->resultmp[pos] = (int64_t)function.func(params->a, *(params->b1), *(params->b2));
//         // sem_post(&(shared_data->semaphore));
//     //     exit(EXIT_SUCCESS);
//     // } else { 
//     //     if (wait(&status) == -1) {
//     //         perror("Wait failed");
//     //         exit(EXIT_FAILURE);
//     //     }
//         // sem_wait(&(shared_data->semaphore));
//         // params->resultmp[pos] = shared_data->result;

//         // Clean up shared memory and semaphore
//         // munmap(shared_data, sizeof(struct SharedData));
//         // sem_destroy(&(shared_data->semaphore));
//     // }
// }
    





