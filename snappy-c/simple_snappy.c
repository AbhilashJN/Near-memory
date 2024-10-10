#include <assert.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/time.h>
#include <pthread.h> 
#include <ctype.h>
#include <unistd.h>
#include "thpool.h"
#include "snappy.h"
#include "../cma/cma_malloc/userlib/contiguousMalloc.h"

size_t g_tot_input_bytes = 0;
size_t g_tot_output_bytes = 0;

struct file_in_mem{
        char *buf;
        size_t size;
};


struct thread_ctx {
        int id;
        struct snappy_env env;
        char *in_path;	
        int numfiles;
        struct file_in_mem *input_files;
        size_t tot_input_bytes;
        size_t tot_output_bytes;
};


void print_usage(){
        printf("\nUsage: simple_snappy <input_files_dir> <num_files_per_thread> <num_threads>\n\n");
        printf("   - input_files_dir: directory which contains the test data files.\n");
        printf("   - num_files_per_thread: number of files in each thread's directory\n");
        printf("   - num_threads: number of threads to run\n");
        printf("\n\n");
        exit(-1);
}

double simulation_time(struct timeval start, struct timeval end) {
        double current_time;
        current_time = ((end.tv_sec + end.tv_usec * 1.0 / 1000000) -
                        (start.tv_sec + start.tv_usec * 1.0 / 1000000));
        return current_time;
}


struct thread_ctx *init_thread_contexts(char *input_dir, int numthreads, int numfiles){
        struct thread_ctx *thread_ctxs = malloc(sizeof(struct thread_ctx) * numthreads);
        if(!thread_ctxs) {
                fprintf(stderr, "Thread context allocation failed \n");
                exit(-1);
        }
        
        for(int tid = 0; tid< numthreads; tid++){
                thread_ctxs[tid].id = tid;
                thread_ctxs[tid].numfiles = numfiles;
                thread_ctxs[tid].input_files = malloc(sizeof(struct file_in_mem) * numfiles);
                thread_ctxs[tid].in_path = malloc(1024);
                strcpy(thread_ctxs[tid].in_path, input_dir);
                strcat(thread_ctxs[tid].in_path, "/");

                int pathlen = strlen(thread_ctxs[tid].in_path);
                sprintf((&thread_ctxs[tid])->in_path+pathlen,"%d",tid+1);

                if (snappy_init_env(&thread_ctxs[tid].env)) {
	    	        printf("failed to init snappy environment\n");
                        exit(-1);
                }
        }


        printf("ctxs initialized\n");

        return thread_ctxs;
}


void clean_up_thread_ctxs(struct thread_ctx *thread_ctxs, int numthreads){
        for(int i=0; i< numthreads; i++){
                free(thread_ctxs[i].input_files);
                free(thread_ctxs[i].in_path);
        }

        free(thread_ctxs);
}


int read_one_file(char *file_path, struct file_in_mem *input_file){
        struct stat finfo;

        FILE *fp = fopen(file_path, "r");
	if(!fp) {
		fprintf(stderr, "cannot open file %s\n", file_path);
		return -1;
	}

        int fd = fileno(fp);
        fstat(fd, &finfo);

        char *buffer = NULL;

        #ifdef USE_CMA
        #ifdef REUSE_CMA
        buffer = reuse_malloc_contiguous(finfo.st_size);
        #else
        buffer = malloc_contiguous(finfo.st_size);
        #endif
        #else
        buffer = malloc(finfo.st_size);
        #endif
        

        if(!buffer){
                printf("Failed to malloc to read file %s\n",file_path);
                exit(-1);  
        }

        int read = fread(buffer, sizeof(char), finfo.st_size, fp);
        if(read != finfo.st_size){
                printf("Failed to read file %s read:%d size:%d\n",file_path,read,finfo.st_size);
                exit(-1);
        }

        input_file->buf = buffer;
        input_file->size = finfo.st_size;

	//FIX:Close the file?
	fclose(fp);
        return 0;
}


int thread_read_files(struct thread_ctx *ctx){
        DIR *mydir = opendir(ctx->in_path);
        struct dirent *entry = NULL;
        assert(mydir);
        int file_idx = 0;

        while (file_idx < ctx->numfiles) {
                entry = readdir(mydir);
                assert(entry);

                char *output = NULL;
                char *input = NULL;
                char fname[1024];

                if (entry->d_type == DT_DIR) 
                	continue;

                if (strlen(entry->d_name) < 4) 
                	continue;
                
                char *filepath = malloc(strlen(ctx->in_path) + 1 + strlen(entry->d_name));
                strcpy(filepath, ctx->in_path);
                strcat(filepath, "/");
                strcat(filepath, entry->d_name);
                

                ctx->input_files[file_idx].buf = NULL;
                ctx->input_files[file_idx].size = 0;

                if(read_one_file(filepath, &ctx->input_files[file_idx]) == 0)
                	file_idx++;

		//FIX: Free after malloc?
		free(filepath);
        }
}


