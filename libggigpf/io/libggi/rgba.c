/*
 ******************************************************************************

 LIBGPF: rgba conversion functions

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


#define DOSHIFT(val, shift)	\
	(((shift) >= 0) ? (val) << (shift) : (val) >> -(shift))


int GPF_color_TRUE_mapcolor(struct libggigpf_priv *rgba, char *buf_map,
				size_t input_size, size_t output_size)
{
	const ggi_color *col;
	ggi_pixel pix;
	color_truepriv *priv = COLOR_TRUEPRIV(rgba);


	LIB_ASSERT(input_size == sizeof(ggi_color));
	LIB_ASSERT(output_size == sizeof(ggi_pixel));

	col = (ggi_color *)buf_map;

	pix =  (DOSHIFT(col->r, priv->red_map_output) &
		priv->red_mask_output) |
		(DOSHIFT(col->g, priv->green_map_output) &
		priv->green_mask_output) |
		(DOSHIFT(col->b, priv->blue_map_output) &
		priv->blue_mask_output);

	memcpy(buf_map, &pix, output_size);

	GPFDPRINT_PIPE("TRUE_mapcolor(%p, {r=0x%X, g=0x%X, b=0x%X}) returning {pixel = 0x%X}\n",
			priv, col->r, col->g, col->b, pix);

	return GGI_OK;
}	/* GPF_true_mapcolor */


int GPF_color_GREY_mapcolor(struct libggigpf_priv *rgba, char *buf_map,
			size_t input_size, size_t output_size)
{
	const ggi_color *col;
	ggi_pixel pix;


	LIB_ASSERT(input_size == sizeof(ggi_color));
	LIB_ASSERT(output_size == sizeof(ggi_pixel));

	col = (ggi_color *)buf_map;

	/* NB: This formula is not very good... */
	pix = (col->r*82 + col->g*124 + col->b*50)
		>> COLOR_GREYPRIV(rgba)->shift_output;

	memcpy(buf_map, &pix, output_size);

	GPFDPRINT_PIPE("GREY_mapcolor(%p, {r=0x%X, g=0x%X, b=0x%X}) returning {pixel = 0x%X}\n",
			rgba, col->r, col->g, col->b, pix);

	return GGI_OK;
}	/* GPF_color_GREY_mapcolor */

/* ---------------------------------------------------------------------- */

