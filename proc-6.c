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
static unsigned char digest[SHA512_DIGEST_SIZE];
static char input[64];

ssize_t procfile_read(struct file *file_pointer, char __user *buffer,
						size_t buffer_length, loff_t *offset)
{
	size_t count = sizeof(digest);
	// We ignore the offset unless it's beyond the output
	if (*offset >= SHA512_DIGEST_SIZE*2)
		return 0;

	sha512(input, strlen(input), digest);
	// https://codereview.stackexchange.com/q/192329/254422
	char hex_digest[SHA512_DIGEST_SIZE*2+1];
	memset(hex_digest, 0, SHA512_DIGEST_SIZE*2+1);

	for (size_t i = 0; i < sizeof(digest); i++) {
		scnprintf(hex_digest + 2*i, 2+1, "%02x", digest[i]);
	}

	const ssize_t hex_len = strlen(hex_digest);
	count = min(buffer_length, hex_len - (size_t)*offset);
	pr_info("offset=%lld", *offset);
	if (copy_to_user(buffer, hex_digest, count)) {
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

	if (*offset == 0)
		memset(input, 0, sizeof(input));

	size_t count = min(buffer_length, len - (size_t)*offset);
	if (copy_from_user(input + *offset, buffer, count)) {
		pr_info("copy_from_user failed");
		return -EFAULT;
	}
	pr_info("procfile written %s\n", file_pointer->f_path.dentry->d_name.name);
	*offset += count;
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

MODULE_DESCRIPTION("SHA-512 as a service");
MODULE_LICENSE("GPL");
