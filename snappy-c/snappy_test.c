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
#include "thpool.h"

#include "snappy.h"
#include "../cma/cma_malloc/userlib/contiguousMalloc.h"

#ifdef _NMP
        // #ifdef _USE_THREADING
        //         static void CompressData(char *read_dir);
        // #else
        #include <stdatomic.h>
        static void CompressData(void *cntxt);

        // #endif
        #include "wrap_snappy.h"
#else
        struct thrd_cntxt {
            int id;
        	struct snappy_env env;	
        	char *in_path;
        	char *out_path;
        	size_t tot_input_bytes;
        	size_t tot_output_bytes;
        };
#endif

#ifdef _POSIX
#define OUTPUT_DIR "output_dir/"
#else
#define OUTPUT_DIR "output_dir/"
#endif
#define FILEPERM 0666

#define DEFAULT_N 300000
#define DEFAULT_P 1
#define DEFAULT_P_SETUP 40
#define DEFAULT_CHILD 1
// #define NMTX (P * P)
#define EDGEPROB 0.1

//check how to use large malloc

int n = 10;
int p = 20;

int N = DEFAULT_N;
int P = DEFAULT_P;
int CHILD = DEFAULT_CHILD;
int P_setup = DEFAULT_P_SETUP;
int NMTX;

static int use_mmap;
static int use_nvmalloc;

char g_buf[4096];



size_t g_tot_input_bytes = 0;
size_t g_tot_output_bytes = 0;
static int g_snappy_init = 0;
struct snappy_env g_snappy_env;
double compress_time=0;
int g_completed=0;

threadpool workerpool = NULL;


struct thrd_cntxt *cntxt = NULL;



double simulation_time(struct timeval start, struct timeval end) {
        double current_time;
        current_time = ((end.tv_sec + end.tv_usec * 1.0 / 1000000) -
                        (start.tv_sec + start.tv_usec * 1.0 / 1000000));
        return current_time;
}

FILE *cls_file;
static char *ReadFromFile(int cntr, size_t *size, char *filename,
                          char *read_dir) {
        char *input = NULL;
        size_t bytes = 0;
        FILE *fp = NULL;
        char filearr[512];
        char *nvptr = NULL;
        size_t fsize = 0;

        cls_file = NULL;
        if (strlen(filename) < 4) return NULL;
        bzero(filearr, 512);
        strcpy(filearr, read_dir);
        strcat(filearr, "/");
        strcat(filearr, filename);

        fp = fopen(filearr, "r");
        if (fp == NULL) {
                fprintf(stdout, "open failed for %s \n", filearr);
                return NULL;
        }

	int fd=fileno(fp);
	posix_fadvise(fd, 0, 0, POSIX_FADV_SEQUENTIAL);  // Or use another advice option


        cls_file = fp;
        fseek(fp, 0L, SEEK_END);
        fsize = ftell(fp);
        fseek(fp, 0, SEEK_SET);
        if (fsize < 1) {
                *size = 0;
                return NULL;
        }
        
        // SWITCH TO CONTIG
        #ifdef USE_CMA
                input = (char *)malloc_contiguous(fsize);
        #else
                input = (char *)malloc(fsize);
        #endif

        bytes = 0;
        while(bytes < fsize){
        	bytes += fread(input+bytes, 1, fsize, fp);
	}
        if(!bytes) {
        	fprintf(stdout, "invalid input data %s", filearr);
            *size = 0;

            #ifdef USE_CMA
                // printf("err free input addr: %p\n", input);

                free_contiguous(input, fsize);
            #else
                free(input);
            #endif

            input = NULL;
            return NULL;
        }
        *size = bytes;

	posix_fadvise(fd, 0, 0, POSIX_FADV_DONTNEED);

        fclose(fp);
        return input;
}


unsigned long tot_time = 0;
struct timeval start_io, end_io;

void WritetoFile(char *str, char *filename, size_t len) {
        FILE *fp = fopen(filename, "wb");
       
        if (fp == NULL) {
                perror(filename);
                exit(1);
        }
        // printf("file name is %s\n", str);
        // printf("size is %d\n", len);
        int ret = fwrite(str, len, 1, fp);
        //  exit(0);
        if (ret != 1) {
                perror("fwrite");
                // exit(1);
                fclose(fp); // Close the file before exiting on error
                exit(EXIT_FAILURE);
        }
        
        fclose(fp);
}

