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


#include <ggi/internal/gpf.h>
#include <ggi/internal/dl.h>
#include <ggi/internal/module.h>
#include <ggi/gg.h>


/* Instantiate a module of the class what_kind. Returns a modp (handle) for
 * the newly created module on success.
 */
struct _gpf_module_t *_gpfLoadModule(ggi_visual_t vis, const char *modname,
				const char *args, void *argptr)
{
	struct _gpf_dlhandle *dlh;
	struct _gpf_module_t *mod;
	gpffunc_open open;
	int err;
	uint32 dlret = 0;

        LIB_ASSERT(modname != NULL);

	err = _gpfLoadDL(modname, GPF_DLTYPE_NORMAL, &dlh);
	GPFDPRINT_LIBS("_gpfLoadDL returned %d (%p)\n", err, dlh);
	if (err) return NULL;

	LIB_ASSERT(dlh->init != NULL);
	open = dlh->open;

	mod = (struct _gpf_module_t *)open(vis, args, argptr, &dlret);
	GPFDPRINT_LIBS("%p = dlh->open(%p, \"%s\", %p, %d) - %s\n",
			mod, vis, args ? args : "(null)", argptr, dlret,
			modname);
	if (mod == NULL) {
		fprintf(stderr, "_gpfLoadModule: opening %s failed\n", modname);
		return NULL;
	}	/* if */
	LIB_ASSERT(dlh != NULL);
	mod->hand = dlh;
	LIB_ASSERT(mod->hand != NULL);

	LIB_ASSERT(mod != NULL);
	return mod;

}	/* _gpfLoadModule */


/* Close a module */
int _gpfCloseModule(struct _gpf_module_t *mod)
{
	struct _gpf_dlhandle *hand;
	gpffunc_close close;

	int err;

	LIB_ASSERT(mod != NULL);
	if (!mod) {
		goto err0;
	}	/* if */

	LIB_ASSERT(mod->hand != NULL);
	if (!mod->hand) {
		goto err0;
	}	/* if */

	LIB_ASSERT(mod->hand);
	hand = mod->hand;
	LIB_ASSERT(hand->close);
	close = hand->close;

	err = (int) close(mod);
	if (err) {
		fprintf(stderr, "_gpfCloseModule: closing of a module failed!\n");
		goto err0;
	}	/* if */
	err = _gpfCloseDL(hand);
	return err;

err0:
	return 1;
}	/* _gpfCloseModule */
