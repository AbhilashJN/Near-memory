#include <linux/module.h>
#define INCLUDE_VERMAGIC
#include <linux/build-salt.h>
#include <linux/vermagic.h>
#include <linux/compiler.h>

BUILD_SALT;

MODULE_INFO(vermagic, VERMAGIC_STRING);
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

#ifdef CONFIG_RETPOLINE
MODULE_INFO(retpoline, "Y");
#endif

static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0xaee2c2a1, "module_layout" },
	{ 0x4778c17f, "misc_deregister" },
	{ 0x5ef24722, "misc_register" },
	{ 0x296695f, "refcount_warn_saturate" },
	{ 0xe8788401, "dma_free_attrs" },
	{ 0x5b8239ca, "__x86_return_thunk" },
	{ 0xc959d152, "__stack_chk_fail" },
	{ 0x856c0ff4, "remap_pfn_range" },
	{ 0x46cf10eb, "cachemode2protval" },
	{ 0x152d2270, "boot_cpu_data" },
	{ 0x18a3e5ac, "dma_alloc_attrs" },
	{ 0x87a21cb3, "__ubsan_handle_out_of_bounds" },
	{ 0xc5850110, "printk" },
	{ 0xbdfb6dbb, "__fentry__" },
};

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "4B7875B29DFAEACE4DDF586");
