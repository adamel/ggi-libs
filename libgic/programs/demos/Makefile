CFLAGS=-I../../include -Wall -g
LDFLAGS=-lggi

all:	test demo ggidemo

test:	test.o ../../gic/gic.a ../../recognizers/recognizers.a

demo:	demo.o ../../gic/gic.a ../../recognizers/recognizers.a

ggidemo: ggidemo.o ggidemo.gic.o ../../gic/gic.a ../../recognizers/recognizers.a
