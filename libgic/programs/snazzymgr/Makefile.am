INCLUDES = -I$(top_srcdir)/include $(extra_includes)
LDADD = $(top_builddir)/gic/libgic.a \
	$(top_builddir)/recognizers/librecognizers.a -lgii

if USE_LIBGGI
libggi_progs = snazzymgr
else
libggi_progs =
endif

noinst_PROGRAMS = $(libggi_progs)

snazzymgr_SOURCES = bigfont.c ggitex.c main.c roughtex.c \
		smallfont.c smoothtex.c util.c

snazzymgr_LDADD = $(top_builddir)/gic/libgic.a \
	$(top_builddir)/recognizers/librecognizers.a \
	$(top_builddir)/actionlib/libactionlib.a -lgii -lggi -lm
