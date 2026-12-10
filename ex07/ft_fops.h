#include <linux/module.h>
#include <linux/debugfs.h>
#include <linux/printk.h>

#define INVALID -1
#define LOGIN_LEN 8

ssize_t id_read(struct file *filp, char __user *buf, size_t len, loff_t *off);
ssize_t id_write(struct file *file, const char __user *buf, size_t size, loff_t *offset);
ssize_t foo_read(struct file *filp, char __user *buf, size_t len, loff_t *off);
ssize_t foo_write(struct file *file, const char __user *buf, size_t size, loff_t *offset);