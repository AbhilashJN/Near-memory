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
	{ 0x97651e6c, "vmemmap_base" },
	{ 0x856c0ff4, "remap_pfn_range" },
	{ 0xc5850110, "printk" },
	{ 0xbdfb6dbb, "__fentry__" },
	{ 0x5b8239ca, "__x86_return_thunk" },
	{ 0xa94a09bb, "mem_section" },
	{ 0x152d2270, "boot_cpu_data" },
};

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "FEFF3A000E31BE3C7DA4391");
