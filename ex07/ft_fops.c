#include <linux/mod_lineinfo.h>
#include <linux/mutex.h>
#include "ft_fops.h"
#include <linux/string.h>

DEFINE_MUTEX(kbufsz_lock);
DEFINE_MUTEX(kbuf_lock);

static size_t kbufsz;
static char kbuf[PAGE_SIZE];

ssize_t id_read(struct file *filp, char __user *buf, size_t len, loff_t *off)
{
	static const char kbuf[] = "cdomet-d\n";
	return simple_read_from_buffer(buf, LOGIN_LEN, off, kbuf, LOGIN_LEN + 1);
}

ssize_t id_write(struct file *file, const char __user *buf, size_t size, loff_t *offset)
{
	char kbuf[LOGIN_LEN + 1];
	size_t len;

	if (size == LOGIN_LEN)
		len = LOGIN_LEN;
	else if (size == LOGIN_LEN + 1)
		len = LOGIN_LEN + 1;
	else
		return INVALID;

	if (copy_from_user(kbuf, buf, len) != 0)
		return INVALID;
	if (strncmp(kbuf, "cdomet-d\n", len) == 0 || strncmp(kbuf, "cdomet-d", len) == 0)
		return len;
	return INVALID;
}

ssize_t foo_read(struct file *filp, char __user *buf, size_t len, loff_t *off)
{
	mutex_lock(&kbuf_lock);
	mutex_lock(&kbufsz_lock);
	int read_ret = simple_read_from_buffer(buf, len, off, kbuf, kbufsz);
	mutex_unlock(&kbuf_lock);
	mutex_unlock(&kbufsz_lock);
	return read_ret;
}

ssize_t foo_write(struct file *file, const char __user *buf, size_t size, loff_t *offset)
{
	if (size > PAGE_SIZE)
		return -ENOSPC;

	mutex_lock(&kbuf_lock);
	mutex_lock(&kbufsz_lock);
	memset(kbuf, 0, kbufsz);
	if (copy_from_user(kbuf, buf, size) != 0)
	{
		pr_info("Copy from user failed\n");
		mutex_unlock(&kbuf_lock);
		mutex_unlock(&kbufsz_lock);
		return INVALID;
	}
	kbufsz = size;
	mutex_unlock(&kbuf_lock);
	mutex_unlock(&kbufsz_lock);
	return size;
}
