#include <linux/fs.h>

int	proc8_open(struct inode *inode, struct file *fptr);
int	proc8_release(struct inode *inode, struct file *fptr);

ssize_t	proc8_read(struct file *fptr, char __user *buffer,
					size_t buffer_size, loff_t *offset);

ssize_t	proc8_write(struct file *fptr, const char __user *buffer,
					size_t buffer_size, loff_t *offset);