void read_all_files(char *input_dir, int numthreads, int numfiles, struct thread_ctx *thread_ctxs){
        threadpool workerpool = thpool_init(numthreads);
        if(!workerpool){
        printf("%s:FAILED creating thpool with %d threads\n", __func__, numthreads);
                exit(0);
        }
        else{
                fprintf(stderr, "Created %d bg_threads\n", numthreads);
        }

        for(int tid = 0; tid< numthreads; tid++){
                thpool_add_work(workerpool, thread_read_files, (void*)&thread_ctxs[tid]);
        }
        thpool_wait(workerpool);
        thpool_destroy(workerpool);
}



int thread_compress_files(struct thread_ctx *ctx){
        double compress_time=0;
        for(int j=0; j< 1; j++){
        for(int i=0; i < ctx->numfiles; i++){
                
                struct file_in_mem file = ctx->input_files[i];

                ctx->tot_input_bytes += file.size;
                g_tot_input_bytes += file.size;
                size_t outsz = 0;

                char *output = NULL;

                #ifdef USE_CMA
                #ifdef REUSE_CMA
                output = reuse_malloc_contiguous(file.size);
                #else
                output = malloc_contiguous(file.size);
                #endif
                #else
                output = malloc(file.size);
                #endif

                if(!output){
                        printf("failed to malloc for output\n");
                        return -1;
                }

                // memset(output,1,file.size);
                // memset(output,0,file.size);


                struct timeval start, end;

                gettimeofday(&start, NULL);
                if (snappy_compress(&ctx->env, (const char *)file.buf, file.size, output, &outsz) != 0) {
                        printf("compress failed\n");
                }
                gettimeofday(&end, NULL);

                g_tot_output_bytes += outsz;
                ctx->tot_output_bytes = outsz;
                compress_time += simulation_time(start,end);

                #ifdef USE_CMA
                #ifdef REUSE_CMA
                // reuse_free_contiguous(file.buf);
                reuse_free_contiguous(output);
                #else
                // free_contiguous(file.buf, file.size);
                free_contiguous(output, outsz);
                #endif
                #else
                // free(file.buf);
                free(output);
                #endif

                file.buf = NULL;
                output = NULL;

        }
        }
        fprintf(stdout, "Total time for compress: %.2lf s\n", compress_time);

}

int compress_all_files(int numthreads, int numfiles, struct thread_ctx *thread_ctxs){
        threadpool workerpool = thpool_init(numthreads);
        if(!workerpool){
        printf("%s:FAILED creating thpool with %d threads\n", __func__, numthreads);
                exit(0);
        }
        else{
                fprintf(stderr, "Created %d bg_threads\n", numthreads);
        }

        struct timeval start, end;
       
        // start timer
        gettimeofday(&start, NULL);


        for(int tid = 0; tid< numthreads; tid++){
                thpool_add_work(workerpool, thread_compress_files, (void*)&thread_ctxs[tid]);
        }
        thpool_wait(workerpool);
        
        // stop timer
        gettimeofday(&end, NULL);

        double sec = simulation_time(start, end);
        printf("\nAverage throughput: %.2lf MB/s\n",
           g_tot_input_bytes/ sec / 1024 / 1024);

        fprintf(stdout, "tot input sz %zu outsz %zu\n\n", g_tot_input_bytes, g_tot_output_bytes);
        printf("Total time for output buf allocation + compress: %.2lf s\n", sec);


        thpool_destroy(workerpool);
}



int main(int argc, char **argv) {
        if (argc != 4) {
                print_usage();
        }

        char *input_dir = argv[1];
        int num_files = atoi(argv[2]);
        int num_threads = atoi(argv[3]);
        struct timeval start, end;

        #ifdef USE_CMA
        open_cma_device();
        init_cma_regions_list();
        #endif

        // Initialize thread contexts.
        struct thread_ctx *thread_ctxs = init_thread_contexts(input_dir, num_threads, num_files);

        // start timer
        gettimeofday(&start, NULL);

        read_all_files(input_dir, num_threads, num_files, thread_ctxs);
        compress_all_files(num_threads,num_files,thread_ctxs);
        
        // stop timer
        gettimeofday(&end, NULL);


        double sec = simulation_time(start, end);
        printf("Total time for read+compress: %.2lf s\n", sec);


        // clean up
        clean_up_thread_ctxs(thread_ctxs, num_threads);

        #ifdef USE_CMA
        close_cma_device();
        #endif

        return 0;
}
