#include <linux/spinlock.h>
#include <linux/dcache.h>
#include <linux/fs_struct.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/slab.h>

static ssize_t list_mounts(struct file *fp, char __user *user, size_t size, loff_t *offs);

static struct proc_dir_entry *mymounts;
static struct path proc_root;

// static struct node
// {
// 	struct dentry *dentry;
// 	struct list_head ptrs;
// };

static struct proc_ops mount_ops = {
	.proc_read = &list_mounts};

static void walk_dentries(struct dentry *parent_directory)
{
	LIST_HEAD(todo);
	// struct node *n, *tmp;
	struct dentry *child;

	spin_lock(&parent_directory->d_lock);
	hlist_for_each_entry(child, &parent_directory->d_children, d_sib)
	{
		pr_info("dentry: %s\n", child->dentry);
		// if (d_really_is_negative(child) || !d_is_dir(child))
		// 	continue;
		// n = kmalloc(sizeof(*n), GFP_ATOMIC);
		// if (!n)
		// 	break;
		// n->dentry = dget(child);
		// hlist_add_tail(&n->ptrs, &todo);
	}
	spin_unlock(&parent_directory->d_lock);

	// list_for_each_entry_safe(n, tmp, &todo, ptrs)
	// {
	// 	pr_info("dir: %s%s\n", n->dentry->d_name.name,
	// 			d_mountpoint(n->dentry) ? " [mountpoint]" : "");
	// 	walk_dentries(n->dentry);
	// 	dput(n->dentry);
	// 	list_del(&n->ptrs);
	// 	kfree(n);
	// }
}

static ssize_t list_mounts(struct file *fp, char __user *user, size_t size, loff_t *offs)
{
	get_fs_root(current->fs, &proc_root);
	walk_dentries(proc_root.dentry);
	return simple_read_from_buffer(user, size, offs, "Hello Fucking World\n", 21);
}

static int __init ls_mount_init(void)
{
	mymounts = proc_create("mymounts", 0, NULL, &mount_ops);
	if (!mymounts)
		return -ENOMEM;
	pr_info("lsmount module added");
	return 0;
}

static void __exit ls_mount_exit(void)
{
	proc_remove(mymounts);
	pr_info("lsmount module removed");
}

module_init(ls_mount_init);
module_exit(ls_mount_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("cdomet-d");
MODULE_DESCRIPTION("Lists the system's mountpoints");