/*
// struct thrd_cntxt {
//     int id;
// 	struct snappy_env env;	
// 	char *in_path;
// 	char *out_path;
// 	size_t tot_input_bytes;
// 	size_t tot_output_bytes;
// };
*/
// #ifndef _USE_THREADING
// static void CompressData(char *read_dir) {
// #else
static void CompressData(void *cntxt) {
// #endif

    int cntr = 0;
    FILE *fp;
    char buffer[1024];
    char output_dir[1024];
    size_t outsz = 0;
    FILE *outfp = NULL;
    size_t datasize;
    struct timeval t0,t1;
    long diff;
    struct snappy_env local_env = g_snappy_env;


#ifdef _USE_THREADING
	struct thrd_cntxt *thrdcntxt = (struct thrd_cntxt *)cntxt;
	char *read_dir = thrdcntxt->in_path;

	local_env = thrdcntxt->env;
	strcpy(output_dir, thrdcntxt->out_path);

#ifdef _DEBUG
        printf("thread in_path is %s\n", thrdcntxt->in_path);
        printf("thread out_path is %s\n", thrdcntxt->out_path);
#endif

#else
        /* Create output dir for compressed files */
        mkdir(OUTPUT_DIR, 0755);
        strcpy(output_dir, OUTPUT_DIR);
#endif
        DIR *mydir = opendir(read_dir);
        struct dirent *entry = NULL;

        assert(mydir);
        entry = readdir(mydir);
        assert(entry);
        
        /*
         * if snappy compression environment variable is not set,
         * then initialize it.
         */

        while ((entry = readdir(mydir)) != NULL) {
                char *output = NULL;
                char *input = NULL;
                char fname[1024];

                cls_file = NULL;
                if (entry->d_type == DT_DIR) 
                	//goto next;
                	continue;
                if (strlen(entry->d_name) < 4) 
                	//goto next;
                	continue;

#ifdef _ENABLE_TIMER
                gettimeofday(&start_t, NULL);
#endif
                input = NULL;
#ifdef _POSIX
                input = ReadFromFile(cntr, &datasize, entry->d_name, read_dir);
#else
                input = ReadFromFile_Devfs(cntr, &datasize, entry->d_name, read_dir);
#endif
                // printf("input addr: %p\n", input);
                if (!input) {
                        fprintf(stdout,"failed %s \n",entry->d_name);
                        continue;
                }

                if (!datasize) 
			continue;

                bzero(fname, 1024);
                strcpy(fname, (char *)output_dir);
                strcat(fname, entry->d_name);
                strcat(fname, ".comp");
                // SWITCH TO CONTIG
                #ifdef USE_CMA
                        output = (char *)malloc_contiguous(datasize * 2);
                #else
                        output = (char *)malloc(datasize * 2);
                #endif
                assert(output);
                // printf("output addr: %p\n", output);

                g_tot_input_bytes += datasize;
                // printf("size is %d\n", g_tot_input_bytes);
#ifdef _USE_THREADING
                thrdcntxt->tot_input_bytes += datasize;
#endif
                
                if (snappy_compress(&local_env, (const char *)input, datasize, output, &outsz) != 0) {
                        printf("compress failed\n");
                }
                
                
                if (!use_mmap && !use_nvmalloc) {
                    if (input) {
                        #ifdef USE_CMA
                                // printf("err3 free input addr: %p\n", input);

                                free_contiguous(input, datasize);
                        #else
                                free(input);
                        #endif
                        input = NULL;
                    }
                }
                g_tot_output_bytes += outsz;
#ifdef _USE_THREADING
                thrdcntxt->tot_output_bytes += outsz;
#endif
// exit(0);
		/*Writes to output file and compresses data*/
                if (output && outsz && entry) {
                        WritetoFile(output, fname, outsz);
                }
// exit(0);
                if (output) {
                        #ifdef USE_CMA
                                // printf("free output addr: %p\n", output);
                                free_contiguous(output, datasize*2);
                        #else
                                free(output);
                        #endif
                       output = NULL;
                }

                if (input) {
                        #ifdef USE_CMA
                                // printf("free input addr: %p\n", input);
                                free_contiguous(input, datasize);
                        #else
                                free(input);
                        #endif
                       input = NULL;
                }

#ifdef _ENABLE_TIMER
                gettimeofday(&end_t, NULL);
                compress_time += simulation_time(start_t, end_t);
#endif
        }
	g_completed++;
        // printf("here\n");
}



