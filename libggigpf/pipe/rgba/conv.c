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


#define DOSHIFT(val, shift)	\
	(((shift) >= 0) ? (val) << (shift) : (val) >> -(shift))


static int _gpfRGBA_conv_raw(gpf_handle_t handle,
			void *buf_input, void *buf_output,
			size_t buf_size)
{
	GPFDPRINT_PIPE("%s:%s:%i: called - do nothing\n", DEBUG_INFO);

	/* used to do raw data transfer, which is possible,
	 * when input and output uses the same colorformat.
	 */

	if (buf_input != buf_output) {
		memcpy(buf_output, buf_input, buf_size);
	}	/* if */

	return GGI_OK;
}	/* _gpfRGBA_conv_raw */


static int _gpfRGBA_conv_rgba2rgba(gpf_handle_t handle,
			void *buf_input, void *buf_output,
			size_t buf_size)
{
	struct rgbagpf_priv *priv;

	priv = RGBA_PRIV(handle);

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);


	if (buf_input != buf_output) {
		memcpy(buf_output, buf_input, buf_size);
	}	/* if */

	return GGI_OK;
}	/* _gpfRGBA_conv_rgba2rgba */





ggi_pixel GPF_color_TRUE_mapcolor(gpf_handle_t handle, gpf_color *col)
{
	ggi_pixel ret;
	color_truepriv *priv = COLOR_TRUEPRIV(handle);

	GPFDPRINT_PIPE("TRUE_mapcolor(%p, {r=0x%x, g=0x%x, b=0x%x}) called\n",
			handle, col->type.rgba.r, col->type.rgba.g, col->type.rgba.b);

	ret =   (DOSHIFT(col->type.rgba.r, priv->red_map) &
                 priv->red_mask) |
                (DOSHIFT(col->type.rgba.g, priv->green_map) &
                 priv->green_mask) |
                (DOSHIFT(col->type.rgba.b, priv->blue_map) &
                 priv->blue_mask);

	GPFDPRINT_PIPE("TRUE_mapcolor returning 0x%X\n", ret);

	return ret;
}	/* GPF_color_TRUE_mapcolor */


ggi_pixel GPF_color_GREY_mapcolor(gpf_handle_t handle, gpf_color *col)
{
	ggi_pixel ret;

	GPFDPRINT_CORE("GREY_mapcolor(%p, {r=0x%x, g=0x%x, b=0x%x}) called\n",
			handle, col->type.rgba.r, col->type.rgba.g, col->type.rgba.b);

	/* NB: This formula is not very good... */
	ret = (col->type.rgba.r*82 + col->type.rgba.g*124 + col->type.rgba.b*50)
		>> COLOR_GREYPRIV(handle)->shift;

	GPFDPRINT_PIPE("GREY_mapcolor returning 0x%x\n", ret);

	return ret;
}	/* GPF_color_GREY_mapcolor */

/* ---------------------------------------------------------------------- */

