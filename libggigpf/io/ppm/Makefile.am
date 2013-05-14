AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggigpf.io.ppm"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

ppm_la_LIBADD = $(top_builddir)/gpf/libggigpf.la -lggi -lgg
ppm_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = ppm.la

ppm_la_SOURCES = init.c funcs.c pipe.c conv.c

sublibdir = $(libdir)/$(ggi_subdir)/gpf/io

EXTRA_DIST = EXPSYMS ppm_gpf.h
