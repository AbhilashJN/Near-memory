int init_workers(int num_procs);

void worker_work(float *shared_mat, int c_sem_id, int p_sem_id, int num_procs, int size, int worker_id);

void parent_work(float *shared_mat, int c_sem_id, int p_sem_id, int num_procs, int size, int enable_verify);