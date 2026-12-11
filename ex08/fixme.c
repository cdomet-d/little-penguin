#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <linux/slab.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Louis Solofrizzo <louis@ne02ptzero.me>");
MODULE_DESCRIPTION("Useless module");

static ssize_t myfd_read(struct file *fp, char __user *user, size_t size, loff_t *offs);
static ssize_t myfd_write(struct file *fp, const char __user *user, size_t size, loff_t *offs);

static struct file_operations myfd_fops = {
	.owner = THIS_MODULE,
	.read = &myfd_read,
	.write = &myfd_write};

static struct miscdevice myfd_device = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "reverse",
	.fops = &myfd_fops};

static char kstr[PAGE_SIZE] = {0};
static char *allocated_buffer = NULL;

static int __init myfd_init(void)
{
	int retval;
	retval = misc_register(&myfd_device);
	return retval;
}

static void __exit myfd_cleanup(void) {}

static ssize_t myfd_read(struct file *fp, char __user *user, size_t size, loff_t *offs)
{
	size_t t;
	size_t i;

	allocated_buffer = kzalloc(sizeof(char) * (PAGE_SIZE * 2), GFP_KERNEL);
	for (t = strlen(kstr) - 1, i = 0; t >= 0; t--, i++)
		allocated_buffer[i] = kstr[t];
	allocated_buffer[i] = 0x0;
	return simple_read_from_buffer(user, size, offs, allocated_buffer, i);
}
static ssize_t myfd_write(struct file *fp, const char __user *user, size_t size, loff_t *offs)
{
	ssize_t res;
	res = 0;
	res = simple_write_to_buffer(kstr, size, offs, user, size) + 1;
	kstr[size + 1] = 0x0;
	return res;
}
module_init(myfd_init);
module_exit(myfd_cleanup);