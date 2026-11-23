/**
 * \brief hello-1.c - The simplest kernel module
 */
#include <linux/module.h> // Needed by all modules
#include <linux/printk.h> // pr_info

MODULE_DESCRIPTION("Just an hello world");
MODULE_AUTHOR("FLAK-ZOSO");
MODULE_LICENSE("GPL");

static int hello_data __initdata = 4;

static int __init hello_init(void) {
	pr_info("Hello world %d.\n", hello_data);
	return 0;
}

static void __exit hello_exit(void) {
	// pr_info("Goodbye world %d.\n", hello_data);
	// \note __initdata is freed immediately after initialization,
	// 	 thus cannot be used here
	pr_info("Goodbye world 4.\n");
}

module_init(hello_init);
module_exit(hello_exit);

