#ifndef __STRUCTS__
#define __STRUCTS__

typedef enum {
    CHAR,
    INT,
    FLOAT,
    DOUBLE,
    UINT64_T,
    UNKNOWN
} ResultType;

typedef struct {
    void* a;
    void* b;
    void* result;
    void* shared_pointer;
    int size;
    ResultType result_type;
} Function_Params;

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
    void (*func)(void*, void*, void *, int , int , int, int , int);
} FunctionEntry_mm;

typedef struct {
    const char* name;
    void* (*func)(void);
} FunctionEntry_alloc;

#endif