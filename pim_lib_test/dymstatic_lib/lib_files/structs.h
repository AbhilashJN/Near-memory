#ifndef __STRUCTS__
#define __STRUCTS__
#include <stdint.h>
#include "../../graph500/omp-csr/bitmap.h"

// struct KNN_Pair {
//     double distance;
//     int index;
// };
typedef struct {
	double **data;             // Actual data of the matrix.
	int32_t rows;              // Rows counter of the matrix.
	int32_t cols;              // Columns counter of the matrix.
    int32_t chunk_offset;      // Offset of this matrix, in its container
                               // array, if it belongs to any.
} matrix_t;

typedef enum {
    CHAR,
    INT,
    FLOAT,
    DOUBLE,
    INT64_T,
    UNKNOWN
} ResultType;

// typedef struct {
//   uint64_t *start;
//   uint64_t *end;
// } bitmap_t;

// typedef struct {
//     int* a;
//     int* b;
//     // int size;
//     int* result;
//     int size;
//     // union {
//     //     int* int_result;
//     //     double* double_result;
//     // } result;
//     // int result_type; //0 for int*, 1 for double*
// } Function_Params;

// typedef struct  {
//     int64_t result;
//     sem_t semaphore;
// } SharedData;



typedef struct {
    void* a;
    void* b;
    void* c;
    void* d;
    void* result;
    void* shared_pointer;
    int size;
    int proc;
    ResultType result_type;
} Function_Params;


typedef struct {
    int64_t* a;
    
    int64_t* c;
    int64_t b;
    // bitmap_t *b1;
    // bitmap_t *b2;
    // union {
        int i;
        int64_t* resultmp;
        // int int_result;
    // } result;
    ResultType result_t;
    int is_int_result;  // 1 for int64, 0 for int
} Function_Params_diff;

typedef struct {
    void* a;
    void* b;
    void* result;
    void* shared_pointer;
    int batch_size; 
    int matrix_size;
    int process_num;
    ResultType result_type;
} Function_Params_mm;

typedef struct {
    const char* name;
    void (*func)(void*, void*, void*);
} FunctionEntry;

typedef struct {
    const char* name;
    // FunctionPtr func;
    void* (*func)(void*, void*);
} FunctionEntry_int;

typedef struct {
    const char* name;
    // FunctionPtr func;
    void* (*func)(void* a, void* b);
} FunctionEntry_diff;

typedef struct {
    const char* name;
    void (*func)(void*, void*, void *, int , int , int, int , int);
} FunctionEntry_mm;

typedef struct {
    const char* name;
    void (*func)(void*, void*, void *, void*, void *);
} FunctionEntry_knn;

typedef struct {
    const char* name;
    void* (*func)(void*);
} FunctionEntry_alloc;

/* old stuffs*/

// typedef struct {
//     const char* name;
//     // FunctionPtr func;
//     int* (*func)(int*, int*);
// } FunctionEntry;

// typedef struct {
//     int64_t* a;
//     int64_t* b;
//     int64_t* result_list;
//     bitmap_t *b1;
//     bitmap_t *b2;
//     int64_t c;
//     int64_t d;
//     int64_t result;
//     int size;
//     ResultType result_type;
//     // union {
//     //     int* int_result;
//     //     double* double_result;
//     // } result;
//     // int result_type; //0 for int*, 1 for double*
// } Function_Params_diff;

// typedef int* (*FunctionPtr)(const Function_Params* );

// typedef struct {
//     const char* name;
//     // FunctionPtr func;
//     void* (*func)(int64_t* a, bitmap_t b, bitmap_t c);
// } FunctionEntry_diff_bit;


#endif