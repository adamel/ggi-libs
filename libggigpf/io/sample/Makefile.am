INCLUDES = -I$(top_srcdir)/include $(extra_includes)
<sample>_la_LIBADD = $(top_builddir)/gpf/libgpf.la -lggi
<sample>_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = <sample>.la

<sample>_la_SOURCES = init.c funcs.c pipe.c conv.c

sublibdir = $(libdir)/$(ggi_subdir)/gpf/io

EXTRA_DIST = EXPSYMS <sample>_gpf.h
