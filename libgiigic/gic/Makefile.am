builtins_libs =

include $(srcdir)/builtins.am

AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgiigic"'
AM_CPPFLAGS += -DBUILDING_LIBGIC
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += -I$(top_builddir)/include
AM_CPPFLAGS += @AM_CPPFLAGS@

lib_LTLIBRARIES = libgiigic.la
libgiigic_la_LIBADD = $(builtins_libs) -lgg

libgiigic_la_SOURCES = action.c builtins.c context.c control.c feature.c \
		head.c init.c manager.c recognizer.c
BUILT_SOURCES = $(top_builddir)/gic/builtins.inc
libgiigic_la_LDFLAGS = $(extra_libraries) -version-info 2:0:0 -no-undefined \
		-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS

MOSTLYCLEANFILES = builtins.inc
MAINTAINERCLEANFILES = Makefile.in

$(top_builddir)/gic/builtins.inc: $(top_srcdir)/libgiigic.conf.in
	SED=$(SED) $(srcdir)/genconf.sh $(top_srcdir) libgiigic.conf.in >$@
