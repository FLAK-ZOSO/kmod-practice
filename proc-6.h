#pragma once

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/proc_fs.h>

ssize_t procfile_read(struct file *file_pointer, char __user *buffer,
                        size_t buffer_length, loff_t *offset);

ssize_t procfile_write(struct file *file_pointer, const char __user *buffer,
                        size_t buffer_length, loff_t *offset);
