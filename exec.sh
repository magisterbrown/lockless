aarch64-linux-gnu-gcc -g3 -c exclusive.S -o exclusive.o &&
aarch64-linux-gnu-gcc -static -g3 main.c exclusive.o -o run &&
#aarch64-linux-gnu-gcc -static -ggdb3 main.c -o ./run  &&
qemu-aarch64 -g 1234 ./run &
gdb-multiarch -x gdb ./run
#qemu-aarch64 ./run  
