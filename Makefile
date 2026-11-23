obj-m += hello-1.o

KDIR := /lib/modules/$(shell uname -r)/build  
PWD := $(CURDIR)

all:
	$(MAKE) -C $(KDIR) M=$(PWD) modules

%.s: %.c
	$(MAKE) -C $(KDIR) M=$(PWD) KCFLAGS="-fverbose-asm -g" V=1 $*.s

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) clean



