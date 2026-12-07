CC = gcc
error_functions = ../lib/error_functions.c
get_num = ../lib/get_num.c

dup_fd:
	$(CC) dup_fd.c -o dup_fd.o $(error_functions)
dup_fd.o:
	./dup_fd.o $(ARGS)

.PHONY: dup_fd dup_fd.o
