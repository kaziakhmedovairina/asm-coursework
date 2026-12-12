all: main libreverse.so

main: main.asm
	nasm -DSELF_TEST -f elf64 main.asm -o main.o
	ld -static -no-pie -o main main.o

main_normal: main.asm
	nasm -f elf64 main.asm -o main_normal.o
	ld -static -no-pie -o main_normal main_normal.o

reverse_api.o: reverse_api.asm
	nasm -f elf64 -o reverse_api.o reverse_api.asm

libreverse.so: reverse_api.o
	ld -shared -o libreverse.so reverse_api.o

check: all
	./main
	python3 external_test.py

clean:
	rm -f main main.o main_normal main_normal.o reverse_api.o libreverse.so

.PHONY: all check clean main_normal
