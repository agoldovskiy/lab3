lab4.exe: main.o deque.o sorting.o files.o benchmark.o
	gcc main.o deque.o sorting.o files.o benchmark.o -o lab4.exe

main.o: main.c files.h sorting.h benchmark.h deque.h
	gcc -std=c11 -O2 -Wall -Wextra -c main.c -o main.o

deque.o: deque.c deque.h
	gcc -std=c11 -O2 -Wall -Wextra -c deque.c -o deque.o

sorting.o: sorting.c sorting.h deque.h
	gcc -std=c11 -O2 -Wall -Wextra -c sorting.c -o sorting.o

files.o: files.c files.h deque.h
	gcc -std=c11 -O2 -Wall -Wextra -c files.c -o files.o

benchmark.o: benchmark.c benchmark.h files.h sorting.h deque.h
	gcc -std=c11 -O2 -Wall -Wextra -c benchmark.c -o benchmark.o
