/*
 ******************************************************************************

 LIBGPF: ppm io pipeline communication functions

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


void *GPF_PPM_pipe_bufquery(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			size_t *size, int *flags)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);

	LIB_ASSERT(priv->buf == NULL);
	LIB_ASSERT(priv->bufsize == 0);


	/* We can use any kind of buffer. So we
	 * wanna have an external buffer, so
	 * that the input target has a chance to
	 * optimize data-transfer.
	 */
	flags[0] = (GPF_PIPE_BUFADDR_EXTERN |
			GPF_PIPE_BUFSIZE_MAYSMALLER |
			GPF_PIPE_BUFSIZE_MAYBIGGER);

	/* But we tell them, which size we wanna have for
	 * optimal speed.
	 */
	size[0] = priv->width * priv->height *
		  ((priv->bitdepth + 7) / 8);

	return NULL;
}	/* GPF_PPM_pipe_bufquery */


int GPF_PPM_pipe_bufcheck(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			const void *buf, size_t size,
			int *flags)
{
	int rc = GGI_OK;
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);

	/* We accept any buffer-alignment,
	 * so we only check the size.
	 */
	if (size <= 0) {
		/* obviously too less memory, so fail
		 */
		rc = GGI_ENOTALLOC;
		flags[0] = GPF_PIPE_BUFSIZE_TOOSMALL;
	}	/* if */

	return rc;
}	/* GPF_PPM_pipe_bufcheck */


int GPF_PPM_pipe_colorquery(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			int *colorflags,
			int input_colorflags,
			int output_colorflags)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);


	if (!(colorflags[0] & GPF_PIPE_DF_GIVEMEINFORMATION)) {
		return GGI_OK;
	}	/* if */

	switch (priv->colorquery_count) {
	case 0:
		/* we can always provide RGB_888, because we can
		 * scale the colors down, if necessary
		 */
		colorflags[0] = GPF_PIPE_DF_RGB_888;
		priv->colorflags = colorflags[0];
		priv->colorquery_count++;
		break;

	case 1:
		/* we can always provide RGB_FFF, because we can
		 * scale the colors up, if necessary
		 */
		colorflags[0] = GPF_PIPE_DF_RGB_FFF | GPF_PIPE_DF_ARRAY;
		priv->colorflags = colorflags[0];
		priv->colorquery_count++;
		break;

	case 2:
		colorflags[0] = GPF_PIPE_DF_RAW | GPF_PIPE_DF_RGB_888;
		priv->colorflags = colorflags[0];
		priv->colorquery_count++;
		break;

	default:
		colorflags[0] = GPF_PIPE_DF_RAW | GPF_PIPE_DF_RGB_FFF
			| GPF_PIPE_DF_ARRAY
			| GPF_PIPE_DF_NOMOREALTERNATIVES;
		priv->colorflags = colorflags[0];
		break;
	}	/* switch */

	return GGI_OK;
}	/* GPF_PPM_pipe_colorquery */
