a.out: main.o operations.o validation.o
	gcc main.o operations.o validation.o

main.o: main.c
	gcc -c main.c

operations.o: operations.c
	gcc -c operations.c

validation.o: validation.c
	gcc -c validation.c
