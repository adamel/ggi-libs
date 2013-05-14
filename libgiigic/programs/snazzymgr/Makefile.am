AM_CPPFLAGS =
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

LDADD = $(top_builddir)/gic/libgiigic.la -lgii -lgg

if USE_LIBGGI
libggi_progs = snazzymgr
else
libggi_progs =
endif

EXTRA_PROGRAMS = snazzymgr

noinst_PROGRAMS = $(libggi_progs)

snazzymgr_SOURCES = bigfont.c ggitex.c main.c roughtex.c \
		smallfont.c smoothtex.c util.c

snazzymgr_LDADD = $(top_builddir)/gic/libgiigic.la \
	$(top_builddir)/actionlib/libgicaction.la \
	-lggi -lgii -lgg -lm

EXTRA_DIST = snazzy.h configmanager.gic

MAINTAINERCLEANFILES = Makefile.in
