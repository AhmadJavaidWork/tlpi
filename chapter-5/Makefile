CC = gcc
error_functions = ../lib/error_functions.c
get_num = ../lib/get_num.c

open_flags:
	$(CC) open_flags.c -o open_flags.o $(error_functions)
open_flags.o:
	./open_flags.o $(ARGS)

dup_fd:
	$(CC) dup_fd.c -o dup_fd.o $(error_functions)
dup_fd.o:
	./dup_fd.o $(ARGS)

t_readv:
	$(CC) t_readv.c -o t_readv.o $(error_functions)
t_readv.o:
	./t_readv.o $(ARGS)

create_file:
	$(CC) create_file.c -o create_file.o $(error_functions) $(get_num)
create_file.o:
	./create_file.o $(ARGS)

open_large_file:
	$(CC) open_large_file.c -o open_large_file.o $(error_functions)
open_large_file-32:
	$(CC) open_large_file.c -o open_large_file.o -m32 $(error_functions)
open_large_file-lfs:
	$(CC) open_large_file.c -o open_large_file.o -m32 -D_FILE_OFFSET_BITS=64 $(error_functions)
open_large_file.o:
	./open_large_file.o $(ARGS)

cat_offset:
	$(CC) cat_offset.c -o cat_offset.o $(error_functions) $(get_num)
cat_offset.o:
	./cat_offset.o $(ARGS)

5-1:
	$(CC) exercises/5-1.c -o exercises/5-1.o $(error_functions) $(ARGS)
5-1.o:
	./exercises/5-1.o $(ARGS)

5-2:
	$(CC) exercises/5-2.c -o exercises/5-2.o $(error_functions)
5-2.o:
	./exercises/5-2.o $(ARGS)

5-3:
	$(CC) exercises/5-3.c -o exercises/5-3.o $(error_functions) $(get_num)
5-3.o:
	./exercises/5-3.o $(ARGS)

5-4:
	$(CC) exercises/5-4.c -o exercises/5-4.o $(error_functions)
5-4.o:
	./exercises/5-4.o

5-5:
	$(CC) exercises/5-5.c -o exercises/5-5.o $(error_functions)
5-5.o:
	./exercises/5-5.o

5-6:
	$(CC) exercises/5-6.c -o exercises/5-6.o $(error_functions)
5-6.o:
	./exercises/5-6.o

5-7:
	$(CC) exercises/5-7.c -o exercises/5-7.o $(error_functions)
5-7.o:
	./exercises/5-7.o

.PHONY: open_flags open_flags.o \
    dup_fd dup_fd.o \
	t_readv t_readv.o \
	create_file create_file.o \
	open_large_file open_large_file.o \
	cat_offset cat_offset.o \
	5-1 5-1.o \
	5-2 5-2.o \
	5-3 5-3.o \
	5-4 5-4.o \
	5-5 5-5.o \
	5-6 5-6.o \
	5-7 5-7.o
