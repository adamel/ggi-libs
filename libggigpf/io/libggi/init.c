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


static const gg_option optlist[] =
{
	{ "vis", "%p" },
};

#define OPT_VIS		0

#define NUM_OPTS        (sizeof(optlist)/sizeof(gg_option))



static int GPFinit(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		   const char *args, va_list ap)
{
	gg_option options[NUM_OPTS];
	ggi_visual_t vis = NULL;

	GPFDPRINT_TARGET("%s:%s:%i: entered\n", DEBUG_INFO);
	fprintf(stderr, "%s:%s:%i: args (%s)\n", DEBUG_INFO, args);


	if (!args) {
		/* there are no arguments given */
		return GGI_OK;
	}	/* if */

	memcpy(options, optlist, sizeof(options));
	args = ggParseOptions(args, options, NUM_OPTS);
	if (args == NULL) {
		fprintf(stderr, "io-libggi: error in arguments.\n");
		return GGI_EARGINVAL;
	}	/* if */

	fprintf(stderr, "%s:%s:%i: options[OPT_VIS].result (%s)\n",
		DEBUG_INFO, options[OPT_VIS].result);

	GPFDPRINT_TARGET("%s:%s:%i: io-libggi has args.\n",
			DEBUG_INFO);

	if (options[OPT_VIS].result) {
		GPFDPRINT_TARGET("io-libggi: vis=\"%s\"\n",
				options[OPT_VIS].result);

		_gpfParseArgs(options[OPT_VIS].result, &ap, &vis);
	}	/* if */

	LIBGGI_PRIV(opio)->vis = vis;

	fprintf(stderr, "%s:%s:%i: visual (%p)\n", DEBUG_INFO, vis);

	GPFDPRINT_TARGET("%s:%s:%i: leaving\n", DEBUG_INFO);

	return GGI_OK;
}	/* GPFinit */



static int GPFopen(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		   struct gpf_dlhandle *dlh, const char *args,
		   va_list ap, uint32 *dlret)
{
	int rc;
	GPFDPRINT_LIBS("GPFopen(%p, %p, %s, %p, %p) called for libggi sublib\n",
		hnd, dlh, args ? args : "(NULL)", ap, dlret);

	LIBGPF_IO_PRIVATE(opio) = malloc(sizeof(struct libggigpf_priv));
	if (LIBGPF_IO_PRIVATE(opio) == NULL) return GGI_ENOMEM;


	rc = GPFinit(hnd, opio, args, ap);	

	opio->open = GPF_LIBGGI_open;
	opio->close = GPF_LIBGGI_close;

	opio->selectimage = GPF_LIBGGI_selectimage;
	opio->getselectedimage = GPF_LIBGGI_getselectedimage;
	opio->getnumimages = GPF_LIBGGI_getnumimages;

	opio->startstream = GPF_LIBGGI_startstream;
	opio->stopstream = GPF_LIBGGI_stopstream;

	opio->donextstreamdatablock = GPF_LIBGGI_donextstreamdatablock;
	opio->init = GPF_LIBGGI_init;


	*dlret = (GPF_DL_OPIO);
	return rc;
}	/* GPFopen */


static int GPFclose(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		    struct gpf_dlhandle *dlh)
{
	GPFDPRINT_LIBS("GPFclose(%p, %p, %p) called for libggi sublib\n",
			hnd, opio, dlh);


	free(LIBGPF_IO_PRIVATE(opio));

	LIBGPF_IO_PRIVATE(opio) = NULL;

	return GGI_OK;
}	/* GPFclose */


int GPFdl_libggi(int func, void **funcptr)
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
}	/* GPFdl_libggi */


/* This should be included by exactly _one_ file in each sublib. */
#include <ggi/internal/ggidlinit.h>
