#include <linux/module.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/cdev.h>
#include <linux/fs.h>


static ssize_t my_read(struct file *file, char __user *buf, size_t length, loff_t *offset){
    char data[] = "Hello from Kernel!\n";
    if (copy_to_user(buf, data + *offset, length)){
        return -EFAULT;
    }
    *offset = length;
    return length;
}

static ssize_t my_write(struct file *file, const char __user *buf, size_t length, loff_t *offset){
    char data[128];
    if (copy_from_user(data, buf, length)){
        return -EFAULT;
    }
    data[length] = '\0';
    pr_info("Data from user: %s", data);
    return length;
}

static int my_open(struct inode *inode, struct file *file){
    pr_info("Device opened!");
    return 0;
}

static int my_close(struct inode *inode, struct file *file){
    pr_info("Device closed!");
    return 0;
}

static struct file_operations my_fops = {
    .owner = THIS_MODULE,
    .read = my_read,
    .write = my_write,
    .open = my_open,
    .release = my_close,
};

static int __init my_init(void){
    int ret = 0;
    dev_t dev_num;
    struct cdev my_cdev;

    ret = alloc_chrdev_region(&dev_num, 0, 1, "my_device");
    if(ret < 0){
        pr_err("Failed to allocate major number");
        return ret;
    }
    pr_info("Device registered with major %d, minor %d\n", MAJOR(dev_num), MINOR(dev_num));

    cdev_init(&my_cdev, &my_fops);
    my_cdev.owner = THIS_MODULE;
    ret = cdev_add(&my_cdev, dev_num, 1);
    if (ret < 0){
        pr_err("Failed to add character device");
        unregister_chrdev_region(dev_num, 1);
        return ret;
    }
    return ret;
}

static void __exit my_cleanup(void){
    pr_info("Bye! Exit Called\n");
}

module_init(my_init);
module_exit(my_cleanup);
MODULE_LICENSE("GPL");
