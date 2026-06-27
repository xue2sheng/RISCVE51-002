all: main.c
	riscv64-none-elf-gcc -nostdlib -T linker.ld main.c -o test002.elf -march=rv64gc -mabi=lp64d -mcmodel=medany
run: test002.elf
	renode -e "i @./polarfire.resc"
clean: test002.elf
	rm -rf test002.elf
