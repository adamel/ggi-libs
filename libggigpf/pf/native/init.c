/*
   ******************************************************************************

   LIBGPF: native file format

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

#include <stdio.h>
#include <ggi/internal/gpf.h>
#include <ggi/internal/module.h>


struct _gpf_module_t *GPFopen(ggi_visual_t vis,
			const char *args, void *argptr, uint32 *dlret)
{
	struct _gpf_module_t *modinfo;

	modinfo = malloc(sizeof(struct _gpf_module_t));
	LIB_ASSERT(modinfo != NULL);

#if 0
	priv = malloc(sizeof(struct stars_priv_t));
	LIB_ASSERT(priv != NULL);
	modinfo->priv = priv;
#endif

        LIB_ASSERT(modinfo != NULL);
	*dlret = GPF_DLTYPE_NORMAL;
	return modinfo;
}


int GPFclose(struct _gpf_module_t *mod)
{
	LIB_ASSERT(mod != NULL);

#if 0
	free(mod->priv);
#endif
	free(mod);
	mod = NULL;

	return 0;
}

/* This should be included by exactly _one_ file in each sublib. */
#include <ggi/internal/ggidlinit.h>
