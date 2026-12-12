// SPDX-License-Identifier: GPL-2.0
#include <linux/crypto.h>
#include <linux/errno.h>
#include <linux/fs.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/proc_fs.h>
#include <linux/slab.h>
#include <linux/string.h>
#include <linux/uaccess.h>
#include <crypto/sha2.h>

#define PROC7_NAME	"hasher7"
#define PROC7_INPUT_MAX	4096
#define PROC7_HEX_SIZE	(SHA512_DIGEST_SIZE * 2)

struct proc7_ctx {
	struct mutex lock;
	size_t digest_len;
	char digest[PROC7_HEX_SIZE + 1];
};

static int proc7_open(struct inode *inode, struct file *file)
{
	struct proc7_ctx *ctx;

	ctx = kzalloc(sizeof(*ctx), GFP_KERNEL);
	if (!ctx)
		return -ENOMEM;

	mutex_init(&ctx->lock);
	file->private_data = ctx;
	return 0;
}

static int proc7_release(struct inode *inode, struct file *file)
{
	kfree(file->private_data);
	return 0;
}

static ssize_t proc7_write(struct file *file, const char __user *buffer,
			   size_t count, loff_t *ppos)
{
	struct proc7_ctx *ctx = file->private_data;
	u8 raw_digest[SHA512_DIGEST_SIZE];
	char *input;
	size_t i;

	if (*ppos != 0) // Only allows full reads
		return -EINVAL;
	if (!count)
		return 0;
	if (count > PROC7_INPUT_MAX)
		return -E2BIG;

	input = memdup_user(buffer, count);
	if (IS_ERR(input))
		return PTR_ERR(input);

	sha512(input, count, raw_digest);
	kfree(input);

	mutex_lock(&ctx->lock);
	for (i = 0; i < sizeof(raw_digest); i++)
		scnprintf(ctx->digest + i * 2, 3, "%02x", raw_digest[i]);
	ctx->digest[PROC7_HEX_SIZE] = '\n';
	ctx->digest_len = PROC7_HEX_SIZE + 1;
	*ppos = 0;
	mutex_unlock(&ctx->lock);

	return count;
}

static ssize_t proc7_read(struct file *file, char __user *buffer,
			  size_t count, loff_t *ppos)
{
	struct proc7_ctx *ctx = file->private_data;
	ssize_t ret;

	mutex_lock(&ctx->lock);
	ret = simple_read_from_buffer(buffer, count, ppos,
				      ctx->digest, ctx->digest_len);
	mutex_unlock(&ctx->lock);

	return ret;
}

static const struct proc_ops proc7_ops = {
	.proc_open	= proc7_open,
	.proc_read	= proc7_read,
	.proc_write	= proc7_write,
	.proc_lseek	= default_llseek,
	.proc_release	= proc7_release,
};

static struct proc_dir_entry *proc7_entry;

static int __init proc7_init(void)
{
	proc7_entry = proc_create(PROC7_NAME, 0600, NULL, &proc7_ops);
	if (!proc7_entry)
		return -ENOMEM;

	pr_info("proc-7: created /proc/%s\n", PROC7_NAME);
	return 0;
}

static void __exit proc7_exit(void)
{
	proc_remove(proc7_entry);
	pr_info("proc-7: removed /proc/%s\n", PROC7_NAME);
}

module_init(proc7_init);
module_exit(proc7_exit);

MODULE_DESCRIPTION("Per-open SHA-512 procfs example");
MODULE_LICENSE("GPL");
