INCLUDES = -DBUILDING_LIBGPF  -I$(top_srcdir)/include $(extra_includes)
libgpf_la_LIBADD = -lggi -lgg -lm

lib_LTLIBRARIES = libgpf.la

libgpf_la_SOURCES = init.c stubs.c gpf.c dl.c internal.c parse.c \
		pipe.c pipe_mgr.c helpers.c

libgpf_la_LDFLAGS = $(extra_libraries) -version-info 0:1:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
