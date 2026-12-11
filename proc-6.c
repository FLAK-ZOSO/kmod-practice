/** \file proc-6.c
 * \details A Linux kernel module to hash a short string
 * \warning It assumes a single and nonsequential user of the interface
 * 			as it relies on global state and has no concurrency checks.
 */
#include "proc-6.h"
#include <linux/uaccess.h>
#include <linux/proc_fs.h>
#include <linux/string.h>
#include <linux/crypto.h>
#include <crypto/sha2.h>

static const struct proc_ops proc_file_fops = {
	.proc_read = procfile_read,
	.proc_write = procfile_write,
};

static struct proc_dir_entry *our_proc_file;
static struct proc6_input {
	char buffer[64];
	size_t written;
};
static struct proc6_input input;

ssize_t procfile_read(struct file *file_pointer, char __user *buffer,
						size_t buffer_length, loff_t *offset)
{
	size_t count;
	static unsigned char digest[SHA512_DIGEST_SIZE];
	if (*offset >= SHA512_DIGEST_SIZE*2+1)
		return 0;

	/// \note Maybe in the future don't recompute the hash each time
	sha512(input.buffer, input.written, digest);
	// https://codereview.stackexchange.com/q/192329/254422
	char hex_digest[SHA512_DIGEST_SIZE*2+1];

	for (size_t i = 0; i < sizeof(digest); i++) {
		scnprintf(hex_digest + 2*i, 2+1, "%02x", digest[i]);
	}

	const ssize_t hex_len = strlen(hex_digest);
	count = min(buffer_length, hex_len - (size_t)*offset);
	if (copy_to_user(buffer, hex_digest+*offset, count)) {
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
	int len = sizeof(input.buffer);
	if (*offset >= len)
		return 0;

	if (*offset == 0) {
		input.written = 0;
		memset(input.buffer, 0, sizeof(input.buffer));
	}

	size_t count = min(buffer_length, len - (size_t)*offset);
	if (count < buffer_length)
		return -E2BIG;
	if (copy_from_user(input.buffer + *offset, buffer, count)) {
		pr_info("copy_from_user failed");
		return -EFAULT;
	}
	pr_info("procfile written %s\n", file_pointer->f_path.dentry->d_name.name);
	*offset += count;
	input.written += count;
	return count;
}

static const char PROC_NAME[] = "hasher";

static __init int proc6_init(void)
{
	memset(input.buffer, 0, sizeof(input.buffer));
	input.written = 0;
	/// \note 0644 to allow the root user to write and the others to read
	our_proc_file = proc_create(PROC_NAME, 0644, NULL, &proc_file_fops);
	if (NULL == our_proc_file) {
		pr_alert("Could not create procfs file '%s'\n", PROC_NAME);
		return -ENOMEM;
	}
	pr_info("Created procfs file '%s'\n", PROC_NAME);
	return 0;
}

static __exit void proc6_exit(void)
{
	proc_remove(our_proc_file);
	pr_info("Removed procfs file '%s'\n", PROC_NAME);
}

module_init(proc6_init);
module_exit(proc6_exit);

MODULE_DESCRIPTION("SHA-512 as a service");
MODULE_LICENSE("GPL");
