INCLUDES = -I$(top_srcdir)/include $(extra_includes)
LDADD = $(top_builddir)/gic/libggigic.la -lgii -lgg ${THREADLIBS}

if USE_LIBGGI
libggi_progs = snazzymgr
else
libggi_progs =
endif

EXTRA_PROGRAMS = snazzymgr

noinst_PROGRAMS = $(libggi_progs)

snazzymgr_SOURCES = bigfont.c ggitex.c main.c roughtex.c \
		smallfont.c smoothtex.c util.c

snazzymgr_LDADD = $(top_builddir)/gic/libggigic.la \
	$(top_builddir)/actionlib/libgicaction.la \
	-lggi -lgii -lgg -lm ${THREADLIBS}

EXTRA_DIST = snazzy.h
