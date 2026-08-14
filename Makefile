obj-$(CONFIG_FB_RDC) += rdcfb.o
obj-m += rdcfb.o
rdcfb-y := CInt10.o rdcfbdev.o Dsp/DspIoctl.o Dsp/DspCtrl.o Dsp/DspCmd.o MM/memory.o
all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules
install:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules_install
clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
