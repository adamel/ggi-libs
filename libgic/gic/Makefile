CFLAGS=-Wall -g -pedantic -I../include

all:	gic.a

clean:
	rm -f *.o gic.a

gic.a:	feature.o control.o context.o head.o recognizer.o action.o \
	manager.o init.o
	$(AR) -rcs $@ $?

.PHONY: all clean
