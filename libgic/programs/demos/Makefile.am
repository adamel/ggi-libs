INCLUDES = -I$(top_srcdir)/include $(extra_includes)
LDADD = $(top_builddir)/gic/libgic.a \
	$(top_builddir)/recognizers/librecognizers.a -lgii

if USE_LIBGGI
libggi_progs = ggidemo confmgrdemo
else
libggi_progs =
endif

noinst_PROGRAMS = test demo $(libggi_progs)

ggidemo_SOURCES =  ggidemo.c ggidemo.gic.c
ggidemo_LDADD = $(top_builddir)/gic/libgic.a \
	$(top_builddir)/recognizers/librecognizers.a \
	$(top_builddir)/actionlib/libactionlib.a -lgii -lggi

confmgrdemo_LDADD = $(top_builddir)/gic/libgic.a \
	$(top_builddir)/recognizers/librecognizers.a -lgii -lggi
