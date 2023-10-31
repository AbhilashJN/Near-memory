#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main() {
    int pipe_fd[2];
    if (pipe(pipe_fd) == -1) {
        perror("Pipe creation failed");
        exit(EXIT_FAILURE);
    }

    int max_pipe_size = 0;
    int size_increment = 4096;  // Increment size for testing

    // Try to allocate increasingly larger buffers until it fails
    while (1) {
        char* buffer = (char*)malloc(max_pipe_size + size_increment);
        if (buffer == NULL) {
            break;
        }

        max_pipe_size += size_increment;
        free(buffer);
    }

    printf("Maximum pipe buffer size: %d bytes\n", max_pipe_size);
    printf("Maximum pipe buffer can have: %ld ints\n", max_pipe_size/sizeof(int));

    close(pipe_fd[0]);
    close(pipe_fd[1]);

    return 0;
}