int GPF_color_TRUE_unmappixel_gte16(struct libggigpf_priv *rgba,
			char *buf_unmap, size_t input_size, size_t output_size)
{
	ggi_color col;
	ggi_pixel *pixel;
	color_truepriv *priv = COLOR_TRUEPRIV(rgba);

	LIB_ASSERT(input_size == sizeof(ggi_pixel));
	LIB_ASSERT(output_size == sizeof(ggi_color));

	pixel = (ggi_pixel *)buf_unmap;


	col.r = DOSHIFT(*pixel & priv->red_mask_input,
			priv->red_unmap_input);
	col.r |= col.r >> priv->red_nbits_input;
	col.g = DOSHIFT(*pixel & priv->green_mask_input,
			priv->green_unmap_input);
	col.g |= col.g >> priv->green_nbits_input;
	col.b = DOSHIFT(*pixel & priv->blue_mask_input,
			priv->blue_unmap_input);
	col.b |= col.b >> priv->blue_nbits_input;


	memcpy(buf_unmap, &col, output_size);

	GPFDPRINT_PIPE("TRUE_unmappixel_gte16 (%p, {pixel = 0x%X}) returning {r=0x%X, g=0x%X, b=0x%X}\n",
			rgba, *pixel, col.r, col.g, col.b );

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte16 */


int GPF_color_TRUE_unmappixel_gte8(struct libggigpf_priv *rgba,
			char *buf_unmap, size_t input_size, size_t output_size)
{
	ggi_color col;
	ggi_pixel *pixel;
	color_truepriv *priv = COLOR_TRUEPRIV(rgba);


	LIB_ASSERT(input_size == sizeof(ggi_pixel));
	LIB_ASSERT(output_size == sizeof(ggi_color));

	pixel = (ggi_pixel *)buf_unmap;

	col.r = DOSHIFT(*pixel & priv->red_mask_input,
			priv->red_unmap_input);
	col.r |= col.r >> priv->red_nbits_input;
	col.g = DOSHIFT(*pixel & priv->green_mask_input,
			priv->green_unmap_input);
	col.g |= col.g >> priv->green_nbits_input;
	col.b = DOSHIFT(*pixel & priv->blue_mask_input,
			priv->blue_unmap_input);
	col.b |= col.b >> priv->blue_nbits_input;


	memcpy(buf_unmap, &col, output_size);

	GPFDPRINT_PIPE("TRUE_unmappixel_gte8 (%p, {pixel = 0x%X}) returning {r=0x%X, g=0x%X, b=0x%X}\n",
			rgba, *pixel, col.r, col.g, col.b );

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte8 */


int GPF_color_TRUE_unmappixel_gte4(struct libggigpf_priv *rgba,
			char *buf_unmap, size_t input_size, size_t output_size)
{
	ggi_color col;
	ggi_pixel *pixel;
	color_truepriv *priv = COLOR_TRUEPRIV(rgba);


	LIB_ASSERT(input_size == sizeof(ggi_pixel));
	LIB_ASSERT(output_size == sizeof(ggi_color));

	pixel = (ggi_pixel *)buf_unmap;

	col.r = DOSHIFT(*pixel & priv->red_mask_input,
			priv->red_unmap_input);
	col.r |= col.r >> priv->red_nbits_input;
	col.r |= col.r >> (priv->red_nbits_input << 1);
	col.g = DOSHIFT(*pixel & priv->green_mask_input,
			priv->green_unmap_input);
	col.g |= col.g >> priv->green_nbits_input;
	col.g |= col.g >> (priv->green_nbits_input << 1);
	col.b = DOSHIFT(*pixel & priv->blue_mask_input,
			priv->blue_unmap_input);
	col.b |= col.b >> priv->blue_nbits_input;
	col.b |= col.b >> (priv->blue_nbits_input << 1);


	memcpy(buf_unmap, &col, output_size);

	GPFDPRINT_PIPE("TRUE_unmappixel_gte4 (%p, {pixel = 0x%X}) returning {r=0x%X, g=0x%X, b=0x%X}\n",
			rgba, *pixel, col.r, col.g, col.b );

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte4 */


int GPF_color_TRUE_unmappixel_gte2(struct libggigpf_priv *rgba,
			char *buf_unmap, size_t input_size, size_t output_size)
{
	ggi_color col;
	ggi_pixel *pixel;
	color_truepriv *priv = COLOR_TRUEPRIV(rgba);


	LIB_ASSERT(input_size == sizeof(ggi_pixel));
	LIB_ASSERT(output_size == sizeof(ggi_color));

	pixel = (ggi_pixel *)buf_unmap;

	col.r = DOSHIFT(*pixel & priv->red_mask_input,
			priv->red_unmap_input);
	col.r |= col.r >> priv->red_nbits_input;
	col.r |= col.r >> (priv->red_nbits_input << 1);
	col.r |= col.r >> (priv->red_nbits_input << 2);
	col.g = DOSHIFT(*pixel & priv->green_mask_input,
			priv->green_unmap_input);
	col.g |= col.g >> priv->green_nbits_input;
	col.g |= col.g >> (priv->green_nbits_input << 1);
	col.g |= col.g >> (priv->green_nbits_input << 2);
	col.b = DOSHIFT(*pixel & priv->blue_mask_input,
			priv->blue_unmap_input);
	col.b |= col.b >> priv->blue_nbits_input;
	col.b |= col.b >> (priv->blue_nbits_input << 1);
	col.b |= col.b >> (priv->blue_nbits_input << 2);


	memcpy(buf_unmap, &col, output_size);

	GPFDPRINT_PIPE("TRUE_unmappixel_gte2 (%p, {pixel = 0x%X}) returning {r=0x%X, g=0x%X, b=0x%X}\n",
			rgba, *pixel, col.r, col.g, col.b );

	return GGI_OK;
}	/* GPF_color_TRUE_unmappixel_gte2 */


/* For the rare but extremely painful cases. */
int GPF_color_TRUE_unmappixel_gte1(struct libggigpf_priv *rgba,
			char *buf_unmap, size_t input_size, size_t output_size)
{
	ggi_color col;
	ggi_pixel *pixel;
	color_truepriv *priv = COLOR_TRUEPRIV(rgba);


	LIB_ASSERT(input_size == sizeof(ggi_pixel));
	LIB_ASSERT(output_size == sizeof(ggi_color));

	pixel = (ggi_pixel *)buf_unmap;

	if (priv->red_nbits_input != 1) {
		col.r = DOSHIFT(*pixel & priv->red_mask_input,
				priv->red_unmap_input);
		col.r |= col.r >> priv->red_nbits_input;
		col.r |= col.r >> (priv->red_nbits_input << 1);
		col.r |= col.r >> (priv->red_nbits_input << 2);
	} else col.r = (*pixel & priv->red_mask_input) ? 0xffff : 0x0000;

	if (priv->green_nbits_input != 1) {
		col.g = DOSHIFT(*pixel & priv->green_mask_input,
				priv->green_unmap_input);
		col.g |= col.g >> priv->green_nbits_input;
		col.g |= col.g >> (priv->green_nbits_input << 1);
		col.g |= col.g >> (priv->green_nbits_input << 2);
	} else col.g = (*pixel & priv->green_mask_input) ? 0xffff : 0x0000;

	if (priv->blue_nbits_input != 1) {
		col.b = DOSHIFT(*pixel & priv->blue_mask_input,
				priv->blue_unmap_input);
		col.b |= col.b >> priv->blue_nbits_input;
		col.b |= col.b >> (priv->blue_nbits_input << 1);
		col.b |= col.b >> (priv->blue_nbits_input << 2);
	} else col.b = (*pixel & priv->blue_mask_input) ? 0xffff : 0x0000;


	memcpy(buf_unmap, &col, output_size);

	GPFDPRINT_PIPE("TRUE_unmappixel_gte1 (%p, {pixel = 0x%X}) returning {r=0x%X, g=0x%X, b=0x%X}\n",
			rgba, *pixel, col.r, col.g, col.b );

	return GGI_OK;
}	/* GPF_color_TRUE_unmapping_gte1 */


int GPF_color_GREY_unmappixel(struct libggigpf_priv *rgba,
			char *buf_unmap, size_t input_size, size_t output_size)
{
	ggi_color col;
	ggi_pixel *pixel;


	LIB_ASSERT(input_size == sizeof(ggi_pixel));
	LIB_ASSERT(output_size == sizeof(ggi_color));

	pixel = (ggi_pixel *)buf_unmap;

	col.r = col.g = col.b =
		(*pixel << COLOR_GREYPRIV(rgba)->shift_input) >> 8;


	memcpy(buf_unmap, &col, output_size);

	GPFDPRINT_PIPE("GREY_unmappixel (%p, {pixel = 0x%X}) returning {r=0x%X, g=0x%X, b=0x%X}\n",
			rgba, *pixel, col.r, col.g, col.b );

	return GGI_OK;
}	/* GPF_color_GREY_unmappixel */
