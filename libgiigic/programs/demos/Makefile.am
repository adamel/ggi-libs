INCLUDES = -I$(top_srcdir)/include $(extra_includes)
LDADD = ${top_builddir}/gic/libggigic.la

if USE_LIBGGI
libggi_progs = ggidemo confmgrdemo
else
libggi_progs =
endif

noinst_PROGRAMS = demo $(libggi_progs)

ggidemo_SOURCES =  ggidemo.c ggidemo.gic.c
ggidemo_LDADD = $(top_builddir)/gic/libggigic.la \
	$(top_builddir)/actionlib/libgicaction.la \
	-lgii -lggi -lm

confmgrdemo_LDADD = $(top_builddir)/gic/libggigic.la -lgii -lggi
