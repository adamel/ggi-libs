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
	size_t conv_size;

	priv = RGBA_PRIV(handle);

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);


	if (buf_input != buf_output) {
		GPFDPRINT_PIPE("%s:%s:%i: copy buffer\n", DEBUG_INFO);
		memcpy(buf_output, buf_input, buf_size);
	}	/* if */

	buf = buf_output;
	conv_size = priv->pf_input.size;

	if (priv->buf_cache_size > 0) {
		size_t size;

		size = conv_size - priv->buf_cache_size;
		LIB_ASSERT(size > 0);

		memcpy(priv->buf_cache + priv->buf_cache_size,
			buf, size);
		buf += size;
		buf_size -= size;


		priv->dounmap(priv, priv->buf_cache, priv->buf_conv,
				buf_size, conv_size);
		priv->domap(priv, priv->buf_conv, buf,
				buf_size, conv_size);

		/* better to crash hard here than
		 * let broken error-handling
		 * continue to run
		 */
		free(priv->buf_cache);
		priv->buf_cache_size = 0;
	}	/* if */

	while (buf_size > 0) {
		priv->dounmap(priv, buf, priv->buf_conv,
				buf_size, conv_size);
		priv->domap(priv, priv->buf_conv, buf,
				buf_size, conv_size);

		buf_size -= conv_size;
		buf += conv_size;

		if (buf_size < conv_size) {
			priv->buf_cache = malloc(conv_size);
			if (!priv->buf_cache) {
				goto err0;
			}	/* if */

			memcpy(priv->buf_cache, buf, buf_size);
			priv->buf_cache_size = buf_size;
			return GGI_OK;
		}	/* if */
	}	/* while */

	priv->buf_cache_size = 0;
	return GGI_OK;

err0:
	return GGI_ENOMEM;
}	/* _gpfRGBA_conv_rgba2rgba */

/* ---------------------------------------------------------------------- */



int GPF_color_TRUE_mapcolor(struct rgbagpf_priv *rgba, char *buf_map,
			const char *buf_in, size_t buf_size, size_t conv_size)
{
	const ggi_color *col;
	ggi_pixel *pix;
	color_truepriv *priv = COLOR_TRUEPRIV(rgba);

	col = (ggi_color *)buf_in;
	pix = (ggi_pixel *)buf_map;

	*pix =  (DOSHIFT(col->r, priv->red_map_output) &
		priv->red_mask_output) |
		(DOSHIFT(col->g, priv->green_map_output) &
		priv->green_mask_output) |
		(DOSHIFT(col->b, priv->blue_map_output) &
		priv->blue_mask_output);

	GPFDPRINT_PIPE("TRUE_mapcolor(%p, {r=0x%X, g=0x%X, b=0x%X}) returning {pixel = 0x%X}\n",
			rgba, col->r, col->g, col->b, *pix);

	return GGI_OK;
}	/* GPF_true_mapcolor */


int GPF_color_GREY_mapcolor(struct rgbagpf_priv *rgba, char *buf_map,
			const char *buf_in, size_t buf_size, size_t conv_size)
{
	const ggi_color *col;
	ggi_pixel *pix;

	col = (ggi_color *)buf_in;
	pix = (ggi_pixel *)buf_map;

	/* NB: This formula is not very good... */
	*pix = (col->r*82 + col->g*124 + col->b*50)
		>> COLOR_GREYPRIV(rgba)->shift_output;

	GPFDPRINT_PIPE("GREY_mapcolor(%p, {r=0x%X, g=0x%X, b=0x%X}) returning {pixel = 0x%X}\n",
			rgba, col->r, col->g, col->b, *pix);

	return GGI_OK;
}	/* GPF_color_GREY_mapcolor */

/* ---------------------------------------------------------------------- */

