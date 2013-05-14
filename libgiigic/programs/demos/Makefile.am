AM_CPPFLAGS =
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

LDADD = ${top_builddir}/gic/libgiigic.la -lgg

if USE_LIBGGI
libggi_progs = ggidemo confmgrdemo
else
libggi_progs =
endif

EXTRA_PROGRAMS = ggidemo confmgrdemo

noinst_PROGRAMS = demo $(libggi_progs)

ggidemo_SOURCES =  ggidemo.c ggidemo.gic.c
ggidemo_LDADD = $(top_builddir)/gic/libgiigic.la \
	$(top_builddir)/actionlib/libgicaction.la \
	-lggi -lgii -lgg -lm

confmgrdemo_LDADD = $(top_builddir)/gic/libgiigic.la \
	-lggi -lgii -lgg

EXTRA_DIST = confmgrdemo.gic demo.gic

MAINTAINERCLEANFILES = Makefile.in
