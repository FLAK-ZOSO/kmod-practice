#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/proc_fs.h>
#include <crypto/sha2.h>

#define PROC8_NAME	"hasher8"
#define PROC8_INPUT_MAX	4096
#define PROC8_HEX_SIZE	(SHA512_DIGEST_SIZE * 2)

struct proc8_ctx {
	struct mutex mut;
	char hex_digest[PROC8_HEX_SIZE + 1];
};

int	proc8_open(struct inode *inode, struct file *fptr) {

}

ssize_t	proc8_read(struct file *fptr, char __user *buffer,
					size_t buffer_size, loff_t *offset) {
	
}

ssize_t	proc8_write(struct file *fptr, char __user *buffer,
					size_t buffer_size, loff_t *offset) {
	
}

int	proc8_release(struct inode *inode, struct file *fptr) {

}

struct proc_ops fops = {
	.proc_open = proc8_open,
	.proc_write = proc8_write,
	.proc_read = proc8_read,
	.proc_lseek = default_llseek,
	.proc_release = proc8_release,
};
struct proc_dir_entry *proc8_entry;

static int __init proc8_init(void) {
	/// \todo
}

static void __exit proc8_exit(void) {
	/// \todo
}

module_init(proc8_init);
module_exit(proc8_exit);

MODULE_LICENSE("GPL");
