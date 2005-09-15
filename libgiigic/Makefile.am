AUTOMAKE_OPTIONS = 1.4 foreign

SUBDIRS = include actionlib recognizers gic recognizers-shared programs doc m4

gicconfdatadir = $(sysconfdir)/$(ggi_subdir)
gicconfdata_DATA = libgiigic.conf

DISTCLEANFILES = libgiigic.conf config.lt

MAINTAINERCLEANFILES = configure aclocal.m4 acinclude.m4 autom4te.cache \
	Makefile.in config.h.in

EXTRA_DIST = autogen.sh checkversion.sh
