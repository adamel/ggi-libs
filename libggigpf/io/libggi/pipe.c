/*
 ******************************************************************************

 LIBGPF: libggi io pipeline communication functions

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


void *GPF_LIBGGI_pipe_bufquery(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			size_t *size, int *flags)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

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
	size[0] = priv->mode.virt.x *
		  priv->mode.virt.y *
		  GT_ByPP(priv->mode.graphtype);

	return NULL;
}	/* GPF_LIBGGI_pipe_bufquery */


int GPF_LIBGGI_pipe_bufcheck(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			const void *buf, size_t size,
			int *flags)
{
	int rc = GGI_OK;
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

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
}	/* GPF_LIBGGI_pipe_bufcheck */



int GPF_LIBGGI_pipe_colorquery(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			int *colorflags,
			int input_colorflags, int output_colorflags)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);


	if (!(colorflags[0] & GPF_PIPE_DF_GIVEMEINFORMATION)) {
		return GGI_OK;
	}	/* if */


	switch (priv->colorquery_count) {
	case 0:
		switch (GT_SIZE(priv->mode.graphtype)) {
#if 0
		case 1:
			colorflags[0] = GPF_PIPE_DF_BW_1 | GPF_PIPE_DF_GRAY;
			break;
		case 2:
			colorflags[0] = GPF_PIPE_DF_BW_2 | GPF_PIPE_DF_GRAY;
			break;
		case 4:
			colorflags[0] = GPF_PIPE_DF_RGB_121 | GPF_PIPE_DF_GRAY;
			break;
#endif
		case 8:
			colorflags[0] = GPF_PIPE_DF_RGB_332;
			break;
		case 15:
			colorflags[0] = GPF_PIPE_DF_RGB_555;
			break;
		case 16:
			colorflags[0] = GPF_PIPE_DF_RGB_565;
			break;
		case 24:
			colorflags[0] = GPF_PIPE_DF_RGB_888;
			break;
		case 32:
			colorflags[0] = GPF_PIPE_DF_RGBA_8888;
			break;
		}	/* switch */
		priv->colorflags = colorflags[0];
		priv->colorquery_count++;
		break;

	case 1:
		colorflags[0] = GPF_PIPE_DF_RGBA_FFFF | GPF_PIPE_DF_ARRAY;
		priv->colorflags = colorflags[0];
		priv->colorquery_count++;
		break;

	case 2:
		switch (GT_SIZE(priv->mode.graphtype)) {
#if 0
		case 1:
			colorflags[0] = GPF_PIPE_DF_BW_1 | GPF_PIPE_DF_GRAY;
			break;
		case 2:
			colorflags[0] = GPF_PIPE_DF_BW_2 | GPF_PIPE_DF_GRAY;
			break;
		case 4:
			colorflags[0] = GPF_PIPE_DF_RGB_121 | GPF_PIPE_DF_GRAY;
			break;
#endif
		case 8:
			colorflags[0] = GPF_PIPE_DF_RGB_332;
			break;
		case 15:
			colorflags[0] = GPF_PIPE_DF_RGB_555;
			break;
		case 16:
			colorflags[0] = GPF_PIPE_DF_RGB_565;
			break;
		case 24:
			colorflags[0] = GPF_PIPE_DF_RGB_888;
			break;
		case 32:
			colorflags[0] = GPF_PIPE_DF_RGBA_8888;
			break;
		}	/* switch */
		colorflags[0] |= GPF_PIPE_DF_RAW;
		priv->colorflags = colorflags[0];
		priv->colorquery_count++;
		break;

	default:
		colorflags[0] = GPF_PIPE_DF_RAW | GPF_PIPE_DF_RGBA_FFFF | GPF_PIPE_DF_ARRAY
			| GPF_PIPE_DF_NOMOREALTERNATIVES;
		priv->colorflags = colorflags[0];
		break;
	}	/* switch */

	if ((GT_SCHEME(priv->mode.graphtype) == GT_PALETTE)
	   || (GT_SCHEME(priv->mode.graphtype) == GT_STATIC_PALETTE))
	{
		colorflags[0] |= GPF_PIPE_DF_PALETTIZED;
		priv->colorflags = colorflags[0];
	}	/* if */

	return GGI_OK;
}	/* GPF_LIBGGI_pipe_colorquery */