void generate_path(struct thrd_cntxt *cntxt, char *str, int tdx) 
{
	int pathlen = 0;

	cntxt->in_path = (char *)malloc(1024);
	cntxt->out_path = (char *)malloc(1024);
	//memset(cntxt->in_path, '0', 1024);
	//memset(cntxt->out_path, '0', 1024);
	strcpy(cntxt->in_path, (char*)str);
	strcat(cntxt->in_path,"/");

	strcpy(cntxt->out_path, (char*)str);
	mkdir(cntxt->out_path, 0755);

	strcat(cntxt->out_path,"/OUT");

	pathlen = strlen(cntxt->in_path);
	sprintf(cntxt->in_path+pathlen,"%d",tdx);

	pathlen = strlen(cntxt->out_path);
	sprintf(cntxt->out_path+pathlen,"%d",tdx);

	mkdir(cntxt->out_path, 0755);
	strcat(cntxt->out_path,"/");
	//fprintf(stderr, "OUTPUT %s \n", cntxt->out_path);
}


void thread_perform_compress(char *str, int numthreads) {

    struct timeval start, end;
    double sec = 0;

#ifdef _USE_THREADING

	int tdx = 0;
    workerpool = thpool_init(numthreads);
    if(!workerpool){
        printf("%s:FAILED creating thpool with %d threads\n", __func__, numthreads);
		exit(0);
    }
    else{
        fprintf(stderr, "Created %d bg_threads\n", numthreads);
    }

	cntxt = (struct thrd_cntxt *)malloc(sizeof(struct thrd_cntxt) * numthreads);
	if(!cntxt) {
		fprintf(stderr, "Thread allocation failed \n");
		return;
	}
#endif

	for (tdx=0; tdx < numthreads; tdx++) {

		int pathlen=0;
		generate_path(&cntxt[tdx], str, tdx+1);
                cntxt[tdx].id = tdx;

                if (snappy_init_env(&cntxt[tdx].env)) {
                        printf("failed to init snappy environment\n");
                        return; 
                }
	}

    gettimeofday(&start, NULL);


	for (tdx=0; tdx < numthreads; tdx++) {
                #ifdef _NMP
		thpool_add_work(workerpool, CompressData_pim, (void*)&cntxt[tdx]);
                #else
		thpool_add_work(workerpool, CompressData, (void*)&cntxt[tdx]);
                #endif
        }
	thpool_wait(workerpool);

	g_tot_input_bytes = 0;
	g_tot_output_bytes = 0; 

	for (tdx=0; tdx < numthreads; tdx++) {
		g_tot_input_bytes += cntxt[tdx].tot_input_bytes;
		g_tot_output_bytes += cntxt[tdx].tot_output_bytes;
	}

    gettimeofday(&end, NULL);
    sec = simulation_time(start, end);
    printf("Total time: %.2lf s\n", sec);
    printf("Average throughput: %.2lf MB/s\n",
           g_tot_input_bytes/ sec / 1024 / 1024);

    fprintf(stdout, "tot input sz %zu outsz %zu\n", g_tot_input_bytes, g_tot_output_bytes);
	thpool_destroy(workerpool);
}


int main(int argc, char **argv) {
        if (argc < 3) {
                fprintf(stdout, "enter directory and thread count to compress \n");
                return 0;
        }

        if (argc > 3) {
                return 0;
        }

        #ifdef USE_CMA
            open_cma_device();
        //     init_cma_regions_list();
        #endif

        P = 1;
        CHILD = 1;
        #ifdef _NMP
        setup_shared_memory();
        // initialize_package_status(0, CHILD);

        // print_package_table_status();
        assert(startEngine(p));
        #endif

        thread_perform_compress(argv[1], atoi(argv[2]));
        #ifdef _NMP
        assert(stopEngine(p));
        #endif

        #ifdef USE_CMA
                // free_all_cmas();
                close_cma_device();
        #endif

        return 0;
}