int GPF_color_TRUE_unmappixel_gte16(struct rgbagpf_priv *rgba, char *buf,
			char *buf_out, size_t buf_size, size_t conv_size)
{
	ggi_color *col;
	ggi_pixel *pixel;
	color_truepriv *priv = COLOR_TRUEPRIV(rgba);

	col = (ggi_color *)buf_out;
	pixel = (ggi_pixel *)buf;

	col->r = DOSHIFT(*pixel & priv->red_mask_input,
			priv->red_unmap_input);
	col->r |= col->r >> priv->red_nbits_input;
	col->g = DOSHIFT(*pixel & priv->green_mask_input,
			priv->green_unmap_input);
	col->g |= col->g >> priv->green_nbits_input;
	col->b = DOSHIFT(*pixel & priv->blue_mask_input,
			priv->blue_unmap_input);
	col->b |= col->b >> priv->blue_nbits_input;

	GPFDPRINT_PIPE("TRUE_unmappixel_gte16 (%p, {pixel = 0x%X}) returning {r=0x%X, g=0x%X, b=0x%X}\n",
			rgba, *pixel, col->r, col->g, col->b );

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte16 */


int GPF_color_TRUE_unmappixel_gte8(struct rgbagpf_priv *rgba, char *buf,
			char *buf_out, size_t buf_size, size_t conv_size)
{
	ggi_color *col;
	ggi_pixel *pixel;
	color_truepriv *priv = COLOR_TRUEPRIV(rgba);

	col = (ggi_color *)buf_out;
	pixel = (ggi_pixel *)buf;

	col->r = DOSHIFT(*pixel & priv->red_mask_input,
			priv->red_unmap_input);
	col->r |= col->r >> priv->red_nbits_input;
	col->g = DOSHIFT(*pixel & priv->green_mask_input,
			priv->green_unmap_input);
	col->g |= col->g >> priv->green_nbits_input;
	col->b = DOSHIFT(*pixel & priv->blue_mask_input,
			priv->blue_unmap_input);
	col->b |= col->b >> priv->blue_nbits_input;

	GPFDPRINT_PIPE("TRUE_unmappixel_gte8 (%p, {pixel = 0x%X}) returning {r=0x%X, g=0x%X, b=0x%X}\n",
			rgba, *pixel, col->r, col->g, col->b );

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte8 */


int GPF_color_TRUE_unmappixel_gte4(struct rgbagpf_priv *rgba, char *buf,
			char *buf_out, size_t buf_size, size_t conv_size)
{
	ggi_color *col;
	ggi_pixel *pixel;
	color_truepriv *priv = COLOR_TRUEPRIV(rgba);

	col = (ggi_color *)buf_out;
	pixel = (ggi_pixel *)buf;

	col->r = DOSHIFT(*pixel & priv->red_mask_input,
			priv->red_unmap_input);
	col->r |= col->r >> priv->red_nbits_input;
	col->r |= col->r >> (priv->red_nbits_input << 1);
	col->g = DOSHIFT(*pixel & priv->green_mask_input,
			priv->green_unmap_input);
	col->g |= col->g >> priv->green_nbits_input;
	col->g |= col->g >> (priv->green_nbits_input << 1);
	col->b = DOSHIFT(*pixel & priv->blue_mask_input,
			priv->blue_unmap_input);
	col->b |= col->b >> priv->blue_nbits_input;
	col->b |= col->b >> (priv->blue_nbits_input << 1);

	GPFDPRINT_PIPE("TRUE_unmappixel_gte4 (%p, {pixel = 0x%X}) returning {r=0x%X, g=0x%X, b=0x%X}\n",
			rgba, *pixel, col->r, col->g, col->b );

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte4 */


int GPF_color_TRUE_unmappixel_gte2(struct rgbagpf_priv *rgba, char *buf,
			char *buf_out, size_t buf_size, size_t conv_size)
{
	ggi_color *col;
	ggi_pixel *pixel;
	color_truepriv *priv = COLOR_TRUEPRIV(rgba);

	col = (ggi_color *)buf_out;
	pixel = (ggi_pixel *)buf;

	col->r = DOSHIFT(*pixel & priv->red_mask_input,
			priv->red_unmap_input);
	col->r |= col->r >> priv->red_nbits_input;
	col->r |= col->r >> (priv->red_nbits_input << 1);
	col->r |= col->r >> (priv->red_nbits_input << 2);
	col->g = DOSHIFT(*pixel & priv->green_mask_input,
			priv->green_unmap_input);
	col->g |= col->g >> priv->green_nbits_input;
	col->g |= col->g >> (priv->green_nbits_input << 1);
	col->g |= col->g >> (priv->green_nbits_input << 2);
	col->b = DOSHIFT(*pixel & priv->blue_mask_input,
			priv->blue_unmap_input);
	col->b |= col->b >> priv->blue_nbits_input;
	col->b |= col->b >> (priv->blue_nbits_input << 1);
	col->b |= col->b >> (priv->blue_nbits_input << 2);

	GPFDPRINT_PIPE("TRUE_unmappixel_gte2 (%p, {pixel = 0x%X}) returning {r=0x%X, g=0x%X, b=0x%X}\n",
			rgba, *pixel, col->r, col->g, col->b );

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte2 */


/* For the rare but extremely painful cases. */
int GPF_color_TRUE_unmappixel_gte1(struct rgbagpf_priv *rgba, char *buf,
			char *buf_out, size_t buf_size, size_t conv_size)
{
	ggi_color *col;
	ggi_pixel *pixel;
	color_truepriv *priv = COLOR_TRUEPRIV(rgba);

	col = (ggi_color *)buf_out;
	pixel = (ggi_pixel *)buf;

	if (priv->red_nbits_input != 1) {
		col->r = DOSHIFT(*pixel & priv->red_mask_input,
				priv->red_unmap_input);
		col->r |= col->r >> priv->red_nbits_input;
		col->r |= col->r >> (priv->red_nbits_input << 1);
		col->r |= col->r >> (priv->red_nbits_input << 2);
	} else col->r = (*pixel & priv->red_mask_input) ? 0xffff : 0x0000;

	if (priv->green_nbits_input != 1) {
		col->g = DOSHIFT(*pixel & priv->green_mask_input,
				priv->green_unmap_input);
		col->g |= col->g >> priv->green_nbits_input;
		col->g |= col->g >> (priv->green_nbits_input << 1);
		col->g |= col->g >> (priv->green_nbits_input << 2);
	} else col->g = (*pixel & priv->green_mask_input) ? 0xffff : 0x0000;

	if (priv->blue_nbits_input != 1) {
		col->b = DOSHIFT(*pixel & priv->blue_mask_input,
				priv->blue_unmap_input);
		col->b |= col->b >> priv->blue_nbits_input;
		col->b |= col->b >> (priv->blue_nbits_input << 1);
		col->b |= col->b >> (priv->blue_nbits_input << 2);
	} else col->b = (*pixel & priv->blue_mask_input) ? 0xffff : 0x0000;

	GPFDPRINT_PIPE("TRUE_unmappixel_gte1 (%p, {pixel = 0x%X}) returning {r=0x%X, g=0x%X, b=0x%X}\n",
			rgba, *pixel, col->r, col->g, col->b );

	return GGI_OK;
}	/* GPF_color_TRUE_unmapping_gte1 */


int GPF_color_GREY_unmappixel(struct rgbagpf_priv *rgba, char *buf,
			char *buf_out, size_t buf_size, size_t conv_size)
{
	ggi_color *col;
	ggi_pixel *pixel;

	col = (ggi_color *)buf_out;
	pixel = (ggi_pixel *)buf;

	col->r = col->g = col->b =
		(*pixel << COLOR_GREYPRIV(rgba)->shift_input) >> 8;

	GPFDPRINT_PIPE("GREY_unmappixel (%p, {pixel = 0x%X}) returning {r=0x%X, g=0x%X, b=0x%X}\n",
			rgba, *pixel, col->r, col->g, col->b );

	return GGI_OK;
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
	col_greypriv = COLOR_GREYPRIV(priv);
	col_truepriv = COLOR_TRUEPRIV(priv);


	GPFDPRINT_PIPE("%s:%s:%i: called (%X -> %X)\n",
			DEBUG_INFO,
			priv->pf_input.flags,
			priv->pf_output.flags);

	if ((priv->pf_input.flags & GPF_PIPE_DF_COLOR_MASK)
	   == (priv->pf_output.flags & GPF_PIPE_DF_COLOR_MASK))
	{
		if ((priv->pf_input.type.rgba.red_mask ==
			priv->pf_output.type.rgba.red_mask)
		&& (priv->pf_input.type.rgba.green_mask ==
			priv->pf_output.type.rgba.green_mask)
		&& (priv->pf_input.type.rgba.blue_mask ==
			priv->pf_output.type.rgba.blue_mask))
		{
			GPFDPRINT_PIPE("%s:%s:%i: do raw data transfer!\n",
				DEBUG_INFO);

			fprintf(stderr, "do raw data transfer!\n");

			priv->doconversion = _gpfRGBA_conv_raw;
			return GGI_OK;
		}	/* if */
	}	/* if */

	GPFDPRINT_PIPE("%s:%s:%i: perform rgba2rgba conversion!\n",
			DEBUG_INFO);

	fprintf(stderr, "perform rgba2rgba conversion\n");

	fprintf(stderr, "input mask (r: %X, g: %X, b: %X)\n",
			priv->pf_input.type.rgba.red_mask,
			priv->pf_input.type.rgba.green_mask,
			priv->pf_input.type.rgba.blue_mask);
	fprintf(stderr, "output mask (r: %X, g: %X, b: %X)\n",
			priv->pf_output.type.rgba.red_mask,
			priv->pf_output.type.rgba.green_mask,
			priv->pf_output.type.rgba.blue_mask);


	priv->buf_conv = malloc(priv->pf_input.size);
	if (!priv->buf_conv) {
		GPFDPRINT_PIPE("%s:%s:%i: not enough memory\n",
				DEBUG_INFO);
		return GGI_ENOMEM;
	}	/* if */


	/* Color mapping - input
	 */
	if (priv->pf_input.flags & GPF_PIPE_DF_GREYSCALE) {
		col_greypriv->shift_input = 24 - priv->pf_input.depth;
		priv->dounmap = GPF_color_GREY_unmappixel;

		fprintf(stderr, "%s:%s:%i: input: shift_input: %i\n",
			DEBUG_INFO, col_greypriv->shift_input);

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

		fprintf(stderr, "%s:%s:%i: input: tot (r: 0x%X, g: 0x%X, b: 0x%X), unmap (r: 0x%X, g: 0x%X, b: 0x%X), "
				"mask (r: 0x%X, g: 0x%X, b: 0x%X), nbits (r: 0x%X, g: 0x%X, b: 0x%X)\n",
			DEBUG_INFO,
			redtot_input, greentot_input, bluetot_input,

			col_truepriv->red_unmap_input,
			col_truepriv->green_unmap_input,
			col_truepriv->blue_unmap_input,

			col_truepriv->red_mask_input,
			col_truepriv->green_mask_input,
			col_truepriv->blue_mask_input,

			col_truepriv->red_nbits_input,
			col_truepriv->green_nbits_input,
			col_truepriv->blue_nbits_input );

		if (COLOR_TRUEPRIV(priv)->red_nbits_input >= 16 &&
		    COLOR_TRUEPRIV(priv)->green_nbits_input >= 16 &&
		    COLOR_TRUEPRIV(priv)->blue_nbits_input >= 16)
		{
			priv->dounmap = GPF_color_TRUE_unmappixel_gte16;
		} else if (COLOR_TRUEPRIV(priv)->red_nbits_input >= 8 &&
		    COLOR_TRUEPRIV(priv)->green_nbits_input >= 8 &&
		    COLOR_TRUEPRIV(priv)->blue_nbits_input >= 8)
		{
			priv->dounmap = GPF_color_TRUE_unmappixel_gte8;
		} else if (COLOR_TRUEPRIV(priv)->red_nbits_input >= 4 &&
		    COLOR_TRUEPRIV(priv)->green_nbits_input >= 4 &&
		    COLOR_TRUEPRIV(priv)->blue_nbits_input >= 4)
		{
			priv->dounmap = GPF_color_TRUE_unmappixel_gte4;
		} else if (COLOR_TRUEPRIV(priv)->red_nbits_input >= 2 &&
		    COLOR_TRUEPRIV(priv)->green_nbits_input >= 2 &&
		    COLOR_TRUEPRIV(priv)->blue_nbits_input >= 2)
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

		fprintf(stderr, "%s:%s:%i: output: shift_output: %i\n",
			DEBUG_INFO, col_greypriv->shift_output);
	} else {
		redtot_output   = calc_total(priv->pf_output.type.rgba.red_mask);
		greentot_output = calc_total(priv->pf_output.type.rgba.green_mask);
		bluetot_output  = calc_total(priv->pf_output.type.rgba.blue_mask);

		col_truepriv->red_map_output	= redtot_output - 16;
		col_truepriv->red_mask_output	= priv->pf_output.type.rgba.red_mask;

		col_truepriv->green_map_output	= greentot_output - 16;
		col_truepriv->green_mask_output	= priv->pf_output.type.rgba.green_mask;

		col_truepriv->blue_map_output	= bluetot_output - 16;
		col_truepriv->blue_mask_output	= priv->pf_output.type.rgba.blue_mask;

		fprintf(stderr, "%s:%s:%i: output: tot (r: 0x%X, g: 0x%X, b: 0x%X), map (r: 0x%X, g: 0x%X, b: 0x%X), "
				"mask (r: 0x%X, g: 0x%X, b: 0x%X)\n", DEBUG_INFO,
			redtot_input, greentot_input, bluetot_input,

			col_truepriv->red_map_output,
			col_truepriv->green_map_output,
			col_truepriv->blue_map_output,

			col_truepriv->red_mask_output,
			col_truepriv->green_mask_output,
			col_truepriv->blue_mask_output);

		priv->domap = GPF_color_TRUE_mapcolor;
	}	/* if */

	priv->doconversion = _gpfRGBA_conv_rgba2rgba;

	return GGI_OK;
}	/* _gpfRGBA_conv_init */
