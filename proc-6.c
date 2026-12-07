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
	size_t count = len;
	// We ignore the offset unless it's beyond the output
    if (*offset >= len)
		return 0;
	/// \todo SHA-3 calculation
    /// \todo output as hexadecimal, needs 2n+1 buffer size
	strscpy(digest, input, len);
	/// \warning non-NULL-terminated string up here

    count = min(buffer_length, len - (size_t)*offset);
	pr_info("offset=%lld", *offset);
	if (copy_to_user(buffer, digest, count)) {
		pr_info("copy_to_user failed");
		return -EFAULT;
	}
	pr_info("procfile read %s\n", file_pointer->f_path.dentry->d_name.name);
	*offset += count;
	return count;
}

ssize_t procfile_write(struct file *file_pointer, const char __user *buffer,
                        size_t buffer_length, loff_t *offset)
{
	int len = sizeof(input);
	if (*offset >= len)
		return 0;

	size_t count = min(buffer_length, len - (size_t)*offset);
	memset(input, 0, sizeof(input));
	if (copy_from_user(input, buffer, count)) {
		pr_info("copy_from_user failed");
		return -EFAULT;
	}
	pr_info("procfile written %s\n", file_pointer->f_path.dentry->d_name.name);
	*offset += len;
	return count;
}

static const char PROC_NAME[] = "hasher";

static __init int proc6_init(void)
{
	memset(digest, 0, sizeof(digest));
	memset(input, 0, sizeof(input));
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
