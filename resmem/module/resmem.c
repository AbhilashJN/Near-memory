#include <linux/module.h>	/* Needed by all modules */
#include <linux/kernel.h>	/* Needed for KERN_INFO */
#include <linux/init.h>		/* Needed for the macros */
#include <linux/mm.h>
#include <linux/miscdevice.h>       // For the MISC_DYNAMIC_MINOR macro and the miscdevice struct
#include <linux/pfn_t.h>
//#include "hello.h"

#include <linux/io.h>		/* phys_to_virt */

#define MEMORY_MAP_ADDRS    0x2680000000	    // From 154GB 


#define RESMEM_MAGIC 0xBB
#define RESMEM_DEVICE_FILENAME "resmem_device"
#define RESMEM_DEVICE_COMPLETE_FILENAME "/dev/"RESMEM_DEVICE_FILENAME

int first=0;

static void aclsoc_vma_open (struct vm_area_struct *vma)
{
 printk(KERN_NOTICE "VMA open, virt %llx, phys %llx\n",
            vma->vm_start, vma->vm_pgoff << PAGE_SHIFT);
}

static void aclsoc_vma_close (struct vm_area_struct *vma)
{
  printk(KERN_NOTICE "VMA close.\n");
}

void get_pmd_phys_addr(struct vm_fault *vmf){
    struct vm_area_struct *vma = vmf->vma;
    unsigned long address = vmf->address;
    struct mm_struct *mm = vma->vm_mm;
    pgd_t *pgdoff = pgd_offset(mm, address);
    p4d_t *p4doff = p4d_offset(pgdoff, address);
    pud_t *pudoff = pud_offset(p4doff, address);
    pmd_t *pmdoff = pmd_offset(pudoff, address);

    if(pmd_none(*pmdoff)){
        printk(KERN_INFO "pmd entry does not exist\n");
    }else{
        unsigned long long phys_ad = pmd_val(*pmdoff);
        printk(KERN_INFO "pmd phys addr value %llu\n", phys_ad);
    }
}


vm_fault_t vma_fault(struct vm_fault *vmf)
{
    struct page *pageptr;
    struct vm_area_struct *vma = vmf->vma;
    unsigned long offset = MEMORY_MAP_ADDRS;
    unsigned long physaddr = vmf->address - vma->vm_start + offset;
    unsigned long pageframe = physaddr >> PAGE_SHIFT;
    unsigned long addr = vmf->address;



    // if (first==0 && !pfn_valid(pageframe)){
    //     printk(KERN_INFO "pfn invalid\n");
    //     // return VM_FAULT_SIGBUS;
    // }

    // unsigned long rem = addr % PMD_SIZE;
    // if(rem < 4097){
    //     printk(KERN_INFO "%lu: rem %lu: \n", addr, rem);
    //     get_pmd_phys_addr(vmf);
    // }

    // if (first==0){
    //     printk(KERN_INFO "first done\n");
    // }

    // first=1;

    // return vmf_insert_pfn_pmd(vmf, __pfn_to_pfn_t(pageframe, PFN_DEV), false);

    return vmf_insert_pfn(vma, vmf->address, pageframe);
}

vm_fault_t vma_huge_fault(struct vm_fault *vmf, unsigned int order){
    printk(KERN_INFO "huge fault called\n");

    return VM_FAULT_FALLBACK;
}


static struct vm_operations_struct simple_nopage_vm_ops = {
  .open =  aclsoc_vma_open,
  .close = aclsoc_vma_close,
  .fault = vma_fault,
  .huge_fault = vma_huge_fault,
};

static int nopage_mmap(struct file *filp, struct vm_area_struct *vma)
{
    unsigned long offset = MEMORY_MAP_ADDRS;
    unsigned long len = vma->vm_end - vma->vm_start;
    unsigned long phys_pageframe = offset >> PAGE_SHIFT;

    printk("mmapping size: %lu at addr %px\n",len, offset);

    // if (!pfn_valid(phys_pageframe)){
    //     printk(KERN_INFO "pfn invalid\n");
    //     // return -EIO;
    // }


    int ret;

    ret = remap_pfn_range(vma, vma->vm_start, phys_pageframe, len, vma->vm_page_prot);
    if (ret < 0) {
        pr_err("could not map the address area\n");
        return -EIO;
    }


    // vma->vm_flags |= VM_DONTEXPAND | VM_DONTDUMP | VM_PFNMAP;
    // vm_flags_set(vma,VM_DONTEXPAND | VM_DONTDUMP | VM_PFNMAP);
    // vma->vm_ops = &simple_nopage_vm_ops;


    return 0;
}





static struct file_operations resmem_fileops = {
    .owner          =   THIS_MODULE,
    .mmap           =   nopage_mmap
};

static struct miscdevice resmem_miscdevice = {
    .minor           =   MISC_DYNAMIC_MINOR,
    .name            =   RESMEM_DEVICE_FILENAME,
    .fops            =   &resmem_fileops,
    .mode            =   S_IRUGO | S_IWUGO,
};


static int __init resmem_init(void){
    int ret;
    ret = misc_register(&resmem_miscdevice);
    if (unlikely(ret)){
        printk("Misc register failed: %d\n", ret);
    } else {
        // dma_dev = resmem_miscdevice.this_device;
        // dma_dev->coherent_dma_mask = DMA_BIT_MASK(64);
        // dma_dev->dma_mask = &dma_dev->coherent_dma_mask;
    }

    printk("RESMEM started\n");

    return ret;
}

static void __exit resmem_exit(void){
    misc_deregister(&resmem_miscdevice);
    printk("RESMEM exit\n");
}

module_init(resmem_init);
module_exit(resmem_exit);

MODULE_LICENSE("GPL");