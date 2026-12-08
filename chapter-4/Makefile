CC = gcc
error_functions = ../lib/error_functions.c
get_num = ../lib/get_num.c

seek_io:
	$(CC) seek_io.c -o seek_io.o $(error_functions) $(get_num)
seek_io.o:
	./seek_io.o $(ARGS)

copy:
	$(CC) copy.c -o copy.o $(error_functions)
copy.o:
	./copy.o $(ARGS)

4-1:
	$(CC) exercises/4-1.c -o exercises/4-1.o $(error_functions)
4-1.o:
	./exercises/4-1.o $(ARGS)

4-2:
	$(CC) exercises/4-2.c -o exercises/4-2.o $(error_functions)
4-2.o:
	./exercises/4-2.o $(ARGS)

write_with_holes:
	$(CC) exercises/write_with_holes.c -o exercises/write_with_holes.o $(error_functions)
write_with_holes.o:
	./exercises/write_with_holes.o

.PHONY: seek_io seek_io.o \
	copy copy.o \
	4-1 4-1.o \
	4-2 4-2.o \
	write_with_holes write_with_holes.o
