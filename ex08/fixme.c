#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <linux/slab.h>
#include <linux/mutex.h>

static DEFINE_MUTEX(kstr_lock);

static ssize_t myfd_read(struct file *fp, char __user *user, size_t size, loff_t *offs);
static ssize_t myfd_write(struct file *fp, const char __user *user, size_t size, loff_t *offs);

static struct file_operations myfd_fops = {
	.owner = THIS_MODULE,
	.read = &myfd_read,
	.write = &myfd_write
};

static struct miscdevice myfd_device = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "reverse",
	.fops = &myfd_fops
};

static char kstr[PAGE_SIZE] = {0};

static int __init myfd_init(void)
{
	int retval;
	retval = misc_register(&myfd_device);
	return retval;
}

static void __exit myfd_cleanup(void) 
{
	misc_deregister(&myfd_device);
}

static ssize_t myfd_read(struct file *fp, char __user *user, size_t size, loff_t *offs)
{
	ssize_t t;
	ssize_t i;
	ssize_t read_ret;
	char *allocated_buffer;

	mutex_lock(&kstr_lock);
	allocated_buffer = kzalloc(sizeof(char) * PAGE_SIZE, GFP_KERNEL);
	if (!allocated_buffer)
	{
		mutex_unlock(&kstr_lock);
		return -ENOMEM;
	}
	for (t = strlen(kstr) - 1, i = 0; t >= 0; t--, i++)
		allocated_buffer[i] = kstr[t];
	allocated_buffer[i] = '\n';
	read_ret = simple_read_from_buffer(user, size, offs, allocated_buffer, i + 1);
	kfree(allocated_buffer);
	mutex_unlock(&kstr_lock);
	return read_ret;
}

static ssize_t myfd_write(struct file *fp, const char __user *user, size_t size, loff_t *offs)
{
	ssize_t res;
	mutex_lock(&kstr_lock);
	res = simple_write_to_buffer(kstr, sizeof(kstr) - 1, offs, user, size);
	if (res > 0) 
	{
		kstr[*offs] = '\0';
		if (kstr[*offs - 1] == '\n')
			kstr[*offs - 1] = '\0';
	} 
	else if (res == 0 && size > 0)
		res = -ENOSPC;
	mutex_unlock(&kstr_lock);
	return res;
}

module_init(myfd_init);
module_exit(myfd_cleanup);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Louis Solofrizzo <louis@ne02ptzero.me>");
MODULE_DESCRIPTION("Reverse read");