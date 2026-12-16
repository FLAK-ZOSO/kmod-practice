/** \file proc-8.c
 * A Linux kernel module to hash up to a KiB with SHA-512
 * \details The userspace program opens the procfs file hasher8,
 * 			writes its payload to it and then reads out its hash
 * \note It appends a newline character to the hexadecimal output
 * \todo Userspace side testing of the functionality
 * \see proc-8.py
 */
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/proc_fs.h>
#include <crypto/sha2.h>
#include <linux/stat.h>
#include <linux/minmax.h>

#define PROC8_NAME	"hasher8"
#define PROC8_INPUT_MAX	4096
#define PROC8_HEX_SIZE	(SHA512_DIGEST_SIZE * 2)

struct proc8_ctx {
	struct mutex mut;
	struct sha512_ctx *ctx;
	bool digest_read;
	u8 digest[SHA512_DIGEST_SIZE];
};

static int proc8_open(struct inode *inode, struct file *fptr) {
	struct proc8_ctx *ctx = kzalloc(sizeof(struct proc8_ctx), GFP_KERNEL);
	if (ctx == NULL)
		return -ENOMEM;
	ctx->ctx = kzalloc(sizeof(struct sha512_ctx), GFP_KERNEL);
	if (ctx->ctx == NULL) {
		kfree(ctx);
		return -ENOMEM;
	}

	mutex_init(&ctx->mut);
	sha512_init(ctx->ctx);
	ctx->digest_read = false;
	fptr->private_data = ctx;
	return 0;
}

static ssize_t proc8_read(struct file *fptr, char __user *buffer,
					size_t buffer_size, loff_t *offset) {
	if (buffer_size == 0)
		return 0;
	if (*offset < 0)
		return -EINVAL;
	if (*offset >= PROC8_HEX_SIZE+1)
		return 0;
	struct proc8_ctx *ctx = fptr->private_data;

	mutex_lock(&ctx->mut);
	if (!ctx->digest_read) {
		sha512_final(ctx->ctx, ctx->digest);
		ctx->digest_read = true;
	}
	mutex_unlock(&ctx->mut);

	char hex_digest[PROC8_HEX_SIZE+1];
	for (size_t i = 0; i < SHA512_DIGEST_SIZE; i++)
		scnprintf(hex_digest + i*2, 2+1, "%02x", ctx->digest[i]);
	hex_digest[PROC8_HEX_SIZE] = '\n';

	size_t count = min(buffer_size, (PROC8_HEX_SIZE+1)-(size_t)*offset);
	if (copy_to_user(buffer, hex_digest + *offset, count)) {
		pr_info("copy_to_user failed");
		return -EFAULT;
	}

	*offset += count;
	return count;
}

static ssize_t proc8_write(struct file *fptr, const char __user *buffer,
					size_t buffer_size, loff_t *offset) {
	if (buffer_size == 0)
		return 0;
	if (*offset >= PROC8_INPUT_MAX)
		return -E2BIG;
	if (*offset < 0)
		return -EINVAL;
	struct proc8_ctx *ctx = fptr->private_data;
	mutex_lock(&ctx->mut);
	if (ctx->digest_read)
		return -EINVAL;
	mutex_unlock(&ctx->mut);
	size_t input_buffer_size =
		min(PROC8_INPUT_MAX - (size_t)*offset, buffer_size);
	char *input = kzalloc(input_buffer_size, GFP_KERNEL);
	if (input == NULL)
		return -ENOMEM;

	loff_t tmp_offset = 0;
	ssize_t copied = simple_write_to_buffer(
		input, input_buffer_size,
		&tmp_offset, buffer, buffer_size
	);
	if (copied < 0)
		goto proc8_write_cleanup;

	mutex_lock(&ctx->mut);
	sha512_update(ctx->ctx, input, copied);
	mutex_unlock(&ctx->mut);
	*offset += copied;
proc8_write_cleanup:
	kfree(input);

	return copied;
}

static int proc8_release(struct inode *inode, struct file *fptr) {
	kfree(((struct proc8_ctx*)fptr->private_data)->ctx);
	kfree(fptr->private_data);
	return 0;
}

struct proc_ops fops = {
	.proc_open = proc8_open,
	.proc_write = proc8_write,
	.proc_read = proc8_read,
	.proc_lseek = default_llseek,
	.proc_release = proc8_release,
};
struct proc_dir_entry *proc8_entry;
static const char PROC_NAME[] = "hasher8";

static int __init proc8_init(void) {
	proc8_entry = proc_create(PROC_NAME, S_IRUGO|S_IWUGO, NULL, &fops);
	if (proc8_entry == NULL)
		return -ENOMEM;
	pr_info("Created procfs file %s", PROC_NAME);
	return 0;
}

static void __exit proc8_exit(void) {
	proc_remove(proc8_entry);
	pr_info("Removed procfs file %s", PROC_NAME);
}

module_init(proc8_init);
module_exit(proc8_exit);

MODULE_DESCRIPTION("SHA-512 of up to a KiB");
MODULE_LICENSE("GPL");
