#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>

static int hello_init(void);
static void hello_exit(void);


static int hello_init(void)
{
    pr_info("Hello World from Buildroot module!\n");
    return 0;
}

static void hello_exit(void)
{
    pr_info("Goodbye from Buildroot module!\n");
}

module_init(hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rishav");
MODULE_DESCRIPTION("Simple Hello World Module");

