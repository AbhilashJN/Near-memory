#include <linux/module.h>
#include <linux/export-internal.h>
#include <linux/compiler.h>

MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0x5b8239ca, "__x86_return_thunk" },
	{ 0xe3325355, "remap_pfn_range" },
	{ 0xff5efc68, "misc_deregister" },
	{ 0x72d79d83, "pgdir_shift" },
	{ 0x3426ac54, "boot_cpu_data" },
	{ 0xdad13544, "ptrs_per_p4d" },
	{ 0x62b5f83e, "pv_ops" },
	{ 0xd4ec10e6, "BUG_func" },
	{ 0x1d19f77b, "physical_mask" },
	{ 0x7cd8d75e, "page_offset_base" },
	{ 0xa648e561, "__ubsan_handle_shift_out_of_bounds" },
	{ 0xa2ff6c34, "vmf_insert_pfn" },
	{ 0xbdfb6dbb, "__fentry__" },
	{ 0x99b8eb00, "misc_register" },
	{ 0x122c3a7e, "_printk" },
	{ 0xcee2da00, "module_layout" },
};

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "95996CC5AF541EED8FC6705");
