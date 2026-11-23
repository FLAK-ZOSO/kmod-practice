/**
 * \brief hello-1.c - The simplest kernel module
 */
#include <linux/module.h> // Needed by all modules
#include <linux/printk.h> // pr_info


static int __init hello_init(void) {
	pr_info("Hello world 1.\n");
	return 0;
}

static void __exit hello_exit(void) {
	pr_info("Goodbye world 1.\n");
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_DESCRIPTION("Just an hello world");
MODULE_LICENSE("GPL");

