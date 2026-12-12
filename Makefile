obj-m += hello-1.o
obj-m += hello-3.o
obj-m += hello-5.o
obj-m += startstop.o
startstop-objs := start.o stop.o
obj-m += chardev.o
obj-m += proc-6.o
obj-m += proc-7.o
obj-m += proc-8.o

KDIR := /lib/modules/$(shell uname -r)/build  
PWD := $(CURDIR)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

%.s: %.c
	$(MAKE) -C $(KDIR) M=$(PWD) KCFLAGS="-fverbose-asm -g" V=1 $*.s

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean

.PHONY: all clean
