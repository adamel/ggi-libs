#
#  MAKEFILE for the snazzymgr.
#

CFLAGS=-I../../include -Wall -g -O2
LDFLAGS=-lggi

OBJECTS=main.o util.o smoothtex.o roughtex.o ggitex.o bigfont.o \
	smallfont.o

all:	snazzymgr

clean:
	rm -f snazzymgr *.o

snazzymgr: $(OBJECTS) ../../gic/gic.a ../../recognizers/recognizers.a
	gcc $(OBJECTS) -o $@ -lggi ../../gic/gic.a \
	../../recognizers/recognizers.a -lm

.PHONY: all clean
