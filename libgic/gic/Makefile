CFLAGS=-Wall -g -pedantic -I../include

all:	gic.a

gic.a:	feature.o control.o context.o head.o recognizer.o action.o init.o
	$(AR) -rcs $@ $?
