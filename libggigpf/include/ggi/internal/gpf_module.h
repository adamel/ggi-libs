/*
   ******************************************************************************

   LIBGPF: Module handling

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


#ifndef __GPF_INTERNAL_MODULE_H
#define __GPF_INTERNAL_MODULE_H


#include <ggi/internal/gpf.h>
#include <ggi/internal/dl.h>


/* Every module instance creates such a control structure through which it
 * is referenced.
 */
struct _gpf_module_t {
	/* Make sure, that the private-pointer
	 * is _always_ the first 4 bytes to avoid segfaults, when plugins
	 * are used...
	 */
	void *priv;

	struct _gpf_dlhandle *hand;
};



#define GPF_MOD_PRIV(mod)	mod->priv


#define GPF_DLOPEN_SYM		"GPFopen"
#define GPF_DLCLOSE_SYM		"GPFclose"


#define GPF_DLTYPE_NORMAL	0x01
#define GPF_DLTYPE_WRAPPER	0x02
#define GPF_DLTYPE_GLOBAL	0x04	/* Resolve library's exported symbols */


typedef struct _gpf_module_t *(*gpffunc_open) (ggi_visual_t vis,
			const char *args, void *argptr, uint32 *dlret);
typedef int (*gpffunc_close) (struct _gpf_module_t *mod);


__BEGIN_DECLS

/* instantiate a module */
struct _gpf_module_t *_gpfLoadModule(ggi_visual_t vis, const char *modname,
				const char *args, void *argptr);

/* close a module */
int _gpfCloseModule(struct _gpf_module_t *mod);

__END_DECLS

#endif                          /* __3DTK_INTERNAL_MODULE_H */
