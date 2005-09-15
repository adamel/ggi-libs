builtins_libs =

include $(srcdir)/builtins.am

AM_CFLAGS = -DDEBUG_NAMESPACE='"libgiigic"' -DBUILDING_LIBGIC -I$(top_srcdir)/include
INCLUDES = -I$(top_srcdir)/include -I$(top_builddir)/include $(extra_includes)

lib_LTLIBRARIES = libgiigic.la
libgiigic_la_LIBADD = $(builtins_libs) -lgg

libgiigic_la_SOURCES = action.c builtins.c context.c control.c feature.c \
		head.c init.c manager.c recognizer.c
libgiigic_la_LDFLAGS = $(extra_libraries) -version-info 1:1:0 -no-undefined \
		-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
