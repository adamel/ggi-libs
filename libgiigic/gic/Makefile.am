INCLUDES = -I${top_srcdir}/include ${extra_includes}

lib_LTLIBRARIES = libggigic.la

libggigic_la_SOURCES = action.c context.c control.c feature.c head.c init.c \
	manager.c recognizer.c

libggigic_la_LDFLAGS = ${extra_libraries} -version-info 0:1:0
libggigic_la_LIBADD = -lgg

EXTRA_DIST = EXPSYMS
