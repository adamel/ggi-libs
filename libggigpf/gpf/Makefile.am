AM_CPPFLAGS += -DBUILDING_LIBGPF -DDEBUG_NAMESPACE='"libggigpf"'
INCLUDES  = -I$(top_srcdir)/include $(extra_includes)
libggigpf_la_LIBADD = -lggi -lgg -lm

lib_LTLIBRARIES = libggigpf.la

libggigpf_la_SOURCES = init.c stubs.c gpf.c dl.c internal.c parse.c \
		pipe.c pipe_mgr.c helpers.c datamgr.c

libggigpf_la_LDFLAGS = $(extra_libraries) -version-info 0:2:0 -no-undefined \
	-export-symbols $(srcdir)/EXPSYMS

EXTRA_DIST = EXPSYMS