int GPF_color_TRUE_unmappixel_gte8(gpf_handle_t handle, ggi_pixel pixel,
					gpf_color *col)
{
	color_truepriv *priv = COLOR_TRUEPRIV(handle);

	col->type.rgba.r = DOSHIFT(pixel & priv->red_mask,
			priv->red_unmap);
	col->type.rgba.r |= col->type.rgba.r >> priv->red_nbits;
	col->type.rgba.g = DOSHIFT(pixel & priv->green_mask,
			priv->green_unmap);
	col->type.rgba.g |= col->type.rgba.g >> priv->green_nbits;
	col->type.rgba.b = DOSHIFT(pixel & priv->blue_mask,
			priv->blue_unmap);
	col->type.rgba.b |= col->type.rgba.b >> priv->blue_nbits;

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte8 */


int GPF_color_TRUE_unmappixel_gte4(gpf_handle_t handle, ggi_pixel pixel,
					gpf_color *col)
{
	color_truepriv *priv = COLOR_TRUEPRIV(handle);

	col->type.rgba.r = DOSHIFT(pixel & priv->red_mask,
			priv->red_unmap);
	col->type.rgba.r |= col->type.rgba.r >> priv->red_nbits;
	col->type.rgba.r |= col->type.rgba.r >> (priv->red_nbits << 1);
	col->type.rgba.g = DOSHIFT(pixel & priv->green_mask,
			priv->green_unmap);
	col->type.rgba.g |= col->type.rgba.g >> priv->green_nbits;
	col->type.rgba.g |= col->type.rgba.g >> (priv->green_nbits << 1);
	col->type.rgba.b = DOSHIFT(pixel & priv->blue_mask,
			priv->blue_unmap);
	col->type.rgba.b |= col->type.rgba.b >> priv->blue_nbits;
	col->type.rgba.b |= col->type.rgba.b >> (priv->blue_nbits << 1);

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte4 */


int GPF_color_TRUE_unmappixel_gte2(gpf_handle_t handle, ggi_pixel pixel,
					gpf_color *col)
{
	color_truepriv *priv = COLOR_TRUEPRIV(handle);

	col->type.rgba.r = DOSHIFT(pixel & priv->red_mask,
			priv->red_unmap);
	col->type.rgba.r |= col->type.rgba.r >> priv->red_nbits;
	col->type.rgba.r |= col->type.rgba.r >> (priv->red_nbits << 1);
	col->type.rgba.r |= col->type.rgba.r >> (priv->red_nbits << 2);
	col->type.rgba.g = DOSHIFT(pixel & priv->green_mask,
			priv->green_unmap);
	col->type.rgba.g |= col->type.rgba.g >> priv->green_nbits;
	col->type.rgba.g |= col->type.rgba.g >> (priv->green_nbits << 1);
	col->type.rgba.g |= col->type.rgba.g >> (priv->green_nbits << 2);
	col->type.rgba.b = DOSHIFT(pixel & priv->blue_mask,
			priv->blue_unmap);
	col->type.rgba.b |= col->type.rgba.b >> priv->blue_nbits;
	col->type.rgba.b |= col->type.rgba.b >> (priv->blue_nbits << 1);
	col->type.rgba.b |= col->type.rgba.b >> (priv->blue_nbits << 2);

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte2 */


/* For the rare but extremely painful cases. */
int GPF_color_TRUE_unmappixel_gte1(gpf_handle_t handle, ggi_pixel pixel,
					gpf_color *col)
{
	color_truepriv *priv = COLOR_TRUEPRIV(handle);

	if (priv->red_nbits != 1) {
		col->type.rgba.r = DOSHIFT(pixel & priv->red_mask,
				priv->red_unmap);
		col->type.rgba.r |= col->type.rgba.r >> priv->red_nbits;
		col->type.rgba.r |= col->type.rgba.r >> (priv->red_nbits << 1);
		col->type.rgba.r |= col->type.rgba.r >> (priv->red_nbits << 2);
	} else col->type.rgba.r = (pixel & priv->red_mask) ? 0xffff : 0x0000;

	if (priv->green_nbits != 1) {
		col->type.rgba.g = DOSHIFT(pixel & priv->green_mask,
				priv->green_unmap);
		col->type.rgba.g |= col->type.rgba.g >> priv->green_nbits;
		col->type.rgba.g |= col->type.rgba.g >> (priv->green_nbits << 1);
		col->type.rgba.g |= col->type.rgba.g >> (priv->green_nbits << 2);
	} else col->type.rgba.g = (pixel & priv->green_mask) ? 0xffff : 0x0000;

	if (priv->blue_nbits != 1) {
		col->type.rgba.b = DOSHIFT(pixel & priv->blue_mask,
				priv->blue_unmap);
		col->type.rgba.b |= col->type.rgba.b >> priv->blue_nbits;
		col->type.rgba.b |= col->type.rgba.b >> (priv->blue_nbits << 1);
		col->type.rgba.b |= col->type.rgba.b >> (priv->blue_nbits << 2);
	} else col->type.rgba.b = (pixel & priv->blue_mask) ? 0xffff : 0x0000;

	return GGI_OK;
}	/* GPF_color_TRUE_unmapping_gte1 */


int GPF_color_GREY_unmappixel(gpf_handle_t handle,
			ggi_pixel pixel, gpf_color *col)
{
	col->type.rgba.r = col->type.rgba.g = col->type.rgba.b =
			(pixel << COLOR_GREYPRIV(handle)->shift) >> 8;

	return 0;
}	/* GPF_color_GREY_unmappixel */






static int _gpf_mask2shift(uint32 mask)
{
	int shift;
	for (shift = 32; mask != 0; mask >>= 1) {
		shift--;
	}	/* for */
	if (shift == 32) shift = 0;

	return shift;
}	/* _gpf_mask2shift */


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




int _gpfRGBA_do_setup_color_info(gpf_handle_t handle)
{
	struct rgbagpf_priv *priv;
	color_greypriv *col_greypriv;
	color_truepriv *col_truepriv;

	int redtot, greentot, bluetot;


	priv = RGBA_PRIV(handle);
	col_greypriv = COLOR_GREYPRIV(handle);
	col_truepriv = COLOR_TRUEPRIV(handle);


	GPFDPRINT_PIPE("%s:%s:%i: called (%X -> %X)\n",
			DEBUG_INFO,
			priv->pf_input.flags,
			priv->pf_output.flags);

	if ((priv->pf_input.flags & GPF_PIPE_DF_COLOR_MASK)
	   == (priv->pf_output.flags & GPF_PIPE_DF_COLOR_MASK))
	{
		GPFDPRINT_PIPE("%s:%s:%i: do raw data transfer!\n",
			DEBUG_INFO);

		priv->doconversion = _gpfRGBA_conv_raw;
		return GGI_OK;
	}	/* if */


	if (priv->pf_input.flags & GPF_PIPE_DF_GRAYSCALE) {
		col_greypriv->shift = 24 - priv->pf_input.depth;
	} else {
		redtot   = calc_total(priv->pf_input.type.rgba.red_mask);
		greentot = calc_total(priv->pf_input.type.rgba.green_mask);
		bluetot  = calc_total(priv->pf_input.type.rgba.blue_mask);

		col_truepriv->red_map     = redtot - 16;
		col_truepriv->red_unmap   = 16 - redtot;
		col_truepriv->red_mask    = priv->pf_input.type.rgba.red_mask;
		col_truepriv->red_nbits     = calc_nbits(priv->pf_input.type.rgba.red_mask);
		col_truepriv->green_map   = greentot - 16;
		col_truepriv->green_unmap = 16 - greentot;
		col_truepriv->green_mask  = priv->pf_input.type.rgba.green_mask;
		col_truepriv->green_nbits   = calc_nbits(priv->pf_input.type.rgba.green_mask);
		col_truepriv->blue_map    = bluetot - 16;
		col_truepriv->blue_unmap  = 16 - bluetot;
		col_truepriv->blue_mask   = priv->pf_input.type.rgba.blue_mask;
		col_truepriv->blue_nbits    = calc_nbits(priv->pf_input.type.rgba.blue_mask);
	}	/* if */


	if (priv->pf_input.flags & GPF_PIPE_DF_ARRAY) {
		if (priv->pf_input.flags & GPF_PIPE_DF_RGB_FFF) {

		} else if (priv->pf_input.flags & GPF_PIPE_DF_RGBA_FFFF) {

		}	/* if */
	}	/* if */
	

#if 0
	if ((priv->colorformat_input & GPF_PIPE_DF_PALLETIZED)
	   != GPF_PIPE_DF_PALLETIZED)
	{
		color_truepriv *col_truepriv = priv->colorpriv;
		int redtot   = calc_total(red_mask);
		int greentot = calc_total(green_mask);
		int bluetot  = calc_total(blue_mask);

		col_truepriv->red_map     = redtot - 16;
		col_truepriv->red_unmap   = 16 - redtot;
		col_truepriv->red_mask    = red_mask;
		col_truepriv->red_nbits     = calc_nbits(priv->red_mask);
		col_truepriv->green_map   = greentot - 16;
		col_truepriv->green_unmap = 16 - greentot;
		col_truepriv->green_mask  = green_mask;
		col_truepriv->green_nbits   = calc_nbits(priv->green_mask);
		col_truepriv->blue_map    = bluetot - 16;
		col_truepriv->blue_unmap  = 16 - bluetot;
		col_truepriv->blue_mask   = blue_mask;
		col_truepriv->blue_nbits    = calc_nbits(priv->blue_mask);

	} else if (GT_SCHEME(LIBGGI_GT(vis)) == GT_GREYSCALE) {
		color_greypriv *colpriv = priv->colorpriv;

		colpriv->shift = 24 - priv->pf_input.depth;
	}	/* if */
#endif


	/* Color mapping - input
	 */
	if (priv->pf_input.flags & GPF_PIPE_DF_GRAYSCALE) {
		priv->dounmap = GPF_color_GREY_unmappixel;

	} else {
		if (COLOR_TRUEPRIV(handle)->red_nbits >= 8 &&
		    COLOR_TRUEPRIV(handle)->green_nbits >= 8 &&
		    COLOR_TRUEPRIV(handle)->blue_nbits >= 8)
				priv->dounmap =
					GPF_color_TRUE_unmappixel_gte8;
		else if (COLOR_TRUEPRIV(handle)->red_nbits >= 4 &&
			 COLOR_TRUEPRIV(handle)->green_nbits >= 4 &&
			 COLOR_TRUEPRIV(handle)->blue_nbits >= 4)
				priv->dounmap =
					GPF_color_TRUE_unmappixel_gte4;
		else if (COLOR_TRUEPRIV(handle)->red_nbits >= 2 &&
			 COLOR_TRUEPRIV(handle)->green_nbits >= 2 &&
			 COLOR_TRUEPRIV(handle)->blue_nbits >= 2)
				priv->dounmap =
					GPF_color_TRUE_unmappixel_gte2;
		else priv->dounmap =
			GPF_color_TRUE_unmappixel_gte1;
	}	/* if */


	/* Color mapping - output
	 */
	if (priv->pf_output.flags & GPF_PIPE_DF_GRAYSCALE) {
		priv->domap = GPF_color_GREY_mapcolor;

	} else {
		priv->domap = GPF_color_TRUE_mapcolor;
	}	/* if */

	priv->doconversion = _gpfRGBA_conv_rgba2rgba;

	return GGI_OK;
}	/* _gpfRGBA_conv_init */
