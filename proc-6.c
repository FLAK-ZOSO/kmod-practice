#include "proc-6.h"


static struct proc_ops proc_file_fops = {
    .read = procfile_read,
    .write = procfile_write,
};

static struct proc_dir_entry *our_proc_file;
static char digest[64];

ssize_t procfile_read(struct file *file_pointer, char __user *buffer,
                        size_t buffer_length, loff_t *offset)
{

}

ssize_t procfile_write(struct file *file_pointer, const char __user *buffer,
                        size_t buffer_length, loff_t *offset)
{

}

static __init int proc6_init(void)
{

}

static __exit void proc6_exit(void)
{

}

module_init(proc6_init);
module_exit(proc6_exit);

MODULE_LICENSE("GPL");
