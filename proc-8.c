#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/proc_fs.h>
#include <crypto/sha2.h>
#include <linux/stat.h>

#define PROC8_NAME	"hasher8"
#define PROC8_INPUT_MAX	4096
#define PROC8_HEX_SIZE	(SHA512_DIGEST_SIZE * 2)

struct proc8_ctx {
	struct mutex mut;
	char hex_digest[PROC8_HEX_SIZE + 1];
};

int	proc8_open(struct inode *inode, struct file *fptr) {
	struct proc8_ctx *ctx = kzalloc(sizeof(struct proc8_ctx), GFP_KERNEL);
	if (ctx == NULL)
		return -ENOMEM;

	mutex_init(&ctx->mut);
	fptr->private_data = ctx;
	return 0;
}

ssize_t	proc8_read(struct file *fptr, char __user *buffer,
					size_t buffer_size, loff_t *offset) {
	
}

ssize_t	proc8_write(struct file *fptr, char __user *buffer,
					size_t buffer_size, loff_t *offset) {
	
}

int	proc8_release(struct inode *inode, struct file *fptr) {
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
	proc8_entry = proc_create(PROC_NAME, S_IRUGO|S_IWUSR, NULL, &fops);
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

MODULE_LICENSE("GPL");
