int semaphore_create(int sem_key, int num_procs);

void semaphore_delete(int sem_id);

void semaphore_init(int sem_id, int sem_num, int init_value, int num_procs);

void semaphore_release(int sem_id, int sem_num);

void semaphore_release_all(int sem_id, int num_procs);

void semaphore_reserve(int sem_id, int sem_num);

void semaphore_reserve_all(int sem_id, int num_procs);