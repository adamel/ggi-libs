CFLAGS=-I../../include -Wall -g
LDFLAGS=-lggi -L../.. -lgic

all:	test demo ggidemo confmgrdemo

clean:
	rm -f test demo ggidemo confmgrdemo *.o

test:	test.o

demo:	demo.o

ggidemo: ggidemo.o ggidemo.gic.o

confmgrdemo: confmgrdemo.o

.PHONY: all clean
