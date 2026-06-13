FILE = src/lm75_driver.o
obj-m += src/lm75_driver.o

all: 
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules
clean:
	rm -rf src/*.o src/*.ko src/*.elf src/*.o.d

