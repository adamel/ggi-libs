INCLUDES = -I$(top_srcdir)/include $(extra_includes)
auto_la_LIBADD = $(top_builddir)/gpf/libgpf.la
auto_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = auto.la

auto_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/$(ggi_subdir)/gpf/pipe

EXTRA_DIST = EXPSYMS auto_gpf.h
