#include <linux/module.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/cdev.h>
#include <linux/fs.h>


static ssize_t my_read(struct file *file, char __user *buf, size_t length, loff_t *offset){
    char data[] = "Hello from Kernel!\n";
    ssize_t data_len = strlen(data);
    ssize_t to_read;

    if (*offset >= data_len) {
        return 0;
    }

    to_read = data_len - *offset;
    if (to_read > length) {
        to_read = length;
    }

    if (copy_to_user(buf, data + *offset, to_read)) {
        return -EFAULT;
    }

    *offset += to_read;
    return to_read;
}

static ssize_t my_write(struct file *file, const char __user *buf, size_t length, loff_t *offset){
    char data[128];
    size_t to_write;

    if (length < (sizeof(data) -1) ) {
        to_write = length;
    } else {
        to_write = sizeof(data) - 1;
    }

    if (copy_from_user(data, buf, to_write)){
        return -EFAULT;
    }
    data[to_write] = '\0';
    pr_info("Data from user: %s", data);
    return to_write;
}

static int my_open(struct inode *inode, struct file *file){
    pr_info("Device opened!\n");
    return 0;
}

static int my_close(struct inode *inode, struct file *file){
    pr_info("Device closed!\n");
    return 0;
}

static struct file_operations my_fops = {
    .owner = THIS_MODULE,
    .read = my_read,
    .write = my_write,
    .open = my_open,
    .release = my_close,
};

static struct cdev my_cdev;
static dev_t dev_num;

static int __init my_init(void){
    int ret = 0;

    ret = alloc_chrdev_region(&dev_num, 0, 1, "my_device");
    if(ret < 0){
        pr_err("Failed to allocate major number\n");
        return ret;
    }
    pr_info("Device registered with major %d, minor %d\n", MAJOR(dev_num), MINOR(dev_num));

    cdev_init(&my_cdev, &my_fops);
    my_cdev.owner = THIS_MODULE;
    ret = cdev_add(&my_cdev, dev_num, 1);
    if (ret < 0){
        pr_err("Failed to add character device\n");
        unregister_chrdev_region(dev_num, 1);
        return ret;
    }
    return ret;
}

static void __exit my_cleanup(void){
    cdev_del(&my_cdev);
    unregister_chrdev_region(dev_num, 1);
    pr_info("Bye! Exit Called\n");
}

module_init(my_init);
module_exit(my_cleanup);
MODULE_LICENSE("GPL");
