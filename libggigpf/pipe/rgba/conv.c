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
		GPFDPRINT_PIPE("%s:%s:%i: copy buffer\n", DEBUG_INFO);
		memcpy(buf_output, buf_input, buf_size);
	}	/* if */

	return GGI_OK;
}	/* _gpfRGBA_conv_raw */


static int _gpfRGBA_conv_rgba2rgba(gpf_handle_t handle,
			void *buf_input, void *buf_output,
			size_t buf_size)
{
	struct rgbagpf_priv *priv;
	char *buf;

	priv = RGBA_PRIV(handle);

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);


	if (buf_input != buf_output) {
		GPFDPRINT_PIPE("%s:%s:%i: copy buffer\n", DEBUG_INFO);
		memcpy(buf_output, buf_input, buf_size);
	}	/* if */

	buf = buf_output;

#if 0
	while (bufsize > 0) {
		priv->dounmap(priv, buf, buf_conv,
				buf_size, &conv_size);
		priv->domap(priv, buf, buf_conv,
				buf_size, conv_size);

		buf_size -= conv_size;
		buf += conv_size;
	}	/* while */
#endif

	return GGI_OK;
}	/* _gpfRGBA_conv_rgba2rgba */




int GPF_true_mapcolor(struct rgbagpf_priv *rgba, char *buf_map,
			char *buf_in, size_t buf_size, size_t conv_size)
{
	gpf_color *col;
	ggi_pixel *pix;
	color_truepriv *priv = &(rgba->colorpriv.truecol);

	col = (gpf_color *)buf_in;
	pix = (ggi_pixel *)buf_map;

	GPFDPRINT_PIPE("TRUE_mapcolor(%p, {r=0x%X, g=0x%X, b=0x%X}) called\n",
			priv, col->type.rgba.r,
			col->type.rgba.g, col->type.rgba.b);


	*pix =
		(DOSHIFT(col->type.rgba.r, priv->red_map_output) &
		priv->red_mask_output) |
		(DOSHIFT(col->type.rgba.g, priv->green_map_output) &
		priv->green_mask_output) |
		(DOSHIFT(col->type.rgba.b, priv->blue_map_output) &
		priv->blue_mask_output);

	GPFDPRINT_PIPE("TRUE_mapcolor returning 0x%X\n", *pix);

	return GGI_OK;
}	/* GPF_true_mapcolor */


int GPF_true_unmappixel_gte8(struct rgbagpf_priv *priv, char *buf,
			size_t buf_size, size_t conv_size)
{


	return GGI_OK;
}	/* GPF_true_unmappixel */


ggi_pixel GPF_color_TRUE_mapcolor(gpf_handle_t handle, gpf_color *col)
{
	ggi_pixel ret;
	color_truepriv *priv = COLOR_TRUEPRIV(handle);

	GPFDPRINT_PIPE("TRUE_mapcolor(%p, {r=0x%x, g=0x%x, b=0x%x}) called\n",
			handle, col->type.rgba.r, col->type.rgba.g, col->type.rgba.b);

	ret =   (DOSHIFT(col->type.rgba.r, priv->red_map_output) &
		priv->red_mask_output) |
		(DOSHIFT(col->type.rgba.g, priv->green_map_output) &
		priv->green_mask_output) |
		(DOSHIFT(col->type.rgba.b, priv->blue_map_output) &
		priv->blue_mask_output);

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
		>> COLOR_GREYPRIV(handle)->shift_output;

	GPFDPRINT_PIPE("GREY_mapcolor returning 0x%x\n", ret);

	return ret;
}	/* GPF_color_GREY_mapcolor */

/* ---------------------------------------------------------------------- */

