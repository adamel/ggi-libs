AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggigpf.proto.target"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

target_la_LIBADD = $(top_builddir)/gpf/libggigpf.la -lgg
target_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
        -export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = target.la

target_la_SOURCES = init.c

sublibdir = $(libdir)/$(ggi_subdir)/gpf/proto

EXTRA_DIST = EXPSYMS target_gpf.h

