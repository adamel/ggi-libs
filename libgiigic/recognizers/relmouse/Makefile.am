AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgiigic.recognizer.relmouse"'
INCLUDES = -I${top_srcdir}/include ${extra_includes}

relmouse_la_LIBADD = ${top_builddir}/gic/libgiigic.la -lgg
relmouse_la_LDFLAGS = ${extra_libraries} -module -no-undefined \
	-avoid-version -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = relmouse.la

relmouse_la_SOURCES = relmouse.c

sublibdir = ${libdir}/ggi/gic/recognizer/

EXTRA_DIST = EXPSYMS
