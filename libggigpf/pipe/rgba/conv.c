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


#define DOSHIFT(val, shift)  \
	(((shift) >= 0) ? (val) << (shift) : (val) >> -(shift))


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





#if 0
ggi_pixel GGI_color_PAL_mapcolor(ggi_visual *vis, ggi_color *col)
{
        color_palpriv *priv = COLOR_PALPRIV(vis);
        ggi_color *pal;
        ggi_pixel closest = 0;
        uint32 closest_dist;
        int pal_len;
        int i, r, g, b;

        pal = vis->palette;
        LIBGGI_ASSERT(pal != NULL, "PAL_mapcolor with vis->palette==NULL");

        r = col->r;
        g = col->g;
        b = col->b;

        /* Check cached value */
        if (priv->prev_col.r == r &&
            priv->prev_col.g == g &&
            priv->prev_col.b == b &&
            pal[priv->prev_val].r == r &&
            pal[priv->prev_val].g == g &&
            pal[priv->prev_val].b == b) {
                return priv->prev_val;
        }

        pal_len = priv->numcols;
        closest_dist = (1 << 31);

        for (i=0; i < pal_len; i++) {
#ifndef ABS
#define ABS(val)        ((val) < 0 ? -(val) : val)
#endif
                int dist =
                        ABS(r - pal[i].r) +
                        ABS(g - pal[i].g) +
                        ABS(b - pal[i].b);

                if (dist < closest_dist) {
                        closest = i;
                        if (dist == 0) {
                                /* Exact match */
                                priv->prev_col.r = r;
                                priv->prev_col.g = g;
                                priv->prev_col.b = b;
                                priv->prev_val = closest;
                                break;
                        }
                        closest_dist = dist;
                }
        }

        GPFDPRINT_PIPE(
                "PAL_mapcolor(%p): %04x%04x%04x -> %04x%04x%04x (%d)\n",
                vis, r, g, b, pal[closest].r, pal[closest].g, pal[closest].b,
                closest);

        return closest;
}

ggi_pixel GGI_color_TRUE_mapcolor(ggi_visual *vis, ggi_color *col)
{
        ggi_pixel ret;
        color_truepriv *priv = vis->colorpriv;

        GPFDPRINT_PIPE("TRUE_mapcolor(%p, {r=0x%x, g=0x%x, b=0x%x}) called\n",
			vis, col->r, col->g, col->b));

	ret =   (DOSHIFT(col->r, priv->red_map) &
                 priv->red_mask) |
                (DOSHIFT(col->g, priv->green_map) &
                 priv->green_mask) |
                (DOSHIFT(col->b, priv->blue_map) &
                 priv->blue_mask);

        GPFDPRINT_PIPE("TRUE_mapcolor returning 0x%x\n", ret));

        return ret;
}

ggi_pixel GGI_color_GREY_mapcolor(ggi_visual *vis, ggi_color *col)
{
        ggi_pixel ret;

        GPFDPRINT_CORE("GREY_mapcolor(%p, {r=0x%x, g=0x%x, b=0x%x}) called\n",
			vis, col->r, col->g, col->b));

        /* NB: This formula is not very good... */
        ret = (col->r*82 + col->g*124 + col->b*50)
                >> COLOR_GREYPRIV(vis)->shift;

        GPFDPRINT_PIPE("GREY_mapcolor returning 0x%x\n", ret));

        return ret;
}


/* ---------------------------------------------------------------------- */


int GGI_color_PAL_unmappixel(ggi_visual *vis, ggi_pixel pixel, ggi_color *col)
{
        LIBGGI_ASSERT(vis->palette != NULL,
                      "PAL_unmappixel with vis->palette==NULL");

        if (pixel >= COLOR_PALPRIV(vis)->numcols) return -1;

        *col = vis->palette[pixel];

        return 0;
}

int GGI_color_TRUE_unmappixel_gte8(ggi_visual *vis, ggi_pixel pixel,
                                   ggi_color *col)
{
        color_truepriv *priv = vis->colorpriv;

        col->r = DOSHIFT(pixel & priv->red_mask,
                         priv->red_unmap);
        col->r |= col->r >> priv->red_nbits;
        col->g = DOSHIFT(pixel & priv->green_mask,
                         priv->green_unmap);
        col->g |= col->g >> priv->green_nbits;
        col->b = DOSHIFT(pixel & priv->blue_mask,
                         priv->blue_unmap);
        col->b |= col->b >> priv->blue_nbits;

        return 0;
}

