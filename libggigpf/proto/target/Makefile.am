INCLUDES = -I$(top_srcdir)/include $(extra_includes)
target_la_LIBADD = $(top_builddir)/gpf/libgpf.la -lgii -lgg
target_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = target.la

target_la_SOURCES = init.c funcs.c

sublibdir = $(libdir)/$(ggi_subdir)/gpf/proto

EXTRA_DIST = EXPSYMS target_gpf.h

