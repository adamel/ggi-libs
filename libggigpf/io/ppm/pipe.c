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
	size[0] = priv->width * priv->height * priv->bypp;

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
			struct gpf_pixelformat_t *pf,
			const struct gpf_pixelformat_t *pf_input,
			const struct gpf_pixelformat_t *pf_output)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);


	if (!(pf[0].flags & GPF_PIPE_DF_GIVEMEINFORMATION)) {
		return GGI_OK;
	}	/* if */


	memset(pf, 0, sizeof(struct gpf_pixelformat_t));

	pf[0].cf = GPF_CF_RGBA;
	pf[0].type.rgba.red_shift = 0;
	pf[0].type.rgba.green_shift = 0;
	pf[0].type.rgba.blue_shift = 0;
	pf[0].type.rgba.alpha_mask = 0x0000;
	pf[0].type.rgba.alpha_shift = 0;

	switch (priv->colorquery_count) {
	case 0:
		switch (priv->bypp) {
		case 1:
			/* RGB foramt: r8g8b8
			 *
			 * we can always provide RGB_888, because we can
			 * scale the colors down, if necessary
			 */
			pf[0].flags = 0;

			pf[0].depth = 24;
			pf[0].size = 24;

			pf[0].type.rgba.red_mask = 0xFF0000;
			pf[0].type.rgba.green_mask = 0x00FF00;
			pf[0].type.rgba.blue_mask = 0x0000FF;

			memcpy(&priv->pf, pf, sizeof(struct gpf_pixelformat_t));
			priv->doconv = 0;
			priv->colorquery_count++;
			break;

		case 2:
			/* RGB format: r16g16b16
			 *
			 * we can always provide RGB_FFF, because we can
			 * scale the colors up, if necessary
			 */
			pf[0].flags = 0;

			pf[0].depth = sizeof(ggi_color);
			pf[0].size = sizeof(ggi_color);

			pf[0].type.rgba.red_mask = 0xFFFF;
			pf[0].type.rgba.green_mask = 0xFFFF;
			pf[0].type.rgba.blue_mask = 0xFFFF;

			memcpy(&priv->pf, pf, sizeof(struct gpf_pixelformat_t));
			priv->doconv = 1;
			priv->colorquery_count++;
			break;

		}	/* switch */
		break;

	case 1:

		switch (priv->bypp) {
		case 1:
			/* RGB format: r16g16b16
			 *
			 * we can always provide RGB_FFF, because we can
			 * scale the colors up, if necessary
			 */
			pf[0].flags = 0;

			pf[0].depth = sizeof(ggi_color);
			pf[0].size = sizeof(ggi_color);

			pf[0].type.rgba.red_mask = 0xFFFF;
			pf[0].type.rgba.green_mask = 0xFFFF;
			pf[0].type.rgba.blue_mask = 0xFFFF;

			memcpy(&priv->pf, pf, sizeof(struct gpf_pixelformat_t));
			priv->doconv = 1;
			priv->colorquery_count++;
			break;

		case 2:
			/* RGB foramt: r8g8b8
			 *
			 * we can always provide RGB_888, because we can
			 * scale the colors down, if necessary
			 */
			pf[0].flags = 0;

			pf[0].depth = 24;
			pf[0].size = 24;

			pf[0].type.rgba.red_mask = 0xFF0000;
			pf[0].type.rgba.green_mask = 0x00FF00;
			pf[0].type.rgba.blue_mask = 0x0000FF;

			memcpy(&priv->pf, pf, sizeof(struct gpf_pixelformat_t));
			priv->doconv = 0;
			priv->colorquery_count++;
			break;

		}	/* switch */
		break;

	case 2:
		/* RAW format with extra information:
		 * RGB format r8g8b8
		 */

		pf[0].flags = GPF_PIPE_DF_RAW;

		pf[0].depth = 24;
		pf[0].size = 24;

		pf[0].type.rgba.red_mask = 0xFF0000;
		pf[0].type.rgba.green_mask = 0x00FF00;
		pf[0].type.rgba.blue_mask = 0x0000FF;

		memcpy(&priv->pf, pf, sizeof(struct gpf_pixelformat_t));
		priv->doconv = 1;
		priv->colorquery_count++;
		break;

	default:
		/* RAW format with extra information:
		 * RGB format r16g16b16
		 */

		pf[0].flags = GPF_PIPE_DF_RAW
			| GPF_PIPE_DF_NOMOREALTERNATIVES;

		pf[0].depth = sizeof(ggi_color);
		pf[0].size = sizeof(ggi_color);

		pf[0].type.rgba.red_mask = 0xFFFF;
		pf[0].type.rgba.green_mask = 0xFFFF;
		pf[0].type.rgba.blue_mask = 0xFFFF;

		memcpy(&priv->pf, pf, sizeof(struct gpf_pixelformat_t));
		priv->doconv = 1;
		break;
	}	/* switch */

	return GGI_OK;
}	/* GPF_PPM_pipe_colorquery */