int GGI_color_TRUE_unmappixel_gte4(ggi_visual *vis, ggi_pixel pixel,
                                   ggi_color *col)
{
        color_truepriv *priv = vis->colorpriv;

        col->r = DOSHIFT(pixel & priv->red_mask,
                         priv->red_unmap);
        col->r |= col->r >> priv->red_nbits;
        col->r |= col->r >> (priv->red_nbits << 1);
        col->g = DOSHIFT(pixel & priv->green_mask,
                         priv->green_unmap);
        col->g |= col->g >> priv->green_nbits;
        col->g |= col->g >> (priv->green_nbits << 1);
        col->b = DOSHIFT(pixel & priv->blue_mask,
                         priv->blue_unmap);
        col->b |= col->b >> priv->blue_nbits;
        col->b |= col->b >> (priv->blue_nbits << 1);

        return 0;
}

int GGI_color_TRUE_unmappixel_gte2(ggi_visual *vis, ggi_pixel pixel,
                                   ggi_color *col)
{
        color_truepriv *priv = vis->colorpriv;

        col->r = DOSHIFT(pixel & priv->red_mask,
                         priv->red_unmap);
        col->r |= col->r >> priv->red_nbits;
        col->r |= col->r >> (priv->red_nbits << 1);
        col->r |= col->r >> (priv->red_nbits << 2);
        col->g = DOSHIFT(pixel & priv->green_mask,
                         priv->green_unmap);
        col->g |= col->g >> priv->green_nbits;
        col->g |= col->g >> (priv->green_nbits << 1);
        col->g |= col->g >> (priv->green_nbits << 2);
        col->b = DOSHIFT(pixel & priv->blue_mask,
                         priv->blue_unmap);
        col->b |= col->b >> priv->blue_nbits;
        col->b |= col->b >> (priv->blue_nbits << 1);
        col->b |= col->b >> (priv->blue_nbits << 2);

        return 0;
}

/* For the rare but extremely painful cases. */
int GGI_color_TRUE_unmappixel_gte1(ggi_visual *vis, ggi_pixel pixel,
                                   ggi_color *col)
{
        color_truepriv *priv = vis->colorpriv;

        if (priv->red_nbits != 1) {
                col->r = DOSHIFT(pixel & priv->red_mask,
                                 priv->red_unmap);
                col->r |= col->r >> priv->red_nbits;
                col->r |= col->r >> (priv->red_nbits << 1);
                col->r |= col->r >> (priv->red_nbits << 2);
        } else col->r = (pixel & priv->red_mask) ? 0xffff : 0x0000;

        if (priv->green_nbits != 1) {
                col->g = DOSHIFT(pixel & priv->green_mask,
                                 priv->green_unmap);
                col->g |= col->g >> priv->green_nbits;
                col->g |= col->g >> (priv->green_nbits << 1);
                col->g |= col->g >> (priv->green_nbits << 2);
        } else col->g = (pixel & priv->green_mask) ? 0xffff : 0x0000;

        if (priv->blue_nbits != 1) {
                col->b = DOSHIFT(pixel & priv->blue_mask,
                                 priv->blue_unmap);
                col->b |= col->b >> priv->blue_nbits;
                col->b |= col->b >> (priv->blue_nbits << 1);
                col->b |= col->b >> (priv->blue_nbits << 2);
        } else col->b = (pixel & priv->blue_mask) ? 0xffff : 0x0000;

        return 0;
}

int GGI_color_GREY_unmappixel(ggi_visual *vis, ggi_pixel pixel, ggi_color *col)
{
        col->r = col->g = col->b = (pixel << COLOR_GREYPRIV(vis)->shift) >> 8;

        return 0;
}
#endif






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



static void do_setup_color_info(gpf_handle_t handle)
{
	uint32 red_mask, green_mask, blue_mask, alpha_mask;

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

	if (priv->colorformat_input & GPF_PIPE_DF_ARRAY) {
		if (priv->colorformat_input & GPF_PIPE_DF_RGB_FFF) {
			red_mask = 0xFFFF;
			green_mask = 0xFFFF;
			blue_mask = 0xFFFF;

		} else if (priv->colorformat_input & GPF_PIPE_DF_RGBA_FFFF) {
			red_mask = 0xFFFF;
			green_mask = 0xFFFF;
			blue_mask = 0xFFFF;
			alpha_mask = 0xFFFF;

		}	/* if */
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
