ARCHIVES = gic/gic.a recognizers/recognizers.a actionlib/actionlib.a
SUBDIRS = gic recognizers actionlib

# We compile for a shared library
CFLAGS = -g -Wall -Wstrict-prototypes -pedantic -fPIC -pipe
SHLDFLAGS = -g -shared -Wl,-soname,libgic.so -Wl,-whole-archive
SHLDPOSTFLAGS = -Wl,-no-whole-archive -lc

%.so:	%.a
	$(CC) -o $@ $(SHLDFLAGS) $^ $(SHLDPOSTFLAGS)

all:	subdirs libgic.so

libgic.so:	$(ARCHIVES)
	$(CC) -o $@ $(SHLDFLAGS) $^ $(SHLDPOSTFLAGS)

subdirs:
	for a in $(SUBDIRS); do make -C $$a ; done
