CFLAGS=-Wall -g -pedantic -I../include

all:	recognizers.a

clean:
	$(MAKE) -C keys clean
	$(MAKE) -C relmouse clean
	$(MAKE) -C mousebutton clean
	$(MAKE) -C cheat clean

recognizers.a:	keys/keys.o relmouse/relmouse.o \
		mousebutton/mousebutton.o cheat/cheat.o
	$(AR) -rcs $@ $?

keys/keys.o:
	$(MAKE)	-C keys

relmouse/relmouse.o:
	$(MAKE)	-C relmouse

mousebutton/mousebutton.o:
	$(MAKE)	-C mousebutton

cheat/cheat.o:
	$(MAKE)	-C cheat

.PHONY: all clean
