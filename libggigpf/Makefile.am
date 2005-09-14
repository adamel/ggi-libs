AUTOMAKE_OPTIONS = 1.4 foreign

SUBDIRS = include gpf io proto pipe doc m4 demos

ggiconfdatadir = $(sysconfdir)/$(ggi_subdir)
ggiconfdata_DATA = libggigpf.conf

DISTCLEANFILES = libggigpf.conf config.lt

MAINTAINERCLEANFILES = configure aclocal.m4 acinclude.m4 autom4te.cache \
	Makefile.in config.h.in

EXTRA_DIST = autogen.sh checkversion.sh
