AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggigpf.io.libggi"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
libggi_la_LIBADD = $(top_builddir)/gpf/libggigpf.la -lggi -lgg
libggi_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = libggi.la

libggi_la_SOURCES = init.c funcs.c proto.c pipe.c conv.c

sublibdir = $(libdir)/$(ggi_subdir)/gpf/io

EXTRA_DIST = EXPSYMS libggi_gpf.h
