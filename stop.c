#include <linux/module.h>
#include <linux/kernel.h>

MODULE_LICENSE("GPL");

static void __exit end_module(void)
{
	pr_info("Yo, end!");
}


module_exit(end_module);

