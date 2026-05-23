#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>

static int major;

static ssize_t hammer_write(struct file *f, const char __user *buf, size_t count, loff_t *offset) {
    unsigned void** kbuf;
    copy_from_user(kbuf, (void*)buf, 8);
    return 0;
}

static struct file_operations fops = {
    .write = hammer_write,
};

static int __init entrance(void) {
    major = register_chrdev(0, "hammer", &fops);
    if (major < 0) {
        printk("Failed to register character device\n");
        return major;
    }
    printk("Hello Entrance %d\n", major);
    return 0;
}

static void __exit my_exit(void) {
    unregister_chrdev(major, "hammer");
    printk("Goodbye Exit\n");
}

module_init(entrance);
module_exit(my_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Eyal Cohen");
MODULE_DESCRIPTION("Hammer Simulator");