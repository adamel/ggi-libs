CFLAGS=-Wall -g -pedantic -I../include

all:	recognizers.a

recognizers.a:	keys/keys.o relmouse/relmouse.o \
		mousebutton/mousebutton.o
	$(AR) -rcs $@ $?
