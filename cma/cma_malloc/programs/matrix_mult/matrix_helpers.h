float **allocate_matrix(int size);

void print_matrix(float **mat, int size);

void print_matrix_1D(float *mat, int size);

void print_vector(float *v, int size);

float **gen_random_matrix(int size);

float *gen_random_matrix_1D(int size);

void transpose_matrix(float **mat, int size);

void transpose_matrix_1D(float *mat, int size);

float dot_product_m(float **mat1, float **mat2, int size, int row, int col);

float dot_product_v(float *v1, float *v2, int size);

float **naive_matrix_multiply(float **mat1, float **mat2, int size);

float *naive_matrix_multiply_1D(float *mat1, float *mat2, int size);

int compare_matrices(float **mat1, float **mat2, int size);

int compare_matrices_1D(float *mat1, float *mat2, int size);