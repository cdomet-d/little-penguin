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
LOG    := proof_unload.log

define run
	@printf '$(YELLOW)$$ %s$(RESET)\n' '$(1)'
	@$(1); rc=$$?; \
	if [ $$rc -eq 0 ]; then printf '$(GREEN)Exit status: %s\n\n$(RESET)' $$rc; \
	else printf '$(RED)Exit status: %s\n\n$(RESET)' $$rc; fi
endef

define section
	@printf '$(CYAN)━━ %s ━━$(RESET)\n\n' '$(1)'
endef

define subsection
	@printf '$(CYAN)%s$(RESET)\n' '$(1)'
endef

define behavior
	@printf 'Expected: %s\n' '$(1)'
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

proof:
	@$(MAKE) --no-print-directory _proof 2>&1 | tee $(LOG)

_proof:
	$(call section,Files Exist)
	$(call run,ls -la /sys/kernel/debug/fortytwo)

	$(call section,/sys/kernel/debug/fortytwo/id)
	$(call behavior, rw permissions for all users)
	$(call run,ls -la /sys/kernel/debug/fortytwo/id)

	$(call subsection,Read Operation)
	$(call behavior,return the student login.)
	$(call run,cat /sys/kernel/debug/fortytwo/id)
	
	$(call subsection,Write Operations)
	$(call behavior,compare the input data to your student login.)
	$(call behavior,if it matches - return a successful write response.)
	$(call behavior,else - return an "invalid value" error.)

	$(call run,echo cdomet-d > /sys/kernel/debug/fortytwo/id)
	$(call run,echo cdomet-di > /sys/kernel/debug/fortytwo/id)
	$(call run,echo > /sys/kernel/debug/fortytwo/id)

	$(call section,/sys/kernel/debug/fortytwo/jiffies)
	$(call behavior,r for all users)
	$(call run,ls -la /sys/kernel/debug/fortytwo/jiffies)

	$(call subsection,Read Operation)
	$(call behavior,should return the current value of the kernel jiffies timer.)
	$(call run,cat /sys/kernel/debug/fortytwo/jiffies)
	$(call run,cat /sys/kernel/debug/fortytwo/jiffies)

	$(call subsection,Write Operation)
	$(call run,echo 789 > /sys/kernel/debug/fortytwo/jiffies)

	$(call section,/sys/kernel/debug/fortytwo/foo)
	$(call behavior, w permissions for root ; r for all users)
	$(call run,ls -la /sys/kernel/debug/fortytwo/foo)

	$(call subsection,Write Operation)
	$(call behavior,Data written should be stored (up to one page))
	$(call run,whoami)
	$(call run,cat main.c > /sys/kernel/debug/fortytwo/foo)

	$(call subsection,Read Operation)
	$(call behavior,should return the stored data)
	$(call run,whoami)
	$(call run,cat /sys/kernel/debug/fortytwo/foo)

	$(call subsection,Invalid Write Operations)
	$(call behavior,Page too long)
	$(call run,whoami)
	$(call run,wc /usr/share/doc/linux-7.4.0/Makefile)
	$(call run,cat /usr/share/doc/linux-7.4.0/Makefile > /sys/kernel/debug/fortytwo/foo)

	$(call section,Unloading)
	$(call behavior, Unloading should remove everything the module is reponsible for)
	$(call run,rmmod $(NAME))
	$(call run,dmesg -T | tail -5)
	$(call run,ls -la /sys/kernel/debug/fortytwo)