AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggigpf.proto.sample"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

sample_la_LIBADD = $(top_builddir)/gpf/libggigpf.la -lgg
sample_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = sample.la

sample_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/$(ggi_subdir)/gpf/proto

EXTRA_DIST = EXPSYMS sample_gpf.h

