CFLAGS=-Wall -g -pedantic -I../include

all:	actionlib.a

clean:
	$(MAKE) -C lazy clean

actionlib.a:	lazy/lazy.o 
	$(AR) -rcs $@ $?

lazy/lazy.o:
	$(MAKE)	-C lazy

.PHONY: all clean
