#include "proc-6.h"
#include <linux/uaccess.h>
#include <linux/proc_fs.h>
#include <linux/string.h>

static const struct proc_ops proc_file_fops = {
    .proc_read = procfile_read,
    .proc_write = procfile_write,
};

static struct proc_dir_entry *our_proc_file;
static char digest[64];
static char input[64];

ssize_t procfile_read(struct file *file_pointer, char __user *buffer,
                        size_t buffer_length, loff_t *offset)
{
	int len = sizeof(digest);
	ssize_t ret = len;
	/// \todo SHA-3 calculation

	pr_info("offset=%lld", *offset);
	// We ignore the offset unless it's beyond the output
	if (*offset >= ret || copy_to_user(buffer, digest, len)) {
		pr_info("copy_to_user failed");
		ret = 0;
	} else {
		pr_info("procfile read %s\n", file_pointer->f_path.dentry->d_name.name);
		*offset += len;
	}
	return ret;
}

ssize_t procfile_write(struct file *file_pointer, const char __user *buffer,
                        size_t buffer_length, loff_t *offset)
{
	int len = sizeof(input);
	ssize_t ret = len;
	memset(input, 0, sizeof(input));
	if (*offset >= ret || copy_from_user(input, buffer, len)) {
		pr_info("copy_from_user failed");
		ret = 0;
	} else {
		pr_info("procfile written %s\n", file_pointer->f_path.dentry->d_name.name);
		*offset += len;
	}
	return ret;
}

static const char PROC_NAME[] = "hasher";

static __init int proc6_init(void)
{
	memset(digest, 0, sizeof(digest));
	our_proc_file = proc_create(PROC_NAME, 0644, NULL, &proc_file_fops);
	if (NULL == our_proc_file) {
		pr_alert("Could not create /proc/%s\n", PROC_NAME);
		return -ENOMEM;
	}
	pr_info("Created /proc/%s\n", PROC_NAME);
	return 0;
}

static __exit void proc6_exit(void)
{
	proc_remove(our_proc_file);
	pr_info("Removed /proc/%s\n", PROC_NAME);
}

module_init(proc6_init);
module_exit(proc6_exit);

MODULE_DESCRIPTION("SHA-3 as a service");
MODULE_LICENSE("GPL");
