aarch64-linux-gnu-gcc -static -ggdb3 main.c -o ./run &&
qemu-aarch64 ./run 
#qemu-aarch64 -g 1234 ./run &
#gdb-multiarch -x gdb ./run
