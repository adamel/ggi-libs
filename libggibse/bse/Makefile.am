AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggibse"'
AM_CPPFLAGS += -DBUILDING_LIBBSE
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libggibse_la_LIBADD = -lggiblt -lggiovl -lggigalloc -lggi

lib_LTLIBRARIES = libggibse.la

libggibse_la_SOURCES = init.c bse.c
libggibse_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
