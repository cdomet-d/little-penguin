#include <linux/spinlock.h>
#include <linux/dcache.h>
#include <linux/fs_struct.h>
#include <linux/list.h>
#include <linux/module.h>
#include <linux/proc_fs.h>
#include <linux/slab.h>
#include <linux/namei.h>
#include <linux/mount.h>

static ssize_t list_mounts(struct file *fp, char __user *user, size_t size, loff_t *offs);

static struct proc_dir_entry *mymounts;
static struct path proc_root;

struct node
{
	struct vfsmount *mnt;
	struct dentry *dentry;
	struct list_head ptrs;
};

static const struct proc_ops mount_ops = {
	.proc_read = &list_mounts};

static void clear_list(struct path *path, struct node *mnt_cpy)
{
	path_put(path);
	dput(mnt_cpy->dentry);
	mntput(mnt_cpy->mnt);
	list_del(&mnt_cpy->ptrs);
	kfree(mnt_cpy);
	return;
}

static void walk_dentries(char *buf, struct vfsmount *mnt, struct dentry *parent_directory,
						  ssize_t depth)
{
	LIST_HEAD(to_treat);
	struct node *mnt_cpy, *tmp;
	struct dentry *child;
	struct path path;
	char *printable_path;

	if (depth >= 32)
		return;

	spin_lock(&parent_directory->d_lock);
	hlist_for_each_entry(child, &parent_directory->d_children, d_sib)
	{
		if (d_really_is_negative(child) || !(d_is_dir(child) || d_mountpoint(child)))
			continue;

		mnt_cpy = kmalloc(sizeof(*mnt_cpy), GFP_ATOMIC);
		if (!mnt_cpy)
			break;
		mnt_cpy->mnt = mntget(mnt);
		mnt_cpy->dentry = dget(child);

		list_add_tail(&(mnt_cpy->ptrs), &to_treat);
	}
	spin_unlock(&parent_directory->d_lock);

	list_for_each_entry_safe(mnt_cpy, tmp, &to_treat, ptrs)
	{
		path.mnt = mnt_cpy->mnt;
		path.dentry = mnt_cpy->dentry;
		path_get(&path);
		follow_down(&path, 0);
		if (d_mountpoint(mnt_cpy->dentry))
		{
			printable_path = d_path(&path, buf, PATH_MAX);
			if (!IS_ERR(printable_path))
				pr_info("IS MOUNTPOINT %pd	%s\n", mnt_cpy->dentry, printable_path);
		}
		walk_dentries(buf, mnt_cpy->mnt, mnt_cpy->dentry, depth + 1);
		clear_list(&path, mnt_cpy);
	}
}

static ssize_t list_mounts(struct file *fp, char __user *user, size_t size, loff_t *offs)
{
	ssize_t depth;
	char *path_buf;

	depth = 0;
	path_buf = kmalloc(PATH_MAX, GFP_KERNEL);
	if (!path_buf)
		return -ENOMEM;
	get_fs_root(current->fs, &proc_root);
	walk_dentries(path_buf, proc_root.mnt, proc_root.dentry, depth);
	path_put(&proc_root);
	kfree(path_buf);
	pr_info("========\n");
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