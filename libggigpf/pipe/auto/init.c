/*
 ******************************************************************************

 LIBGPF: auto pipe initialisation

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

#include "auto_gpf.h"
#include <ggi/internal/gpf_internal.h>



static int GPFopen(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		   struct gpf_dlhandle *dlh, const char *args,
		   va_list ap, uint32 *dlret)
{
	int rc;
	struct autogpf_priv *priv;

	GPFDPRINT_LIBS("GPFopen(%p, %p, %s, %p, %p) called for auto sublib\n",
		hnd, dlh, args ? args : "(NULL)", ap, dlret);

	LIBGPF_PIPE_PRIVATE(hnd) = malloc(sizeof(struct autogpf_priv));
	if (LIBGPF_PIPE_PRIVATE(hnd) == NULL) return GGI_ENOMEM;


	priv = AUTO_PRIV(hnd);

	memset(priv, 0, sizeof(struct autogpf_priv));

	if (rc == GGI_OK) {
		hnd->pipe->pipe_query = GPF_AUTO_io_query;
		hnd->pipe->pipe_check = GPF_AUTO_io_check;

		hnd->pipe->startstream = GPF_AUTO_startstream;
		hnd->pipe->stopstream = GPF_AUTO_stopstream;

		hnd->pipe->donextstreamdatablock = GPF_AUTO_donextstreamdatablock;
	}	/* if */

	*dlret = (GPF_DL_OPIO);
	return rc;
}	/* GPFopen */


static int GPFclose(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		    struct gpf_dlhandle *dlh)
{
	GPFDPRINT_LIBS("GPFclose(%p, %p, %p) called for auto sublib\n",
			hnd, opio, dlh);


	free(LIBGPF_PIPE_PRIVATE(hnd));

	LIBGPF_PIPE_PRIVATE(hnd) = NULL;

	return GGI_OK;
}	/* GPFclose */


int GPFdl_auto(int func, void **funcptr)
{
	switch (func) {
	case GGIFUNC_open:
		*funcptr = GPFopen;
		return GGI_OK;
	case GGIFUNC_exit:
		*funcptr = NULL;
		return GGI_OK;
	case GGIFUNC_close:
		*funcptr = GPFclose;
		return GGI_OK;
	default:
		*funcptr = NULL;
	}	/* switch */

	return GGI_ENOTFOUND;
}	/* GPFdl_auto */


/* This should be included by exactly _one_ file in each sublib. */
#include <ggi/internal/ggidlinit.h>
