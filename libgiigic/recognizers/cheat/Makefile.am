AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgiigic.recognizer.cheat"'
INCLUDES = -I${top_srcdir}/include ${extra_includes}

cheat_la_LIBADD = ${top_builddir}/gic/libgiigic.la -lgg
cheat_la_LDFLAGS = ${extra_libraries} -module -no-undefined \
	-avoid-version -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = cheat.la

cheat_la_SOURCES = cheat.c

sublibdir = ${libdir}/ggi/gic/recognizer/

EXTRA_DIST = EXPSYMS
