INCLUDES = -I$(top_srcdir)/include $(extra_includes)
native_gpf_la_LIBADD = $(top_builddir)/gpf/libgpf.la
native_gpf_la_LDFLAGS = $(extra_libraries) -module -no-undefined -avoid-version \
	-export-symbols $(srcdir)/EXPSYMS

sublib_LTLIBRARIES = native_gpf.la

native_gpf_la_SOURCES = init.c

sublibdir = $(libdir)/ggi/gpf/fileformats

EXTRA_DIST = EXPSYMS nativegpf.h
