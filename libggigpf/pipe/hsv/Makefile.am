AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggigpf.pipe.hsv"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
hsv_la_LIBADD = $(top_builddir)/gpf/libggigpf.la -lgg -lm
hsv_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = hsv.la

hsv_la_SOURCES = init.c funcs.c conv.c pipe.c

sublibdir = $(libdir)/$(ggi_subdir)/gpf/pipe

EXTRA_DIST = EXPSYMS hsv_gpf.h
