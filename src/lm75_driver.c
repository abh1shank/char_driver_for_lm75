#include<linux/module.h>
#include<linux/kernel.h>
#include<linux/fs.h>
#include<linux/cdev.h>
#include<linux/uaccess.h>
#include<linux/string.h>
#include<linux/mutex.h>


#define DEVICE_NAME "CHAR_DEV"
#define CLASS_NAME "CHAR_CLASS"

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Abhishank Saran");
MODULE_DESCRIPTION("VIRTUAL SENSOR CHARACTER DEVICE DRIVER WITH CONCURRENCY CONTRIL");

dev_t dev_num;
struct class *char_class;
struct MY_DEVICE {
    struct cdev cdev;
    char buffer[256];
    struct mutex lock; // mutex for concurrency control
};

struct MY_DEVICE my_device;

static int char_open(struct inode *inode, struct file *file) {
    printk(KERN_INFO "Device opened\n");
    return 0;
}
static int char_release(struct inode *inode, struct file *file) {
    printk(KERN_INFO "Device closed\n");
    return 0;
}
static ssize_t char_read(struct file *file, char __user *buf, size_t count, loff_t *offset) {
    size_t dataLen;
    int byte_read=0;

    //lock the device before operating to it
    mutex_lock(&my_device.lock);
    dataLen=strlen(my_device.buffer);

    if(*offset>=dataLen){
        mutex_unlock(&my_device.lock);
        return 0;
    }

    // here the count argument is the number of bytes the user wants to read, we need to make sure that we don't read more than the available data in the buffer
    //count is populated by the user space program which is trying to read from the device, it can be any number but we need to make sure that we don't read more than the available data in the buffer
    if(*offset+count>dataLen){
        count=dataLen-*offset;
    }
    //buf is the user space buffer where we want to copy the data from the kernel space buffer,
    //my_device.buffer is the kernel space buffer where we have stored the data, offset is the current position in the buffer from where we want to start reading, count is the number of bytes we want to read
    //user space and kernel space are different memory spaces, we cannot directly access the kernel space buffer from the user space, we need to use copy_to_user function to copy the data from the kernel space buffer to the user space buffer
    if(copy_to_user(buf,my_device.buffer+*offset,count)){
        mutex_unlock(&my_device.lock);
        return -EFAULT;
    }
    mutex_unlock(&my_device.lock);
    return 0;
}

static ssize_t char_write(struct file *file, const char __user *buf, size_t count, loff_t *offset) {
    printk(KERN_INFO "Write to device\n");
    //lock the device before operating to it
    mutex_lock(&my_device.lock);    
    //buf is the user space buffer where we want to copy the data from the kernel space buffer,
    //my_device.buffer is the kernel space buffer where we have stored the data, offset is
    //the current position in the buffer from where we want to start writing, count is the number of bytes we want to write
    //user space and kernel space are different memory spaces, we cannot directly access the kernel space

    if (count > sizeof(my_device.buffer) - 1) {
        count = sizeof(my_device.buffer) - 1;
    }

    if (copy_from_user(my_device.buffer, buf, count) != 0) {
        printk(KERN_ALERT "Virtual Sensor: Failed to receive data\n");
        mutex_unlock(&my_device.lock);
        return -EFAULT;
    }
    my_device.buffer[count] = '\0'; // Null-terminate the buffer
    printk(KERN_INFO "Virtual Sensor: Received data: %s\n", my_device.buffer);
    mutex_unlock(&my_device.lock);

    
    return count;
}

struct file_operations fops = {
    .owner = THIS_MODULE,
    .read = char_read,
    .write = char_write,
    .open = char_open,
    .release = char_release,
};


static int __init char_init(void) {
    printk(KERN_INFO "LM75 Driver Initialized\n");
    int ret;

    // FIX 2: Initialize the mutex BEFORE doing anything else
    mutex_init(&my_device.lock);

    // FIX 4: Initialize the buffer so strlen doesn't read garbage memory
    strcpy(my_device.buffer, "INIT: No data written yet.\n");

    //first function to remember is alloc_chrdev_region which allocates a major number for the device
    //is allocated, we do this dynamic allocation because we don't want to hardcode a major number which might conflict with other devices
    ret = alloc_chrdev_region(&dev_num,0 ,1, "lm75_char");
    if (ret < 0) {
        printk(KERN_ALERT "Failed to allocate major number\n");
        return ret;
    }
    //cdev init is used to initialze the charactar device struct which is used to represent device in the kernel
    //it takes two arguments, the first is a pointer to the cdev struct and the second is a pointer to the file operations struct which defines the operations that can be performed on the device
    cdev_init(&my_device.cdev, &fops);
    my_device.cdev.owner = THIS_MODULE;

    //now cdev add is used to add the character device to the system, it takes three arguments, the first is a pointer to the cdev struct,
    // the second is the major number and the third is the number of devices we want to create
    ret = cdev_add(&my_device.cdev, dev_num, 1);
    if (ret < 0) {
        printk(KERN_ALERT "Failed to add cdev\n");
        unregister_chrdev_region(dev_num, 1);
        return ret;
    } 
    
    //now we will create a device class which will show up in /dev/class, done using class_create function
    char_class = class_create(CLASS_NAME);
    if (IS_ERR(char_class)) {
        printk(KERN_ALERT "Failed to create class\n");
        cdev_del(&my_device.cdev);
        unregister_chrdev_region(dev_num, 1);
        return PTR_ERR(char_class);
    }
    //now we will create a device which will show up in /dev, done using device_create function
    struct device *char_device = device_create(char_class, NULL, dev_num, NULL,
                                                  DEVICE_NAME); 
    if (IS_ERR(char_device)) {
        printk(KERN_ALERT "Failed to create device\n");
        class_destroy(char_class);      
        cdev_del(&my_device.cdev);
        unregister_chrdev_region(dev_num, 1);
        return PTR_ERR(char_device);
    }
    return 0;
}

static void __exit char_exit(void) {
    //cleanup code to remove the device and class and unregister the major number
    //going in reverse order of initialization 
    device_destroy(char_class, dev_num);
    class_destroy(char_class);
    cdev_del(&my_device.cdev);
    unregister_chrdev_region(dev_num, 1);
    mutex_destroy(&my_device.lock);
    printk(KERN_INFO "LM75 Driver Exited\n");

}

module_init(char_init);
module_exit(char_exit);