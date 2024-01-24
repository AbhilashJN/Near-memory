#ifndef __PARAMS_H__
#define __PARAMS_H__

typedef struct params_input{
    int matrix_size;
    int child_process_number;
    int batch_size;
    int warm;
}params;

static params get_input(int argc, const char** argv){
    params p;
    p.matrix_size = 10;
    p.child_process_number = 1;
    p.batch_size = 16;
    p.warm = 2;

    int tmp;
    while((tmp = getopt(argc, argv, "m:c:b:w:h")) >= 0){
        switch(tmp){
            case 'm': p.matrix_size = atoi(optarg);  break;
            case 'c': p.child_process_number = atoi(optarg); break;
            case 'b': p.batch_size = atoi(optarg); break;
            case 'w': p.warm = atoi(optarg); break;
            case 'h': printf("-m (your matrix size, default 10)\n-c (your child process number, default 1)\n-b (your block size, default 16)\n-w (your warm up iterations, default 2)\n"); exit(0);   break;
            default:
                printf("unregnized option:\n");
                exit(0);
        }
    }
    return p;

}

#endif