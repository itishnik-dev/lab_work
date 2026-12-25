lab.exe: main.o deque.o sort.o input.o bench.o
	gcc main.o deque.o sort.o input.o bench.o -o lab.exe

main.o: main.c deque.h input.h bench.h
	gcc -O2 -c main.c -o main.o

deque.o: deque.c deque.h
	gcc -O2 -c deque.c -o deque.o

sort.o: sort.c sort.h deque.h
	gcc -O2 -c sort.c -o sort.o

input.o: input.c input.h sort.h deque.h
	gcc -O2 -c input.c -o input.o

bench.o: bench.c bench.h sort.h deque.h
	gcc -O2 -c bench.c -o bench.o

clean:
	del /Q *.o lab.exe