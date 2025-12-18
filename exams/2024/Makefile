CC           := gcc
LD           := gcc

CFLAGS       += -Wall
CFLAGS       += -fno-common
CFLAGS 	     += -g
CFLAGS       += -fsanitize=address

all: 
	cc $(CFLAGS) -o T1 T1.c
	cc $(CFLAGS) -o T2 T2.c

clean:
	rm -f T1 T2
