INCLUDES = -DBUILDING_LIBGIC -I$(top_srcdir)/include \
		-I$(top_builddir)/include $(extra_includes)

lib_LTLIBRARIES = libggigic.la
libggigic_la_LIBADD = -lgg

libggigic_la_SOURCES = action.c context.c control.c feature.c head.c init.c \
		manager.c recognizer.c
libggigic_la_LDFLAGS = $(extra_libraries) -version-info 1:0:0 -no-undefined \
		-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
