CFLAGS=-Wall -g -pedantic -I../include

all:	recognizers.a

recognizers.a:	keys/keys.o relmouse/relmouse.o \
		mousebutton/mousebutton.o cheat/cheat.o
	$(AR) -rcs $@ $?

keys/keys.o:
	$(MAKE)	-C keys

relmouse/relmouse.o:
	$(MAKE)	-C relmouse

cheat/cheat.o:
	$(MAKE)	-C cheat
