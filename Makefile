#
# Makefile for the RDC framebuffer driver (for Linux Kernel 2.6)
#

EXTRA_CFLAGS += -DRESOURCE_MANAGER -mhard-float

obj-$(CONFIG_FB_RDC)		  += rdcfb.o
obj-m += rdcfb.o


rdcfb-y	:= CInt10.o rdcfbdev.o Dsp/DspIoctl.o Dsp/DspCtrl.o Dsp/DspCmd.o MM/memory.o

all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules
 
clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
