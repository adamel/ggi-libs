INCLUDES = -I$(top_srcdir)/include $(extra_includes)
LDADD = ${top_builddir}/gic/libggigic.la -lgg ${THREADLIBS}

if USE_LIBGGI
libggi_progs = ggidemo confmgrdemo
else
libggi_progs =
endif

EXTRA_PROGRAMS = ggidemo confmgrdemo

noinst_PROGRAMS = demo $(libggi_progs)

ggidemo_SOURCES =  ggidemo.c ggidemo.gic.c
ggidemo_LDADD = $(top_builddir)/gic/libggigic.la \
	$(top_builddir)/actionlib/libgicaction.la \
	-lggi -lgii -lgg -lm ${THREADLIBS}

confmgrdemo_LDADD = $(top_builddir)/gic/libggigic.la \
	-lggi -lgii -lgg ${THREADLIBS}
