#include <linux/module.h>
#include <linux/kernel.h>

MODULE_LICENSE("GPL");

static int __init start_module(void)
{
	pr_info("Yo, start!");
	return 0;
}


module_init(start_module);

