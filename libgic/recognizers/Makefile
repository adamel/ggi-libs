# $Id: Makefile,v 1.2 1998/03/12 17:10:58 becka Exp $
# -----------------------------------------------------------------------------
#
#	Copyright (C) 1997 by The GGI Project
#
# -----------------------------------------------------------------------------
#
#	This program is free software; you can redistribute it and/or modify
#	it under the terms of the GNU Library General Public License as 
#	published by the Free Software Foundation; either version 2, or 
#	(at your option) any later version.
#
#	You should have received a copy of the GNU Library General Public 
#	License	along with this program; see the file COPYING.LGPL .  
#	If not, write to the Free Software Foundation, 675 Mass Ave, 
#	Cambridge, MA 02139, USA.
#
# ----------------------------------------------------------------------------

include $(TOPLEVEL)/rules/defs

DLLDIR=$(shell pwd)/dll
MFLAGS=DLLDIR=$(DLLDIR)

SUBDIRS= keys

ifeq (.config,$(wildcard .config))
include $(TOPLEVEL)/.config
endif

include $(TOPLEVEL)/Makerules

install::
