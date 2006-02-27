AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggigpf.proto.file"'
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
file_la_LIBADD = $(top_builddir)/gpf/libggigpf.la -lgg
file_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = file.la

file_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/$(ggi_subdir)/gpf/proto

EXTRA_DIST = EXPSYMS file_gpf.h

