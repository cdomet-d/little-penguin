#include <linux/mutex.h>
#include "ft_fops.h"
#include <linux/string.h>

DEFINE_MUTEX(rw_lock);

static size_t kbufsz = 0;
static char foo_kbuf[PAGE_SIZE];

ssize_t id_read(struct file *filp, char __user *buf, size_t len, loff_t *off)
{
	static const char id_kbuf[] = "cdomet-d\n";

	return simple_read_from_buffer(buf, LOGIN_LEN + 1, off, id_kbuf, LOGIN_LEN + 1);
}

ssize_t id_write(struct file *file, const char __user *buf, size_t size, loff_t *offset)
{
	char id_kbuf[LOGIN_LEN + 1];

	size_t len;

	if (size == LOGIN_LEN)
		len = LOGIN_LEN;
	else if (size == LOGIN_LEN + 1)
		len = LOGIN_LEN + 1;
	else
		return INVALID;

	if (copy_from_user(id_kbuf, buf, len) != 0)
		return INVALID;
	if (strncmp(id_kbuf, "cdomet-d\n", len) == 0 || strncmp(id_kbuf, "cdomet-d", len) == 0)
		return len;
	return INVALID;
}

ssize_t foo_read(struct file *filp, char __user *buf, size_t len, loff_t *off)
{
	ssize_t ret;

	mutex_lock(&rw_lock);
	ret = simple_read_from_buffer(buf, len, off, foo_kbuf, kbufsz);
	mutex_unlock(&rw_lock);
	return ret;
}

ssize_t foo_write(struct file *file, const char __user *buf, size_t size, loff_t *offset)
{
	if (size > PAGE_SIZE)
		return -EFBIG;

	mutex_lock(&rw_lock);
	memset(foo_kbuf, 0, kbufsz);
	if (copy_from_user(foo_kbuf, buf, size) != 0)
	{
		pr_info("Copy from user failed\n");
		mutex_unlock(&rw_lock);
		return INVALID;
	}
	kbufsz = size;
	mutex_unlock(&rw_lock);
	return size;
}