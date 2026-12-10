NAME:= debugfs
obj-m += debugfs.o
debugfs-objs:= main.o ft_fops.o
PATHTO:=/sys/kernel/debug/fortytwo

PWD := $(CURDIR)

RED    := \033[1;31m
GREEN  := \033[1;32m
CYAN   := \033[1;36m
YELLOW := \033[1;33m
RESET  := \033[0m
LOG    := proof.log

define section
	@printf '$(CYAN)━━ %s ━━$(RESET)\n' '$(1)'
endef

create: all cp

clear: unload clean

all: 
	$(MAKE) -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules

clean:
	$(MAKE) -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
	
re: clear create

cp:
	cp $(NAME).ko /lib/modules/$(shell uname -r)/
	depmod

unload:
	$(call section,unload)
	rmmod $(NAME)
	dmesg -T | tail -1

load:
	$(call section,load)
	insmod $(NAME).ko
	dmesg -T | tail -1

log: 
	dmesg -T | tail -5

ls:
	ls -la $(PATHTO)

mount:
	mount -t debugfs none /sys/kernel/debug