#include <linux/module.h>
#include <linux/init.h>

static int __init my_init(void){
    pr_info("Init Called\n");
    return 0;
}

static void __exit my_cleanup(void){
    pr_info("Bye! Exit Called\n");
}

module_init(my_init);
module_exit(my_cleanup);
MODULE_LICENSE("GPL");
