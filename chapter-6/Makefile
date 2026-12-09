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

.PHONY: process_id process_id.o \
	process_segments process_segments.o