int GPF_color_TRUE_unmappixel_gte8(gpf_handle_t handle, ggi_pixel pixel,
					gpf_color *col)
{
	color_truepriv *priv = COLOR_TRUEPRIV(handle);

	col->type.rgba.r = DOSHIFT(pixel & priv->red_mask_input,
			priv->red_unmap_input);
	col->type.rgba.r |= col->type.rgba.r >> priv->red_nbits_input;
	col->type.rgba.g = DOSHIFT(pixel & priv->green_mask_input,
			priv->green_unmap_input);
	col->type.rgba.g |= col->type.rgba.g >> priv->green_nbits_input;
	col->type.rgba.b = DOSHIFT(pixel & priv->blue_mask_input,
			priv->blue_unmap_input);
	col->type.rgba.b |= col->type.rgba.b >> priv->blue_nbits_input;

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte8 */


int GPF_color_TRUE_unmappixel_gte4(gpf_handle_t handle, ggi_pixel pixel,
					gpf_color *col)
{
	color_truepriv *priv = COLOR_TRUEPRIV(handle);

	col->type.rgba.r = DOSHIFT(pixel & priv->red_mask_input,
			priv->red_unmap_input);
	col->type.rgba.r |= col->type.rgba.r >> priv->red_nbits_input;
	col->type.rgba.r |= col->type.rgba.r >> (priv->red_nbits_input << 1);
	col->type.rgba.g = DOSHIFT(pixel & priv->green_mask_input,
			priv->green_unmap_input);
	col->type.rgba.g |= col->type.rgba.g >> priv->green_nbits_input;
	col->type.rgba.g |= col->type.rgba.g >> (priv->green_nbits_input << 1);
	col->type.rgba.b = DOSHIFT(pixel & priv->blue_mask_input,
			priv->blue_unmap_input);
	col->type.rgba.b |= col->type.rgba.b >> priv->blue_nbits_input;
	col->type.rgba.b |= col->type.rgba.b >> (priv->blue_nbits_input << 1);

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte4 */


int GPF_color_TRUE_unmappixel_gte2(gpf_handle_t handle, ggi_pixel pixel,
					gpf_color *col)
{
	color_truepriv *priv = COLOR_TRUEPRIV(handle);

	col->type.rgba.r = DOSHIFT(pixel & priv->red_mask_input,
			priv->red_unmap_input);
	col->type.rgba.r |= col->type.rgba.r >> priv->red_nbits_input;
	col->type.rgba.r |= col->type.rgba.r >> (priv->red_nbits_input << 1);
	col->type.rgba.r |= col->type.rgba.r >> (priv->red_nbits_input << 2);
	col->type.rgba.g = DOSHIFT(pixel & priv->green_mask_input,
			priv->green_unmap_input);
	col->type.rgba.g |= col->type.rgba.g >> priv->green_nbits_input;
	col->type.rgba.g |= col->type.rgba.g >> (priv->green_nbits_input << 1);
	col->type.rgba.g |= col->type.rgba.g >> (priv->green_nbits_input << 2);
	col->type.rgba.b = DOSHIFT(pixel & priv->blue_mask_input,
			priv->blue_unmap_input);
	col->type.rgba.b |= col->type.rgba.b >> priv->blue_nbits_input;
	col->type.rgba.b |= col->type.rgba.b >> (priv->blue_nbits_input << 1);
	col->type.rgba.b |= col->type.rgba.b >> (priv->blue_nbits_input << 2);

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte2 */


/* For the rare but extremely painful cases. */
int GPF_color_TRUE_unmappixel_gte1(gpf_handle_t handle, ggi_pixel pixel,
					gpf_color *col)
{
	color_truepriv *priv = COLOR_TRUEPRIV(handle);

	if (priv->red_nbits_input != 1) {
		col->type.rgba.r = DOSHIFT(pixel & priv->red_mask_input,
				priv->red_unmap_input);
		col->type.rgba.r |= col->type.rgba.r >> priv->red_nbits_input;
		col->type.rgba.r |= col->type.rgba.r >> (priv->red_nbits_input << 1);
		col->type.rgba.r |= col->type.rgba.r >> (priv->red_nbits_input << 2);
	} else col->type.rgba.r = (pixel & priv->red_mask_input) ? 0xffff : 0x0000;

	if (priv->green_nbits_input != 1) {
		col->type.rgba.g = DOSHIFT(pixel & priv->green_mask_input,
				priv->green_unmap_input);
		col->type.rgba.g |= col->type.rgba.g >> priv->green_nbits_input;
		col->type.rgba.g |= col->type.rgba.g >> (priv->green_nbits_input << 1);
		col->type.rgba.g |= col->type.rgba.g >> (priv->green_nbits_input << 2);
	} else col->type.rgba.g = (pixel & priv->green_mask_input) ? 0xffff : 0x0000;

	if (priv->blue_nbits_input != 1) {
		col->type.rgba.b = DOSHIFT(pixel & priv->blue_mask_input,
				priv->blue_unmap_input);
		col->type.rgba.b |= col->type.rgba.b >> priv->blue_nbits_input;
		col->type.rgba.b |= col->type.rgba.b >> (priv->blue_nbits_input << 1);
		col->type.rgba.b |= col->type.rgba.b >> (priv->blue_nbits_input << 2);
	} else col->type.rgba.b = (pixel & priv->blue_mask_input) ? 0xffff : 0x0000;

	return GGI_OK;
}	/* GPF_color_TRUE_unmapping_gte1 */


int GPF_color_GREY_unmappixel(gpf_handle_t handle,
			ggi_pixel pixel, gpf_color *col)
{
	col->type.rgba.r = col->type.rgba.g = col->type.rgba.b =
			(pixel << COLOR_GREYPRIV(handle)->shift_input) >> 8;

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

	int redtot_input = 0;
	int greentot_input = 0;
	int bluetot_input = 0;

	int redtot_output = 0;
	int greentot_output = 0;
	int bluetot_output = 0;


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



	/* Color mapping - input
	 */
	if (priv->pf_input.flags & GPF_PIPE_DF_GREYSCALE) {
		col_greypriv->shift_input = 24 - priv->pf_input.depth;
		priv->dounmap = GPF_color_GREY_unmappixel;

	} else {
		redtot_input   = calc_total(priv->pf_input.type.rgba.red_mask);
		greentot_input = calc_total(priv->pf_input.type.rgba.green_mask);
		bluetot_input  = calc_total(priv->pf_input.type.rgba.blue_mask);

		col_truepriv->red_unmap_input	= 16 - redtot_output;
		col_truepriv->red_mask_input	= priv->pf_input.type.rgba.red_mask;
		col_truepriv->red_nbits_input	= calc_nbits(priv->pf_input.type.rgba.red_mask);

		col_truepriv->green_unmap_input	= 16 - greentot_output;
		col_truepriv->green_mask_input	= priv->pf_input.type.rgba.green_mask;
		col_truepriv->green_nbits_input	= calc_nbits(priv->pf_input.type.rgba.green_mask);

		col_truepriv->blue_unmap_input	= 16 - bluetot_output;
		col_truepriv->blue_mask_input	= priv->pf_input.type.rgba.blue_mask;
		col_truepriv->blue_nbits_input	= calc_nbits(priv->pf_input.type.rgba.blue_mask);


#if 0
		if (COLOR_TRUEPRIV(handle)->red_nbits_input >= 16 &&
		    COLOR_TRUEPRIV(handle)->green_nbits_input >= 16 &&
		    COLOR_TRUEPRIV(handle)->blue_nbits_input >= 16)
		{
			priv->dounmap = GPF_color_TRUE_unmappixel_gte16;
		} else
#endif
		if (COLOR_TRUEPRIV(handle)->red_nbits_input >= 8 &&
		    COLOR_TRUEPRIV(handle)->green_nbits_input >= 8 &&
		    COLOR_TRUEPRIV(handle)->blue_nbits_input >= 8)
		{
			priv->dounmap = GPF_color_TRUE_unmappixel_gte8;
		} else if (COLOR_TRUEPRIV(handle)->red_nbits_input >= 4 &&
		    COLOR_TRUEPRIV(handle)->green_nbits_input >= 4 &&
		    COLOR_TRUEPRIV(handle)->blue_nbits_input >= 4)
		{
			priv->dounmap = GPF_color_TRUE_unmappixel_gte4;
		} else if (COLOR_TRUEPRIV(handle)->red_nbits_input >= 2 &&
		    COLOR_TRUEPRIV(handle)->green_nbits_input >= 2 &&
		    COLOR_TRUEPRIV(handle)->blue_nbits_input >= 2)
		{
			priv->dounmap = GPF_color_TRUE_unmappixel_gte2;
		} else {
			priv->dounmap = GPF_color_TRUE_unmappixel_gte1;
		}	/* if */
	}	/* if */



	/* Color mapping - output
	 */
	if (priv->pf_output.flags & GPF_PIPE_DF_GREYSCALE) {
		col_greypriv->shift_output = 24 - priv->pf_output.depth;
		priv->domap = GPF_color_GREY_mapcolor;

	} else {
		redtot_output   = calc_total(priv->pf_output.type.rgba.red_mask);
		greentot_output = calc_total(priv->pf_output.type.rgba.green_mask);
		bluetot_output  = calc_total(priv->pf_output.type.rgba.blue_mask);

		col_truepriv->red_map_output	= redtot_input - 16;
		col_truepriv->red_mask_output	= priv->pf_output.type.rgba.red_mask;

		col_truepriv->green_map_output	= greentot_input - 16;
		col_truepriv->green_mask_output	= priv->pf_output.type.rgba.green_mask;

		col_truepriv->blue_map_output	= bluetot_input - 16;
		col_truepriv->blue_mask_output	= priv->pf_output.type.rgba.blue_mask;

		priv->domap = GPF_color_TRUE_mapcolor;
	}	/* if */

	priv->doconversion = _gpfRGBA_conv_rgba2rgba;

	return GGI_OK;
}	/* _gpfRGBA_conv_init */
