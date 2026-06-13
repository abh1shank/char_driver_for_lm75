#include <linux/module.h>


MODULE_LICENSE("GPL");
MODULE_AUTHOR("Abhishank");
MODULE_DESCRIPTION("LM75 I2C Driver");

static int __init lm75_init(void)
{
    printk("lm75 driver init\n");
    return 0;
}
static void __exit lm75_exit(void)
{
    printk("lm75 driver exit\n");
}
module_init(lm75_init);
module_exit(lm75_exit);