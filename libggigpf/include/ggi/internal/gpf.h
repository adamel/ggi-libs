/*
   ******************************************************************************

   LIBGPF: library internals

   Copyright (C) 2000 Christoph Egger   [Christoph_Egger@t-online.de]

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

#ifndef _GGI_GPF_INT_H
#define _GGI_GPF_INT_H


#define _BUILDING_LIBGPF


#include <ggi/ggi.h>
#include <ggi/internal/debug.h>
#include <ggi/gpf.h>


/* Data types for the API functions */
typedef int (gpffunc_function1)(ggi_visual_t vis, int arg1);
typedef int (gpffunc_function2)(ggi_visual_t vis, int arg1, int arg2);

typedef struct gpfpriv {
	gpffunc_function1  *function1; /* Ponter to an API function */
	gpffunc_function2  *function2; /* Ponter to another API function */

	void *priv;	/* Here sublibs can store visual specific private data.
			   If you have more than one sublib (for each visual)
			   that needs private data, just add more pointers or
			   add the data fields directly in this structure. */
} gpfpriv;


#define LIBGPF_PRIV(gpfpriv, data)	gpfpriv->data


#endif /* _GGI_EDEMO_INT_H */
