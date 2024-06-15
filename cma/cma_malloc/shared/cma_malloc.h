#ifndef __KERNEL__
#include <stdint.h>     // uintptr_t
#include <stdlib.h>     // size_t
#include<sys/types.h>
#endif //__KERNEL__


#define CMA_MALLOC_MAGIC 0xBB
#define CMA_MALLOC_DEVICE_FILENAME "cma_malloc_device"
#define CMA_MALLOC_DEVICE_COMPLETE_FILENAME "/dev/"CMA_MALLOC_DEVICE_FILENAME



struct cma_region_struct {
    size_t size;                /* Size in bytes */
    off_t real_addr;            /* The physical address */
    uintptr_t user_addr;        /* The virtual address in user space */
    int in_use;
};



#define CMA_MALLOC_ALLOC _IOWR(CMA_MALLOC_MAGIC, 0x1, struct cma_space_request_struct)
#define CMA_MALLOC_FREE _IOW(CMA_MALLOC_MAGIC, 0x2, struct cma_space_request_struct)
#define CMA_MALLOC_WRONG _IOW(CMA_MALLOC_MAGIC, 0x3, struct cma_space_request_struct)


/* Debugging defines */
#define VERBOSE_DEBUG     0
#define ACL_DEBUG(...)					\
  do {						\
    printk(KERN_DEBUG "%s (%d): ", __func__, __LINE__);	\
    printk(__VA_ARGS__);			\
    printk(KERN_DEBUG "\n");				\
  } while (0)

#if VERBOSE_DEBUG
# define ACL_VERBOSE_DEBUG(...) ACL_DEBUG(__VA_ARGS__)
#else
# define ACL_VERBOSE_DEBUG(...)
#endif
