#include <linux/module.h>
#include <linux/printk.h>
#include <linux/kernel.h>
#include <linux/moduleparam.h>
#include <linux/init.h>
#include <linux/stat.h>


MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Module experimentation with parameters");
MODULE_AUTHOR("FLAK-ZOSO");

static short int myshort = 1;
static char* mystring = "This is my string";
static int myintarray[2] = { 420, 420 };
static int arr_argc = 0; // Here the count of elements will be stored

static int watched = 69;

module_param(myshort, short, S_IRUSR | S_IWUSR | S_IWGRP | S_IWGRP);
MODULE_PARM_DESC(myshort, "A short integer");

module_param(mystring, charp, 0000);
MODULE_PARM_DESC(mystring, "A short string");

module_param_array(myintarray, int, &arr_argc, 0000);
MODULE_PARM_DESC(myintarray, "A short array of integers");

static int watched_set(const char* val, const struct kernel_param* kp)
{
	int ret = param_set_int(val, kp);
	if (ret) return ret;

	pr_info("watched updated to %d\n", watched);
	return 0;
}

static int watched_get(char* buffer, const struct kernel_param* kp)
{
	int ret = param_get_int(buffer, kp);
	if (ret >= 0)
		pr_info("watched was read\n");

	return ret;
}

static const struct kernel_param_ops watched_ops = {
	.set = watched_set,
	.get = watched_get,
};

module_param_cb(watched, &watched_ops, &watched, 0644);
MODULE_PARM_DESC(watched, "An integer that logs every update");

static int __init hello_init(void)
{
	pr_info("Hello world 5\n\n");
	pr_info("myshort is a short integer: %hd\n", myshort);
	pr_info("mystring is a string: %s\n", mystring);
	
	for (int i = 0; i < ARRAY_SIZE(myintarray); i++)
		pr_info("myintarray[%d] = %d\n", i, myintarray[i]);

	pr_info("got %d arguments for myintarray.\n", arr_argc);
	return 0;
}

static void __exit hello_exit(void)
{
	pr_info("Goodbye, world 5\n");
}

module_init(hello_init);
module_exit(hello_exit);

