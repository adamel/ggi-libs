INCLUDES = -DBUILDING_LIBBSE  -I$(top_srcdir)/include $(extra_includes)
libbse_la_LIBADD = -lblt -lovl -lgalloc -lggi

lib_LTLIBRARIES = libbse.la

libbse_la_SOURCES = init.c bse.c
libbse_la_LDFLAGS = $(extra_libraries) -version-info 1:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
