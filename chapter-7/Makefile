CC = gcc
error_functions = ../lib/error_functions.c
get_num = ../lib/get_num.c

free_and_sbrk:
	$(CC) free_and_sbrk.c -o free_and_sbrk.o $(error_functions) $(get_num)
free_and_sbrk.o:
	./free_and_sbrk.o $(ARGS)

.PHONY: free_and_sbrk free_and_sbrk.o

