AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgiigic.recognizer.valuator"'
INCLUDES = -I${top_srcdir}/include ${extra_includes}

valuator_la_LIBADD = ${top_builddir}/gic/libgiigic.la -lgii -lgg
valuator_la_LDFLAGS = ${extra_libraries} -module -no-undefined \
	-avoid-version -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = valuator.la

valuator_la_SOURCES = valuator.c

sublibdir = ${libdir}/ggi/gic/recognizer/

EXTRA_DIST = EXPSYMS
