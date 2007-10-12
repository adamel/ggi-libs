/* $Id: gic.h,v 1.8 2007/10/12 22:17:53 cegger Exp $
******************************************************************************

   LibGII internals
 
   Copyright (C) 1999 Andreas Beck	[becka@ggi-project.org]

   Permission is hereby granted, free of charge, to any person obtaining a
   copy of this software and associated documentation files (the "Software"),
   to deal in the Software without restriction, including without limitation
   the rights to use, copy, modify, merge, publish, distribute, sublicense,
   and/or sell copies of the Software, and to permit persons to whom the
   Software is furnished to do so, subject to the following conditions:

   The above copyright notice and this permission notice shall be included in
   all copies or substantial portions of the Software.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#ifndef _GGI_INTERNAL_GIC_H
#define _GGI_INTERNAL_GIC_H


#include <ggi/gic.h>
#include <ggi/gg-queue.h>

#define RECOGNIZER_DRIVER_INIT(hand)		\
	GG_SLIST_INIT(&(hand)->reclist)
#define RECOGNIZER_DRIVER_INSERT(hand, elm)	\
	GG_SLIST_INSERT_HEAD(&(hand)->reclist, elm, next)
#define RECOGNIZER_DRIVER_REMOVE(hand, elm)	\
	GG_SLIST_REMOVE(&(hand)->reclist, elm, gic_recognizerlist, next)
#define RECOGNIZER_DRIVER_FOREACH(hand, elm)	\
	GG_SLIST_FOREACH(elm, &(hand)->reclist, next)

struct gic_recognizerlist {
	GG_SLIST_ENTRY(gic_recognizerlist) next;
	struct gic_recognizerdriver *driver;
	void *handle;
};

struct gic_handle {
	struct gg_module *input;
	GG_SLIST_HEAD(, gic_recognizerlist) reclist;
};

int _gicRecognizerDriverRegister(struct gic_handle *hand,
		struct gic_recognizerdriver *driver, void *handle);


#define GIC_HANDLE(stem) STEM_API_DATA(stem, (libgiigic), struct gic_handle *)
#define GIC_PRIV(stem) STEM_API_PRIV(stem, (libgiigic))


#endif /* _GGI_INTERNAL_GIC_H */
