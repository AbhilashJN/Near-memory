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
	{ 0x122c3a7e, "_printk" },
	{ 0x99b8eb00, "misc_register" },
	{ 0x57bc19d2, "down_write" },
	{ 0xce807a25, "up_write" },
	{ 0xff5efc68, "misc_deregister" },
	{ 0xbdfb6dbb, "__fentry__" },
	{ 0xa2ff6c34, "vmf_insert_pfn" },
	{ 0x5b8239ca, "__x86_return_thunk" },
	{ 0xcee2da00, "module_layout" },
};

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "97B7EF3DAC9C3E95E9AB69D");
