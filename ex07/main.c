#include "ft_fops.h"

static struct dentry *ft_dir;

const struct file_operations id_fops = {
	.owner = THIS_MODULE,
	.read = id_read,
	.write = id_write,
};

const struct file_operations foo_fops = {
	.owner = THIS_MODULE,
	.read = foo_read,
	.write = foo_write,
};


static __init int hello(void)
{
	pr_info("Creating /sys/kernel/debug/fortytwo\n");

	ft_dir = debugfs_create_dir("fortytwo", NULL);
	if (IS_ERR(ft_dir))
		pr_info("Failed to create /sys/kernel/debug/fortytwo\n");
	struct dentry *ft_id = debugfs_create_file("id", 0666, ft_dir, NULL, &id_fops);
	if (IS_ERR(ft_id))
		pr_info("Failed to create /sys/kernel/debug/fortytwo/id\n");
	struct dentry *ft_foo = debugfs_create_file("foo", 0644, ft_dir, NULL, &foo_fops);
	if (IS_ERR(ft_foo))
		pr_info("Failed to create /sys/kernel/debug/fortytwo/foo\n");
	debugfs_create_u64("jiffies", 0444, ft_dir, &jiffies_64);

	return 0;
}

static __exit void goodbye(void)
{
	debugfs_remove_recursive(ft_dir);
	pr_info("Cleaning up module.\n");
}

module_init(hello);
module_exit(goodbye);

MODULE_DESCRIPTION("Hello World Module");
MODULE_AUTHOR("cdomet-d");
MODULE_LICENSE("GPL");
