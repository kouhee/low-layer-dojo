FC = gfortran
CC = gcc
PYTHON = python3
FFLAGS ?= -O2 -g -fno-loop-interchange -Wall -Wextra
CFLAGS ?= -O2 -g -fno-loop-interchange -std=c11 -Wall -Wextra -Wpedantic

.PHONY: all run compare run-fortran run-c run-python run-scattered clean

all: cache_2d cache_2d_c cache_scattered

cache_2d: cache_2d.f90
	$(FC) $(FFLAGS) -o $@ $<

cache_2d_c: cache_2d.c
	$(CC) $(CFLAGS) -o $@ $<

cache_scattered: cache_scattered.c
	$(CC) $(CFLAGS) -o $@ $<

run: compare

compare: all
	@printf '\n=== Fortran ===\n'
	./cache_2d
	@printf '\n=== C ===\n'
	./cache_2d_c
	@printf '\n=== Python ===\n'
	$(PYTHON) cache_2d.py
	@printf '\n=== Individually allocated C elements ===\n'
	./cache_scattered

run-fortran: cache_2d
	./cache_2d

run-c: cache_2d_c
	./cache_2d_c

run-python:
	$(PYTHON) cache_2d.py

run-scattered: cache_scattered
	./cache_scattered

clean:
	rm -f cache_2d cache_2d_c cache_scattered *.mod
