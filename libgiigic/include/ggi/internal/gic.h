/* $Id: gic.h,v 1.1.1.1 2001/04/22 19:02:58 cegger Exp $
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

#define _BUILDING_LIBGIC

typedef struct gic_handle  *gic_handle_t;

#include <ggi/gic.h>
#include <ggi/internal/gic_debug.h>

typedef struct gic_recognizerlist {
	struct gic_recognizerlist	*next;
	gic_recognizerdriver		*driver;
	void 				*handle;
} gic_recognizerlist;

typedef struct gic_handle {
	gii_input_t		input;
	gic_recognizerlist	*reclist;
} gic_handle;

int _gicRecognizerDriverRegister(gic_handle_t hand,
                gic_recognizerdriver *driver,void *handle);

#endif /* _GGI_INTERNAL_GIC_H */
