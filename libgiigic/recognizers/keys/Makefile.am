AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgiigic.recognizer.keys"'
INCLUDES = -I${top_srcdir}/include ${extra_includes}

keys_la_LIBADD = ${top_builddir}/gic/libgiigic.la -lgg
keys_la_LDFLAGS = ${extra_libraries} -module -no-undefined \
	-avoid-version -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = keys.la

keys_la_SOURCES = keys.c

sublibdir = ${libdir}/ggi/gic/recognizer/

EXTRA_DIST = EXPSYMS
