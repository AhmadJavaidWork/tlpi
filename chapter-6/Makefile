CC = gcc
error_functions = ../lib/error_functions.c

process_id:
	$(CC) process_id.c -o process_id.o $(error_functions)
process_id.o:
	./process_id.o

process_segments:
	$(CC) process_segments.c -o process_segments.o $(error_functions)
process_segments.o:
	./process_segments.o

page_size:
	$(CC) page_size.c -o page_size.o $(error_functions)
page_size.o:
	./page_size.o

cmdline:
	$(CC) cmdline.c -o cmdline.o
cmdline.o:
	./cmdline.o $(ARGS)

argmax:
	$(CC) argmax.c -o argmax.o $(error_functions)
argmax.o:
	./argmax.o

environ:
	$(CC) environ.c -o environ.o $(error_functions)
environ.o:
	./environ.o

setjmp_vars:
	$(CC) setjmp_vars.c -o setjmp_vars.o $(ARGS)
setjmp_vars.o:
	./setjmp_vars.o

6-1:
	$(CC) exercises/6-1.c -o exercises/6-1.o
6-1.o:
	./exercises/6-1.o

6-2:
	$(CC) exercises/6-2.c -o exercises/6-2.o $(ARGS)
6-2.o:
	./exercises/6-2.o

6-3:
	$(CC) exercises/6-3.c -o exercises/6-3.o $(error_functions)
6-3.o:
	./exercises/6-3.o $(ARGS)

.PHONY: process_id process_id.o \
	process_segments process_segments.o \
	page_size page_size.o \
	cmdline cmdline.o \
	argmax argmax.o \
	environ environ.o \
	setjmp_vars setjmp_vars.o \
	6-1 6-1.o \
	6-2 6-2.o \
	6-3 6-3.o
