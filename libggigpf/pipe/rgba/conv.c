/*
 ******************************************************************************

 LIBGPF: rgba io pipe functions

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


enum conv_func_t {

	RGBA_332 =	1,
	RGBA_555 =	2,
	RGBA_565 =	3,
	RGBA_888 =	4,
	RGBA_8888 = 	5,
	RGBA_AAA2 = 	6,
	RGBA_FFF =	7,
	RGBA_FFFF =	8,
};



static int _gpfRGBA_conv_raw(gpf_handle_t handle,
	void *buf_input, void *buf_output,
	size_t buf_size)
{
	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);

	/* used to do raw data transfer, which is possible,
	 * when input and output uses the same colorformat.
	 */

	return GGI_OK;
}	/* _gpfRGBA_conv_raw */







static int calc_total(ggi_pixel mask)
{
	int total;

	for (total=0; mask != 0; mask >>= 1, total++) {
	}	/* for */

	return total;
}	/* calc_total */


static int calc_nbits(ggi_pixel mask)
{
	int nbits;

	while (!(mask & 0x0001)) mask >>= 1;

	for (nbits=0; mask != 0; mask >>= 1, nbits++) {
	}	/* for */

	return nbits;
}	/* calc_nbits */



static void do_setup_color_info(gpf_handle_t handle)
{
	struct rgbagpf_priv *priv;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RGBA_PRIV(handle);

#if 0
	if ((priv->colorformat_input & GPF_PIPE_DF_PALLETIZED)
	   != GPF_PIPE_DF_PALLETIZED)
	{
		color_truepriv *priv = vis->colorpriv;
		int redtot   = calc_total(LIBGGI_PIXFMT(vis)->red_mask);
		int greentot = calc_total(LIBGGI_PIXFMT(vis)->green_mask);
		int bluetot  = calc_total(LIBGGI_PIXFMT(vis)->blue_mask);

		priv->red_map     = redtot - 16;
		priv->red_unmap   = 16 - redtot;
		priv->red_mask    = LIBGGI_PIXFMT(vis)->red_mask;
		priv->red_nbits     = calc_nbits(priv->red_mask);
		priv->green_map   = greentot - 16;
		priv->green_unmap = 16 - greentot;
		priv->green_mask  = LIBGGI_PIXFMT(vis)->green_mask;
		priv->green_nbits   = calc_nbits(priv->green_mask);
		priv->blue_map    = bluetot - 16;
		priv->blue_unmap  = 16 - bluetot;
		priv->blue_mask   = LIBGGI_PIXFMT(vis)->blue_mask;
		priv->blue_nbits    = calc_nbits(priv->blue_mask);
	} else if (priv->colorformat_input & GPF_PIPE_DF_PALETTIZED) {
		color_palpriv *priv = vis->colorpriv;

		priv->numcols = 1 << GT_DEPTH(LIBGGI_GT(vis));
		/* prev_col doesn't need to be initialized */
		priv->prev_val = 0;
	} else if (GT_SCHEME(LIBGGI_GT(vis)) == GT_GREYSCALE) {
		color_greypriv *priv = vis->colorpriv;

		priv->shift = 24 - GT_DEPTH(LIBGGI_GT(vis));
	}	/* if */
#endif

}	/* do_setup_color_info */




int _gpfRGBA_conv_init(gpf_handle_t handle)
{
	struct rgbagpf_priv *priv;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RGBA_PRIV(handle);


	do_setup_color_info(handle);

	if (priv->colorformat_input & GPF_PIPE_DF_RGB_332) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGB_555) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGB_565) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGB_888) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGBA_8888) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGBA_AAA2) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGB_FFF) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGBA_FFFF) {

	}	/* if */
	

	priv->doconversion = _gpfRGBA_conv_raw;

	return GGI_OK;
}	/* _gpfRGBA_conv_init */
