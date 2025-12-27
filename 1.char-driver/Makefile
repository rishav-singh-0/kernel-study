DRIVER_NAME:=char-driver
obj-m += $(DRIVER_NAME).o

BUILDROOT_SRC_DIR=~/project/Platform/buildroot
KDIR := $(BUILDROOT_SRC_DIR)/output/build/linux-6.12.27
CROSS_COMPILE := $(BUILDROOT_SRC_DIR)/output/host/bin/aarch64-linux-

TEST_APPLICATION:=$(DRIVER_NAME)-app

all:
	$(MAKE) ARCH=arm64 CROSS_COMPILE=$(CROSS_COMPILE) -C $(KDIR) M=$(PWD) modules

app:
	$(CROSS_COMPILE)gcc -Wall -Wextra -o $(TEST_APPLICATION) $(TEST_APPLICATION).c

copy-to-target:
	scp -P 2222 $(TEST_APPLICATION) $(DRIVER_NAME).ko root@localhost:/root/

clean:
	$(MAKE) ARCH=arm64 CROSS_COMPILE=$(CROSS_COMPILE) -C $(KDIR) M=$(PWD) clean
	rm -f $(TEST_APPLICATION)
