AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libgiigic.recognizer.valuator"'
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libvaluator_la_LIBADD = -lgii

noinst_LTLIBRARIES = libvaluator.la

libvaluator_la_SOURCES = valuator.c

EXTRA_DIST = EXPSYMS

MAINTAINERCLEANFILES = Makefile.in
