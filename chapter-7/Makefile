CC = gcc
error_functions = ../lib/error_functions.c
get_num = ../lib/get_num.c

free_and_sbrk:
	$(CC) free_and_sbrk.c -o free_and_sbrk.o $(error_functions) $(get_num)
free_and_sbrk.o:
	./free_and_sbrk.o $(ARGS)

7-1:
	$(CC) exercises/7-1.c -o exercises/7-1.o $(error_functions) $(get_num)
7-1.o:
	./exercises/7-1.o $(ARGS)

7-2:
	$(CC) exercises/7-2.c -o exercises/7-2.o $(error_functions)
7-2.o:
	./exercises/7-2.o

.PHONY: free_and_sbrk free_and_sbrk.o \
	7-1 7-1.o \
	7-2 7-2.o

