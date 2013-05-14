AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggigpf.io.null"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

null_la_LIBADD = $(top_builddir)/gpf/libggigpf.la -lggi -lgg
null_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = null.la

null_la_SOURCES = init.c funcs.c pipe.c proto.c conv.c

sublibdir = $(libdir)/$(ggi_subdir)/gpf/io

EXTRA_DIST = EXPSYMS null_gpf.h
