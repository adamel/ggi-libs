/*
 ******************************************************************************

 LIBGPF: rgba pipe initialisation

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

#include "rgba_gpf.h"
#include <ggi/internal/gpf_internal.h>


static const gg_option optlist[] =
{
	{ "pf_input", "" },
	{ "pf_output", "" },
};

#define OPT_PFINPUT	0
#define OPT_PFOUTPUT	1

#define NUM_OPTS        (sizeof(optlist)/sizeof(gg_option))



static int GPFinit(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		const char *args, va_list ap)
{
	gg_option options[NUM_OPTS];

	struct gpf_pixelformat_t *pf_input = NULL;
	struct gpf_pixelformat_t *pf_output = NULL;


	GPFDPRINT_PIPE("%s:%s:%i: entered - args (%s)\n", DEBUG_INFO, args);


	if (!args && !*args) {
		/* there are no arguments given */
		return GGI_EARGINVAL;
	}	/* if */

	memcpy(options, optlist, sizeof(options));
	args = ggParseOptions(args, options, NUM_OPTS);
	if (args == NULL) {
		fprintf(stderr, "pipe-rgba: error in arguments.\n");
		return GGI_EARGINVAL;
	}	/* if */

	GPFDPRINT_PIPE("%s:%s:%i: pipe-rgba has args.\n",
			DEBUG_INFO);

	GPFDPRINT_PIPE("%s:%s:%i: options[OPT_PFINPUT].result (%s)\n",
		DEBUG_INFO, options[OPT_PFINPUT].result);
	GPFDPRINT_PIPE("%s:%s:%i: options[OPT_PFOUTPUT].result (%s)\n",
		DEBUG_INFO, options[OPT_PFOUTPUT].result);


	if (options[OPT_PFINPUT].result) {
		GPFDPRINT_PIPE("pipe-rgba: pf_input=\"%s\"\n",
				options[OPT_PFINPUT].result);

		_gpfParseArgs(options[OPT_PFINPUT].result, &ap, &pf_input);

		memcpy(&(RGBA_PRIV(hnd)->pf_input), pf_input,
			sizeof(struct gpf_pixelformat_t));
	}	/* if */

	if (options[OPT_PFOUTPUT].result) {
		GPFDPRINT_PIPE("pipe-rgba: pf_output=\"%s\"\n",
				options[OPT_PFOUTPUT].result);

		_gpfParseArgs(options[OPT_PFOUTPUT].result, &ap, &pf_output);

		memcpy(&(RGBA_PRIV(hnd)->pf_output), pf_output,
			sizeof(struct gpf_pixelformat_t));
	}	/* if */

	GPFDPRINT_PIPE("%s:%s:%i:  pixelformat (pf_input: %p, pf_output: %p)\n",
		DEBUG_INFO, pf_input, pf_output);

	GPFDPRINT_PIPE("%s:%s:%i:  flags (pf_input: %X, pf_output: %X)\n",
		DEBUG_INFO, pf_input->flags, pf_output->flags);

	if ((pf_input == NULL) || (pf_output == NULL)) {
		return GGI_EARGINVAL;
	}	/* if */


	GPFDPRINT_PIPE("%s:%s:%i: leaving\n", DEBUG_INFO);

	return GGI_OK;
}	/* GPFinit */



static int GPFopen(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		   struct gpf_dlhandle *dlh, const char *args,
		   va_list ap, uint32 *dlret)
{
	int rc;
	struct rgbagpf_priv *priv;

	GPFDPRINT_LIBS("GPFopen(%p, %p, %s, %p, %p) called for rgba sublib\n",
		hnd, dlh, args ? args : "(NULL)", ap, dlret);

	LIBGPF_PIPE_PRIVATE(hnd) = malloc(sizeof(struct rgbagpf_priv));
	if (LIBGPF_PIPE_PRIVATE(hnd) == NULL) return GGI_ENOMEM;


	priv = RGBA_PRIV(hnd);

	memset(priv, 0, sizeof(struct rgbagpf_priv));


	rc = GPFinit(hnd, opio, args, ap);
	if (rc != GGI_OK) goto exit;

	rc = _gpfRGBA_do_setup_color_info(hnd);
	if (rc != GGI_OK) goto exit;


	hnd->pipe->transfernextstreamblock = GPF_RGBA_transfernextstreamblock;

exit:
	*dlret = (GPF_DL_OPPIPE);
	return rc;
}	/* GPFopen */


static int GPFclose(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		    struct gpf_dlhandle *dlh)
{
	GPFDPRINT_LIBS("GPFclose(%p, %p, %p) called for rgba sublib\n",
			hnd, opio, dlh);


	if (RGBA_PRIV(hnd)->buf_conv) free(RGBA_PRIV(hnd)->buf_conv);
	free(LIBGPF_PIPE_PRIVATE(hnd));

	LIBGPF_PIPE_PRIVATE(hnd) = NULL;

	return GGI_OK;
}	/* GPFclose */


int GPFdl_rgba(int func, void **funcptr)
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
}	/* GPFdl_rgba */


/* This should be included by exactly _one_ file in each sublib. */
#include <ggi/internal/ggidlinit.h>
