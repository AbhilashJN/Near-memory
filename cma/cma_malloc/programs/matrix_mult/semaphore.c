#include <stdlib.h>
#include <sys/sem.h>

union semun
{
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

int semaphore_create(int sem_key, int num_procs)
{
    int semid = semget((key_t)sem_key, num_procs, 0666 | IPC_CREAT);
    return semid;
}

void semaphore_delete(int sem_id)
{
    union semun arg;
    arg.val = 1;
    semctl(sem_id, 0, IPC_RMID, arg);
}

void semaphore_init(int sem_id, int sem_num, int init_value, int num_procs)
{
    union semun arg;
    arg.val = 1;

    // Use semctl to initialize a semaphore
    for (int i = 0; i < num_procs; i++)
    {
        semctl(sem_id, i, SETVAL, arg);
    }
}

void semaphore_release(int sem_id, int sem_num)
{
    // Use semop to release a semaphore
    struct sembuf *sb = malloc(sizeof(struct sembuf));
    sb[0].sem_num = sem_num;
    sb[0].sem_op = 1;
    sb[0].sem_flg = 0;

    semop(sem_id, sb, 1);
    free(sb);
}

void semaphore_release_all(int sem_id, int num_procs)
{
    // Use semop to acquire a semaphore
    struct sembuf *sb = malloc(num_procs * sizeof(struct sembuf));
    for (int i = 0; i < num_procs; i++)
    {
        sb[i].sem_num = i;
        sb[i].sem_op = 1;
        sb[i].sem_flg = 0;
    }

    semop(sem_id, sb, num_procs);
    free(sb);
}

void semaphore_reserve(int sem_id, int sem_num)
{
    // Use semop to acquire a semaphore
    struct sembuf *sb = malloc(sizeof(struct sembuf));
    sb[0].sem_num = sem_num;
    sb[0].sem_op = -1;
    sb[0].sem_flg = 0;
    semop(sem_id, sb, 1);
    free(sb);
}

void semaphore_reserve_all(int sem_id, int num_procs)
{
    // Use semop to acquire a semaphore
    struct sembuf *sb = malloc(num_procs * sizeof(struct sembuf));
    for (int i = 0; i < num_procs; i++)
    {
        sb[i].sem_num = i;
        sb[i].sem_op = -1;
        sb[i].sem_flg = 0;
    }

    semop(sem_id, sb, num_procs);
    free(sb);
}