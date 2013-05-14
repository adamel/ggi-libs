AM_CPPFLAGS =
AM_CPPFLAGS += -DDEBUG_NAMESPACE='"libggigpf"'
AM_CPPFLAGS += -DBUILDING_LIBGPF
AM_CPPFLAGS += -I${top_srcdir}/include
AM_CPPFLAGS += @AM_CPPFLAGS@

libggigpf_la_LIBADD = -lggi -lgg -lm

lib_LTLIBRARIES = libggigpf.la

libggigpf_la_SOURCES = init.c stubs.c gpf.c dl.c internal.c parse.c \
		pipe.c pipe_mgr.c helpers.c datamgr.c

libggigpf_la_LDFLAGS = $(extra_libraries) -version-info 0:2:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
