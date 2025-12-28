// These are the necessary header files for a Linux kernel module.
#include <linux/module.h> // Core header for loading LKMs into the kernel
#include <linux/init.h>   // For __init and __exit macros
#include <linux/kernel.h> // For printk() and other kernel functions
#include <linux/cdev.h>   // For character device functions
#include <linux/fs.h>     // For file operations structure

// Global variables for the character device
static struct cdev my_cdev; // cdev structure represents the character device
static dev_t dev_num;       // dev_t holds the major and minor number

// Function prototypes for the file operations
static ssize_t my_read(struct file *file, char __user *buf, size_t length, loff_t *offset);
static ssize_t my_write(struct file *file, const char __user *buf, size_t length, loff_t *offset);
static int my_open(struct inode *inode, struct file *file);
static int my_close(struct inode *inode, struct file *file);
static int __init my_init(void);
static void __exit my_cleanup(void);


static ssize_t my_read(struct file *file, char __user *buf, size_t length, loff_t *offset){
    char data[] = "Hello from Kernel!\n";
    ssize_t data_len = strlen(data);
    ssize_t to_read;

    // Check if we are at the end of the data
    if (*offset >= data_len) {
        return 0; // End of file
    }

    // Determine how much data to send back
    to_read = data_len - *offset;
    if (to_read > length) {
        to_read = length;
    }

    // Copy data from kernel space to user space.
    // copy_to_user returns 0 on success.
    if (copy_to_user(buf, data + *offset, to_read)) {
        return -EFAULT; // Return a "Bad address" error
    }

    // Move the offset for the next read
    *offset += to_read;
    return to_read; // Return the number of bytes read
}

static ssize_t my_write(struct file *file, const char __user *buf, size_t length, loff_t *offset){
    char data[128];
    size_t to_write;

    // Determine how much data to receive, with a buffer limit.
    if (length < (sizeof(data) -1) ) {
        to_write = length;
    } else {
        to_write = sizeof(data) - 1;
    }

    // Copy data from user space to kernel space.
    // copy_from_user returns 0 on success.
    if (copy_from_user(data, buf, to_write)){
        return -EFAULT; // "Bad address" error
    }

    data[to_write] = '\0'; // Null-terminate the string
    pr_info("Data from user: %s\n", data); // Print the received data to the kernel log
    return to_write; // Return the number of bytes written
}

static int my_open(struct inode *inode, struct file *file){
    pr_info("Device opened!\n");
    return 0;
}

static int my_close(struct inode *inode, struct file *file){
    pr_info("Device closed!\n");
    return 0;
}

// This structure defines the file operations for our character device.
// We are mapping our functions to the standard file operations.
static struct file_operations my_fops = {
    .owner = THIS_MODULE,
    .read = my_read,
    .write = my_write,
    .open = my_open,
    .release = my_close,
};

static int __init my_init(void){
    int ret = 0;

    // Step 1: Allocate a major and minor number for our device.
    // 'dev_num' will hold the numbers. We request 1 minor number.
    // "my_device" is the name of the device.
    ret = alloc_chrdev_region(&dev_num, 0, 1, "my_device");
    if(ret < 0){
        pr_err("Failed to allocate major number\n");
        return ret;
    }
    pr_info("Device registered with major %d, minor %d\n", MAJOR(dev_num), MINOR(dev_num));

    // Step 2: Initialize the character device structure.
    cdev_init(&my_cdev, &my_fops);
    my_cdev.owner = THIS_MODULE;

    // Step 3: Add the character device to the system.
    // This makes the device "live".
    ret = cdev_add(&my_cdev, dev_num, 1);
    if (ret < 0){
        pr_err("Failed to add character device\n");
        // If cdev_add fails, we need to clean up the allocated region.
        unregister_chrdev_region(dev_num, 1);
        return ret;
    }
    return ret;
}

static void __exit my_cleanup(void){
    // Step 1: Remove the character device from the system.
    cdev_del(&my_cdev);
    // Step 2: Unregister the device numbers.
    unregister_chrdev_region(dev_num, 1);
    pr_info("Bye! Exit Called\n");
}

// These macros specify the initialization and cleanup functions.
module_init(my_init);
module_exit(my_cleanup);
MODULE_LICENSE("GPL");
