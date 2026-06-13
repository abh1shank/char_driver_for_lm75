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
	{ 0x1c303cee, "validate_usercopy_range" },
	{ 0x88db9f48, "__check_object_size" },
	{ 0x6b10bee1, "_copy_to_user" },
	{ 0x3213f038, "mutex_unlock" },
	{ 0x19dee613, "__fortify_panic" },
	{ 0xe3ec2f2b, "alloc_chrdev_region" },
	{ 0x8210eaf7, "cdev_init" },
	{ 0xa16ad3bf, "cdev_add" },
	{ 0x97f1974a, "class_create" },
	{ 0xc91f8e78, "device_create" },
	{ 0xc18f83ba, "cdev_del" },
	{ 0x6091b333, "unregister_chrdev_region" },
	{ 0x10bc749c, "class_destroy" },
	{ 0x8a092dcb, "device_destroy" },
	{ 0x13c49cc2, "_copy_from_user" },
	{ 0x87a21cb3, "__ubsan_handle_out_of_bounds" },
	{ 0xbdfb6dbb, "__fentry__" },
	{ 0x122c3a7e, "_printk" },
	{ 0x5b8239ca, "__x86_return_thunk" },
	{ 0x4dfa8d4b, "mutex_lock" },
	{ 0xa916b694, "strnlen" },
	{ 0x6e012bbe, "module_layout" },
};

static const u32 ____version_ext_crcs[]
__used __section("__version_ext_crcs") = {
	0x1c303cee,
	0x88db9f48,
	0x6b10bee1,
	0x3213f038,
	0x19dee613,
	0xe3ec2f2b,
	0x8210eaf7,
	0xa16ad3bf,
	0x97f1974a,
	0xc91f8e78,
	0xc18f83ba,
	0x6091b333,
	0x10bc749c,
	0x8a092dcb,
	0x13c49cc2,
	0x87a21cb3,
	0xbdfb6dbb,
	0x122c3a7e,
	0x5b8239ca,
	0x4dfa8d4b,
	0xa916b694,
	0x6e012bbe,
};
static const char ____version_ext_names[]
__used __section("__version_ext_names") =
	"validate_usercopy_range\0"
	"__check_object_size\0"
	"_copy_to_user\0"
	"mutex_unlock\0"
	"__fortify_panic\0"
	"alloc_chrdev_region\0"
	"cdev_init\0"
	"cdev_add\0"
	"class_create\0"
	"device_create\0"
	"cdev_del\0"
	"unregister_chrdev_region\0"
	"class_destroy\0"
	"device_destroy\0"
	"_copy_from_user\0"
	"__ubsan_handle_out_of_bounds\0"
	"__fentry__\0"
	"_printk\0"
	"__x86_return_thunk\0"
	"mutex_lock\0"
	"strnlen\0"
	"module_layout\0"
;

MODULE_INFO(depends, "");


MODULE_INFO(srcversion, "4BD01DD1DB930278BD6BE76");
