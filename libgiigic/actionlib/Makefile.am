AM_CPPFLAGS =
AM_CPPFLAGS += -DBUILDING_LIBGICACTION
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

lib_LTLIBRARIES = libgicaction.la

libgicaction_la_SOURCES = lazy.c

libgicaction_la_LDFLAGS = ${extra_libraries} -version-info 0:1 -no-undefined \
		-export-symbols $(srcdir)/EXPSYMS

#libgicaction_la_LIBADD = -lgg -lgic

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
