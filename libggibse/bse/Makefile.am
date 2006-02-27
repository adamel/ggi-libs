AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggibse"' -DBUILDING_LIBBSE
INCLUDES = -I$(top_srcdir)/include $(extra_includes)
libggibse_la_LIBADD = -lggiblt -lggiovl -lggigalloc -lggi

lib_LTLIBRARIES = libggibse.la

libggibse_la_SOURCES = init.c bse.c
libggibse_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
