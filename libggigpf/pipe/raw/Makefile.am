INCLUDES = -I$(top_srcdir)/include $(extra_includes)
raw_la_LIBADD = $(top_builddir)/gpf/libgpf.la
raw_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = raw.la

raw_la_SOURCES = init.c funcs.c pipe.c

sublibdir = $(libdir)/$(ggi_subdir)/gpf/pipe

EXTRA_DIST = EXPSYMS raw_gpf.h
