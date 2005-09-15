recognizersdir = $(top_builddir)/recognizers
recognizerslibdir = ${libdir}/${ggi_subdir}/gic/recognizer

EXTRA_LTLIBRARIES = cheat.la keys.la mousebutton.la relmouse.la valuator.la

recognizerslib_LTLIBRARIES = @RECOGNIZERMODULES@


libgiigic = ${top_builddir}/gic/libgiigic.la


cheat_la_LIBADD = ${recognizersdir}/cheat/libcheat.la ${libgiigic}
cheat_la_SOURCES =
cheat_la_LDFLAGS = -rpath ${recognizerslibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/recognizers/cheat/EXPSYMS

keys_la_LIBADD = ${recognizersdir}/keys/libkeys.la ${libgiigic}
keys_la_SOURCES =
keys_la_LDFLAGS = -rpath ${recognizerslibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/recognizers/keys/EXPSYMS

mousebutton_la_LIBADD = ${recognizersdir}/mousebutton/libmousebutton.la ${libgiigic}
mousebutton_la_SOURCES =
mousebutton_la_LDFLAGS = -rpath ${recognizerslibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/recognizers/mousebutton/EXPSYMS

relmouse_la_LIBADD = ${recognizersdir}/relmouse/librelmouse.la ${libgiigic}
relmouse_la_SOURCES =
relmouse_la_LDFLAGS = -rpath ${recognizerslibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/recognizers/relmouse/EXPSYMS

valuator_la_LIBADD = ${recognizersdir}/valuator/libvaluator.la ${libgiigic}
valuator_la_SOURCES =
valuator_la_LDFLAGS = -rpath ${recognizerslibdir} ${extra_libraries} \
	-shared -module -no-undefined -avoid-version \
	-export-symbols ${top_srcdir}/recognizers/valuator/EXPSYMS

