/*
 ******************************************************************************

 LIBGPF: ppm io target initialisation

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

#include "ppm_gpf.h"
#include <ggi/internal/gpf_internal.h>


static const gg_option optlist[] =
{
	{ "opmode", "frame" },
	{ "format", "P6" },
};

#define OPT_OPMODE	0
#define OPT_FORMAT	1

#define NUM_OPTS        (sizeof(optlist)/sizeof(gg_option))



static int GPFinit(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		   const char *args, va_list ap)
{
	gg_option options[NUM_OPTS];
	char str[GPF_MAXPARAM_LEN];
	enum ppm_opmode_t opmode;
	enum ppm_format_t format;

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

	fprintf(stderr, "%s:%s:%i: options[OPT_OPMODE].result (%s)\n",
		DEBUG_INFO, options[OPT_OPMODE].result);

	GPFDPRINT_TARGET("%s:%s:%i: io-ppm has args.\n",
			DEBUG_INFO);

	if (options[OPT_OPMODE].result) {
		GPFDPRINT_TARGET("io-ppm: opmode=\"%s\"\n",
				options[OPT_OPMODE].result);

		_gpfParseArgs(options[OPT_OPMODE].result, &ap, &str);

		opmode = OPMODE_FRAME;
		if (strncmp(str, "frame", 6) == 0) {
			opmode = OPMODE_FRAME;
		}	/* if */
		if (strncmp(str, "hline", 6) == 0) {
			opmode = OPMODE_HLINE;
		}	/* if */
		if (strncmp(str, "vline", 6) == 0) {
			opmode = OPMODE_VLINE;
		}	/* if */

		PPM_PRIV(opio)->opmode = opmode;
	}	/* if */


	if (options[OPT_FORMAT].result) {
		GPFDPRINT_TARGET("io-ppm: format=\"%s\"\n",
				options[OPT_FORMAT].result);

		_gpfParseArgs(options[OPT_FORMAT].result, &ap, &str);

		format = PPM_FORMAT_P6;
		if (strncmp(str, "P6", 3) == 0) {
			format = PPM_FORMAT_P6;
		}	/* if */

		if (strncmp(str, "P3", 3) == 0) {
			format = PPM_FORMAT_P3;
		}	/* if */

		PPM_PRIV(opio)->format = format;
	}	/* if */

	GPFDPRINT_TARGET("%s:%s:%i: leaving\n", DEBUG_INFO);

	return GGI_OK;
}	/* GPFinit */



static int GPFopen(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		   struct gpf_dlhandle *dlh, const char *args,
		   va_list ap, uint32 *dlret)
{
	int rc;
	struct ppmgpf_priv *priv;

	GPFDPRINT_LIBS("GPFopen(%p, %p, %s, %p, %p) called for ppm sublib\n",
		hnd, dlh, args ? args : "(NULL)", ap, dlret);

	LIBGPF_IO_PRIVATE(opio) = malloc(sizeof(struct ppmgpf_priv));
	if (LIBGPF_IO_PRIVATE(opio) == NULL) return GGI_ENOMEM;


	priv = PPM_PRIV(opio);

	memset(priv, 0, sizeof(struct ppmgpf_priv));
	priv->opmode = OPMODE_FRAME;

	rc = GPFinit(hnd, opio, args, ap);

	if (rc == GGI_OK) {
		opio->open = GPF_PPM_open;
		opio->close = GPF_PPM_close;

		opio->selectimage = GPF_PPM_selectimage;
		opio->getselectedimage = GPF_PPM_getselectedimage;
		opio->getnumimages = GPF_PPM_getnumimages;

		opio->startstream = GPF_PPM_startstream;
		opio->stopstream = GPF_PPM_stopstream;

		opio->donextstreamdatablock = GPF_PPM_donextstreamdatablock;
		opio->doio = GPF_PPM_doio;

		opio->pipe_query = GPF_PPM_pipe_query;
		opio->pipe_check = GPF_PPM_pipe_check;
	}	/* if */

	*dlret = (GPF_DL_OPIO);
	return rc;
}	/* GPFopen */


static int GPFclose(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		    struct gpf_dlhandle *dlh)
{
	GPFDPRINT_LIBS("GPFclose(%p, %p, %p) called for ppm sublib\n",
			hnd, opio, dlh);


	free(LIBGPF_IO_PRIVATE(opio));

	LIBGPF_IO_PRIVATE(opio) = NULL;

	return GGI_OK;
}	/* GPFclose */


int GPFdl_ppm(int func, void **funcptr)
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
}	/* GPFdl_ppm */


/* This should be included by exactly _one_ file in each sublib. */
#include <ggi/internal/ggidlinit.h>
