#include <linux/device.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/ioctl.h>
#include <linux/kobject.h>
#include <linux/sysfs.h>
#include <linux/types.h>

#define DEVICE_NAME "gpio_led"
#define CLASS_NAME "gpio"

#define LED_ON  _IOW('a','a',int32_t*)
#define LED_OFF _IOW('a','b',int32_t*)

static int major;
static struct class *gpioClass = NULL;
static struct device *gpioDevice = NULL;

static int led_value = 0;

/* ---------------- SYSFS ---------------- */

static ssize_t led_show(struct kobject *kobj,
                        struct kobj_attribute *attr,
                        char *buf)
{
    return sprintf(buf, "%d\n", led_value);
}

static ssize_t led_store(struct kobject *kobj,
                         struct kobj_attribute *attr,
                         const char *buf,
                         size_t count)
{
    int val;

    if(kstrtoint(buf,10,&val) == 0)
    {
        led_value = val ? 1 : 0;
        pr_info("GPIO LED set to %d via sysfs\n", led_value);
    }

    return count;
}

static struct kobj_attribute led_attribute =
        __ATTR(led,0664,led_show,led_store);

/* ---------------- FILE OPERATIONS ---------------- */

static int dev_open(struct inode *inodep, struct file *filep)
{
    pr_info("GPIO device opened\n");
    return 0;
}

static int dev_release(struct inode *inodep, struct file *filep)
{
    pr_info("GPIO device closed\n");
    return 0;
}

static ssize_t dev_read(struct file *filep,
                        char __user *buffer,
                        size_t len,
                        loff_t *offset)
{
    char msg[2];

    if(*offset > 0)
        return 0;

    msg[0] = led_value + '0';
    msg[1] = '\n';

    if(copy_to_user(buffer,msg,2))
        return -EFAULT;

    *offset = 2;

    return 2;
}

static ssize_t dev_write(struct file *filep,
                         const char __user *buffer,
                         size_t len,
                         loff_t *offset)
{
    char buf[2] = {0};

    if(copy_from_user(buf,buffer,1))
        return -EFAULT;

    led_value = (buf[0] == '1') ? 1 : 0;

    pr_info("GPIO LED set to %d via write\n", led_value);

    return len;
}

static long dev_ioctl(struct file *filep,
                      unsigned int cmd,
                      unsigned long arg)
{
    switch(cmd)
    {
        case LED_ON:
            led_value = 1;
            break;

        case LED_OFF:
            led_value = 0;
            break;

        default:
            return -EINVAL;
    }

    pr_info("GPIO LED set to %d via ioctl\n", led_value);

    return 0;
}

static struct file_operations fops =
{
    .owner = THIS_MODULE,
    .open = dev_open,
    .release = dev_release,
    .read = dev_read,
    .write = dev_write,
    .unlocked_ioctl = dev_ioctl,
};

/* ---------------- DRIVER INIT ---------------- */

static int __init gpio_init(void)
{
    pr_info("GPIO Driver Init\n");

    major = register_chrdev(0, DEVICE_NAME, &fops);

    if(major < 0)
    {
        pr_err("Failed to register major number\n");
        return major;
    }

    gpioClass = class_create(CLASS_NAME);

    if(IS_ERR(gpioClass))
    {
        unregister_chrdev(major, DEVICE_NAME);
        return PTR_ERR(gpioClass);
    }

    gpioDevice = device_create(gpioClass,
                               NULL,
                               MKDEV(major,0),
                               NULL,
                               DEVICE_NAME);

    if(IS_ERR(gpioDevice))
    {
        class_destroy(gpioClass);
        unregister_chrdev(major, DEVICE_NAME);
        return PTR_ERR(gpioDevice);
    }

    if(sysfs_create_file(kernel_kobj,&led_attribute.attr))
        pr_err("Failed to create sysfs file\n");

    pr_info("Driver created: /dev/%s\n", DEVICE_NAME);

    return 0;
}

/* ---------------- DRIVER EXIT ---------------- */

static void __exit gpio_exit(void)
{
    sysfs_remove_file(kernel_kobj,&led_attribute.attr);

    device_destroy(gpioClass,MKDEV(major,0));
    class_destroy(gpioClass);

    unregister_chrdev(major, DEVICE_NAME);

    pr_info("GPIO Driver Exit\n");
}

module_init(gpio_init);
module_exit(gpio_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rahul Verma");
MODULE_DESCRIPTION("GPIO LED Character Driver with IOCTL and SYSFS");
MODULE_VERSION("1.0");