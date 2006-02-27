AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggigpf.pipe.rgba"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
rgba_la_LIBADD = $(top_builddir)/gpf/libggigpf.la -lgg
rgba_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = rgba.la

rgba_la_SOURCES = init.c funcs.c conv.c pipe.c

sublibdir = $(libdir)/$(ggi_subdir)/gpf/pipe

EXTRA_DIST = EXPSYMS rgba_gpf.h
