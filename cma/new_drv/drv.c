// Linux headers
#include <linux/fs.h>               // Because this is a character device
#include <linux/miscdevice.h>       // For the MISC_DYNAMIC_MINOR macro and the miscdevice struct
#include <linux/stat.h>             // Has permission macros
#include <linux/module.h>           // Contains the THIS_MODULE macro
#include <linux/mutex.h>            // Declares the mutex
#include <linux/slab.h>             // Kmalloc/kfree
#include <linux/uaccess.h>          // copy_from_user and copy_to_user
#include <linux/dma-mapping.h>      // dma_alloc_*, dma_free
#include <asm/uaccess.h>            // access_ok
#include <linux/list.h>             // The linked list
#define CMA_MALLOC_MAGIC 0xBB
#define CMA_MALLOC_DEVICE_FILENAME "cma_malloc_device"
#define CMA_MALLOC_DEVICE_COMPLETE_FILENAME "/dev/"CMA_MALLOC_DEVICE_FILENAME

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
#define MAX_ADDR_MAP_ENTRIES (PAGE_SIZE/sizeof(struct addr_map_elem))


/**
 * YOU DO NOT WANT TO USE CMA LIKE THIS
 *
 * There is no good reason to have physically continious memory unless a different device is involved.
 * If a different device is involved, you want to write a driver.
 *
 * This code is a nice exercise and can be used while developing hardware. Try not to use it in production.
 *
 * The code can be made nicer with kref, mmap open and mmap close callback functions.
 * This is omitted here because it is not worth the effort for now.
 * This also means that resource leaking on process crash is basically a given.
 * The file drivers/rapidio/devices/rio_mport_cdev.c gives a nice example of proper resource handling
 * No efforts to clean up are made when this module is removed from the kernel
 */

struct Allocation {
    dma_addr_t dma_handle;
    size_t size;
    void* cpu_addr;
    struct list_head list;
    struct task_struct* caller;
};
static struct device* dma_dev;

struct addr_map_elem {
  unsigned long vm_start;
  size_t size;
  void *cpu_addr;
  dma_addr_t dma_handle;
  struct kref ref;
};


struct addr_map_elem addr_map[MAX_ADDR_MAP_ENTRIES];

static void free_map_info (struct addr_map_elem *info)
{
  if (info->vm_start != 0) {
    ACL_DEBUG (KERN_DEBUG "free_map_info on vaddr %p, dma 0x%x\n", info->cpu_addr, info->dma_handle);
    dma_free_coherent(dma_dev,
            info->size,
            info->cpu_addr,
            info->dma_handle);
    memset (info, 0, sizeof(*info) * 1);
  }
}


static void aclsoc_release_mmap_memory (struct kref *ref)
{
  struct addr_map_elem *info = container_of(ref, struct addr_map_elem, ref);
  free_map_info (info);
}


/* aclsoc_vma_open and _close will are called during mmap/munmp
 * operation. There are no direct call to these functions in this
 * driver. */
static void aclsoc_vma_open (struct vm_area_struct *vma)
{
  struct addr_map_elem *info = vma->vm_private_data;
  kref_get(&info->ref);
}

static void aclsoc_vma_close (struct vm_area_struct *vma)
{
  struct addr_map_elem *info = vma->vm_private_data;
  kref_put(&info->ref, aclsoc_release_mmap_memory);
}

static struct vm_operations_struct aclsoc_vm_ops = {
  .open =  aclsoc_vma_open,
  .close = aclsoc_vma_close,
};



static int cma_malloc_mmap(struct file* fptr, struct vm_area_struct* vma){
  printk (KERN_INFO "mmap started\n");

  
  int iMapInfo;
  size_t size = vma->vm_end - vma->vm_start;
  size_t allocated_size = size;
  void *kalloc_memory = NULL;
  dma_addr_t dma_handle;
  struct addr_map_elem *info = NULL;

  /* Make sure we have space to store this allocation */
  for (iMapInfo = 0; iMapInfo < MAX_ADDR_MAP_ENTRIES; iMapInfo++) {
    if (addr_map[iMapInfo].vm_start == 0) break;
  }

  printk (KERN_INFO "found mapinfo slot\n");


  if (iMapInfo == MAX_ADDR_MAP_ENTRIES) {
    printk (KERN_DEBUG "Out of addr_map buffers!\n");
    return -ENOMEM;
  }
  info = &(addr_map[iMapInfo]);

  printk (KERN_INFO "map info slot addr %p\n",info);

  kalloc_memory = dma_alloc_coherent(dma_dev, allocated_size, &dma_handle, GFP_KERNEL);
  if (kalloc_memory == NULL) {
    printk (KERN_INFO "alloc coherent failed%p\n",kalloc_memory);
    return -ENOMEM;
  }

  printk (KERN_INFO "alloc coherent %p\n",kalloc_memory);


  // kmalloc returns "kernel logical addresses".
  // __pa()          maps "kernel logical addresses" to "physical addresses".
  // remap_pfn_range maps "physical addresses" to "user virtual addresses".
  // kernel logical addresses are usually just physical addresses with an offset.
  // Make the pages uncache-able. Otherwise, will run into consistency issues.
  vma->vm_page_prot = pgprot_noncached(vma->vm_page_prot);
  if (remap_pfn_range(vma, vma->vm_start,
                      dma_handle >> PAGE_SHIFT,
                      size,
                      vma->vm_page_prot) < 0) {
    return -EAGAIN;
  }

  printk (KERN_INFO "pg prot set \n");


  info->vm_start = vma->vm_start;
  info->size = allocated_size;
  info->cpu_addr = kalloc_memory;
  info->dma_handle = dma_handle;
  kref_init(&info->ref);

  vma->vm_ops = &aclsoc_vm_ops;
  vma->vm_private_data = info;

  return 0;
}

/* Free all DMA buffers here, just in case the user forgot some */
void free_contiguous_memory(void) {

  int iMapInfo;
  for (iMapInfo = 0; iMapInfo < MAX_ADDR_MAP_ENTRIES; iMapInfo++) {
    free_map_info(&(addr_map[iMapInfo]));
  }
}



static struct file_operations cma_malloc_fileops = {
    .owner          =   THIS_MODULE,
    .mmap           =   cma_malloc_mmap
};




static struct miscdevice cma_malloc_miscdevice = {
    .minor           =   MISC_DYNAMIC_MINOR,
    .name            =   CMA_MALLOC_DEVICE_FILENAME,
    .fops            =   &cma_malloc_fileops,
    .mode            =   S_IRUGO | S_IWUGO,
};


static int __init cma_malloc_init(void){
    int ret;
    ret = misc_register(&cma_malloc_miscdevice);
    if (unlikely(ret)){
        printk("Misc register failed: %d\n", ret);
    } else {
        dma_dev = cma_malloc_miscdevice.this_device;
        dma_dev->coherent_dma_mask = DMA_BIT_MASK(64);
        dma_dev->dma_mask = &dma_dev->coherent_dma_mask;
    }

    printk("CMA MALLOC started\n");

    return ret;
}

static void __exit cma_malloc_exit(void){
    misc_deregister(&cma_malloc_miscdevice);
    printk("CMA MALLOC exit\n");
}

module_init(cma_malloc_init);
module_exit(cma_malloc_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Dummy <dummy@dummy.com>");
MODULE_DESCRIPTION("Provides a way to pass a chunk of CMA space to userspace, including its physical address");
MODULE_VERSION("1.0");
