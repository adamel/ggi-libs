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
	int red_mask, green_mask, blue_mask, alpha_mask;

	struct rgbagpf_priv *priv;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RGBA_PRIV(handle);


	alpha_mask = 0x0;

	if (priv->colorformat_input & GPF_PIPE_DF_RGB_332) {
		red_mask = 0xE0;
		green_mask = 0x1C;
		blue_mask = 0x03;

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGB_555) {
		red_mask = 0x7C00;
		green_mask = 0x03E0;
		blue_mask = 0x001F;
		
	} else if (priv->colorformat_input & GPF_PIPE_DF_RGB_565) {
		red_mask = 0xF800;
		green_mask = 0x07E0;
		blue_mask = 0x001F;

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGB_888) {
		red_mask = 0xFF0000;
		green_mask = 0x00FF00;
		blue_mask = 0x0000FF;

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGBA_8888) {
		red_mask = 0xFF000000;
		green_mask = 0x00FF0000;
		blue_mask = 0x0000FF00;
		alpha_mask = 0x000000FF;

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGBA_AAA2) {
		red_mask = 0xFFC00000;
		green_mask = 0x003FF000;
		blue_mask = 0x00000FFC0;
		alpha_mask = 0x00000003;

	}	/* if */
	




#if 0
	if ((priv->colorformat_input & GPF_PIPE_DF_PALLETIZED)
	   != GPF_PIPE_DF_PALLETIZED)
	{
		color_truepriv *colpriv = priv->colorpriv;
		int redtot   = calc_total(red_mask);
		int greentot = calc_total(green_mask);
		int bluetot  = calc_total(blue_mask);

		colpriv->red_map     = redtot - 16;
		colpriv->red_unmap   = 16 - redtot;
		colpriv->red_mask    = red_mask;
		colpriv->red_nbits     = calc_nbits(priv->red_mask);
		colpriv->green_map   = greentot - 16;
		colpriv->green_unmap = 16 - greentot;
		colpriv->green_mask  = green_mask;
		colpriv->green_nbits   = calc_nbits(priv->green_mask);
		colpriv->blue_map    = bluetot - 16;
		colpriv->blue_unmap  = 16 - bluetot;
		colpriv->blue_mask   = blue_mask;
		colpriv->blue_nbits    = calc_nbits(priv->blue_mask);

	} else if (priv->colorformat_input & GPF_PIPE_DF_PALETTIZED) {
		color_palpriv *colpriv = priv->colorpriv;

		colpriv->numcols = 1 << GT_DEPTH(LIBGGI_GT(vis));
		/* prev_col doesn't need to be initialized */
		colpriv->prev_val = 0;

	} else if (GT_SCHEME(LIBGGI_GT(vis)) == GT_GREYSCALE) {
		color_greypriv *colpriv = priv->colorpriv;

		colpriv->shift = 24 - GT_DEPTH(LIBGGI_GT(vis));
	}	/* if */
#endif

}	/* do_setup_color_info */




int _gpfRGBA_conv_init(gpf_handle_t handle)
{
	struct rgbagpf_priv *priv;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RGBA_PRIV(handle);


	do_setup_color_info(handle);

	priv->doconversion = _gpfRGBA_conv_raw;

	return GGI_OK;
}	/* _gpfRGBA_conv_init */
