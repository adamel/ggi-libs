AM_CPPFLAGS = -DDEBUG_NAMESPACE='"libgiigic.recognizer.mousebutton"'
INCLUDES = -I${top_srcdir}/include ${extra_includes}

mousebutton_la_LIBADD = ${top_builddir}/gic/libgiigic.la -lgg
mousebutton_la_LDFLAGS = ${extra_libraries} -module -no-undefined \
	-avoid-version -export-symbols ${srcdir}/EXPSYMS

sublib_LTLIBRARIES = mousebutton.la

mousebutton_la_SOURCES = mousebutton.c

sublibdir = ${libdir}/ggi/gic/recognizer/

EXTRA_DIST = EXPSYMS
