/*
 ******************************************************************************

 LIBGPF: libggi io target initialisation

 Copyright (C) 2001 Christoph Egger     [Christoph_Egger@t-online.de]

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

#include "libggi_gpf.h"


static int GPFopen(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		   struct gpf_dlhandle *dlh, const char *args,
		   void *argptr, uint32 *dlret)
{
	GPFDPRINT_LIBS("GPFopen(%p, %p, %s, %p, %p) called for libggi sublib\n",
		hnd, dlh, args ? args : "(NULL)", argptr, dlret);

	LIBGPF_IO_PRIVATE(opio) = malloc(sizeof(struct libggigpf_priv));
	if (LIBGPF_IO_PRIVATE(opio) == NULL) return GGI_ENOMEM;


	opio->open = GPF_LIBGGI_open;
	opio->close = GPF_LIBGGI_close;

	opio->selectimage = GPF_LIBGGI_selectimage;
	opio->getselectedimage = GPF_LIBGGI_getselectedimage;
	opio->getnumimages = GPF_LIBGGI_getnumimages;

	opio->startstream = GPF_LIBGGI_startstream;
	opio->stopstream = GPF_LIBGGI_stopstream;

	opio->donextstreamdatablock = GPF_LIBGGI_donextstreamdatablock;


	*dlret = (GPF_DL_OPIO);
	return 0;
}	/* GPFopen */


static int GPFclose(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		    struct gpf_dlhandle *dlh)
{
	GPFDPRINT_LIBS("GPFclose(%p, %p, %p) called for libggi sublib\n",
			hnd, opio, dlh);


	free(LIBGPF_IO_PRIVATE(opio));

	LIBGPF_IO_PRIVATE(opio) = NULL;

	return 0;
}	/* GPFclose */


int GPFdl_libggi(int func, void **funcptr)
{
	switch (func) {
	case GGIFUNC_open:
		*funcptr = GPFopen;
		return 0;
	case GGIFUNC_exit:
		*funcptr = NULL;
		return 0;
	case GGIFUNC_close:
		*funcptr = GPFclose;
		return 0;
	default:
		*funcptr = NULL;
	}	/* switch */

	return GGI_ENOTFOUND;
}	/* GPFdl_libggi */


/* This should be included by exactly _one_ file in each sublib. */
#include <ggi/internal/ggidlinit.h>
