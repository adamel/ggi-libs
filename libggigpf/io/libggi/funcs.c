/*
 ******************************************************************************

 LIBGPF: libggi io target functions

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


int GPF_LIBGGI_open( struct gpf_handle_opio_t *opio)
{
	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	return opio->opproto->open(opio, 0);
}	/* GPF_LIBGGI_open */


int GPF_LIBGGI_close(struct gpf_handle_opio_t *opio)
{
	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	return opio->opproto->close(opio);
}	/* GPF_LIBGGI_close */




int GPF_LIBGGI_setcurrframe(struct gpf_handle_opio_t *opio,
				int num_frame)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);


	if (opio->type & GPF_DLTYPE_INPUT) {
		int rc;

		rc = ggiSetReadFrame(priv->vis, num_frame);
		ggiSetDisplayFrame(priv->vis, num_frame);
		if (rc == GGI_OK) opio->cur_frame = num_frame;
		return rc;
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		int rc;

		rc = ggiSetWriteFrame(priv->vis, num_frame);
		ggiSetDisplayFrame(priv->vis, num_frame);
		if (rc == GGI_OK) opio->cur_frame = num_frame;
		return rc;
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_LIBGGI_setcurrframe */


int GPF_LIBGGI_getcurrframe(struct gpf_handle_opio_t *opio,
				int *num_frame)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);


	if (opio->type & GPF_DLTYPE_INPUT) {
		*num_frame = ggiGetReadFrame(priv->vis);
		LIB_ASSERT(*num_frame == opio->cur_frame);
		return (*num_frame > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		*num_frame = ggiGetWriteFrame(priv->vis);
		LIB_ASSERT(*num_frame == opio->cur_frame);
		return (*num_frame > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_LIBGGI_getcurrframe */


int GPF_LIBGGI_getnumframes(struct gpf_handle_opio_t *opio,
				int *num_frames)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	return priv->mode.frames;
}	/* GPF_LIBGGI_getnumframes */




ssize_t GPF_LIBGGI_read(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	return opio->opproto->read(opio, buf, size);
}	/* GPF_LIBGGI_read */


ssize_t GPF_LIBGGI_write(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	return opio->opproto->write(opio, buf, size);
}	/* GPF_LIBGGI_write */






static int GPF_LIBGGI_perform_conversion(struct libggigpf_priv *priv)
{
	LIB_ASSERT(priv != NULL);


	switch (priv->nr) {
	case 0:
		/* no conversion */
		return 0;
	case 1:
		/* perform conversion */
		return 1;
	}	/* switch */

	LIB_ASSERT(priv->nr < 2);
	return 0;
}	/* GPF_LIBGGI_perform_conversion */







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



int GPF_LIBGGI_setup_input(gpf_handle_t handle,
			struct gpf_pipeline_item_t *pipe)
{
	char *buf;
	size_t data_size;
	struct libggigpf_priv *priv = NULL;
	struct gpf_pipeline_t *pipeline = NULL;
	color_greypriv *col_greypriv;
	color_truepriv *col_truepriv;


	int redtot = 0;
	int greentot = 0;
	int bluetot = 0;


	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(pipe != NULL);

	pipeline = handle->pipeline;
	priv = LIBGGI_PRIV(handle->opio_input);
	col_greypriv = COLOR_GREYPRIV(priv);
	col_truepriv = COLOR_TRUEPRIV(priv);



	LIB_ASSERT(PIPELINE_READBUF(pipeline) == NULL);
	LIB_ASSERT(PIPELINE_WRITEBUF(pipeline) == NULL);

	/* Probably you wanna add an option,
	 * which allows you to choose between the 
	 * visible and the virtual visual size...
	 */
	pipeline->width = priv->mode.virt.x;
	pipeline->height = priv->mode.virt.y;

	LIB_ASSERT(pipeline->width > 0);
	LIB_ASSERT(pipeline->height > 0);


	LIB_ASSERT(pipe->mark[PIPELINEITEM_FITS][INFOLIST_INPUT] != NULL);
	LIB_ASSERT(pipe->mark[PIPELINEITEM_FITS][INFOLIST_OUTPUT] == NULL);

	memcpy(&priv->pf, &pipe->mark[PIPELINEITEM_FITS][INFOLIST_INPUT]->pf,
		sizeof(struct gpf_pixelformat_t));
	priv->nr = pipe->mark[PIPELINEITEM_FITS][INFOLIST_INPUT]->nr;


	data_size = pipeline->width * pipeline->height * sizeof(ggi_pixel);
	LIB_ASSERT(data_size > 0);

	/* the amount of memory, that we have to transfer */
	buf = calloc(1, data_size);
	if (!buf) {
		goto err0;
	}	/* if */

	PIPELINE_READBUF(pipeline) = buf;
	PIPELINE_READBUFSIZE(pipeline) = data_size;

	buf = calloc(1, data_size);
	if (!buf) {
		goto err1;
	}	/* if */

	PIPELINE_WRITEBUF(pipeline) = buf;
	PIPELINE_WRITEBUFSIZE(pipeline) = data_size;

	LIB_ASSERT(pipeline->buf_conv == NULL);
	LIB_ASSERT(pipeline->buf_conv_size == 0);

	if (!GPF_LIBGGI_perform_conversion(priv)) {
		priv->doconv = GPF_LIBGGI_NoConv_input;
		return GGI_OK;
	}	/* if */

	pipeline->buf_conv = malloc(sizeof(ggi_color));
	if (!pipeline->buf_conv) {
		goto err2;
	}	/* if */
	pipeline->buf_conv_size = sizeof(ggi_color);

	priv->doconv = GPF_LIBGGI_DoConv_input;

	redtot   = calc_total(priv->pf.type.rgba.red_mask);
	greentot = calc_total(priv->pf.type.rgba.green_mask);
	bluetot  = calc_total(priv->pf.type.rgba.blue_mask);

	col_truepriv->red_unmap_input   = 16 - redtot;
	col_truepriv->red_mask_input    = priv->pf.type.rgba.red_mask;
	col_truepriv->red_nbits_input   = calc_nbits(priv->pf.type.rgba.red_mask);

	col_truepriv->green_unmap_input = 16 - greentot;
	col_truepriv->green_mask_input  = priv->pf.type.rgba.green_mask;
	col_truepriv->green_nbits_input = calc_nbits(priv->pf.type.rgba.green_mask);

	col_truepriv->blue_unmap_input  = 16 - bluetot;
	col_truepriv->blue_mask_input   = priv->pf.type.rgba.blue_mask;
	col_truepriv->blue_nbits_input  = calc_nbits(priv->pf.type.rgba.blue_mask);


	if (priv->pf.flags & GPF_PIPE_DF_GREYSCALE) {
		col_greypriv->shift_input = 24 - priv->pf.depth;
		priv->dounmap = GPF_color_GREY_unmappixel;

		return GGI_OK;
	}	/* if */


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

	return GGI_OK;

err2:
	free(PIPELINE_WRITEBUF(pipeline));
	PIPELINE_WRITEBUF(pipeline) = NULL;
	PIPELINE_WRITEBUFSIZE(pipeline) = 0;
err1:
	free(PIPELINE_READBUF(pipeline));
	PIPELINE_READBUF(pipeline) = NULL;
	PIPELINE_READBUFSIZE(pipeline) = 0;
err0:
	return GGI_ENOMEM;
}	/* GPF_LIBGGI_setup_input */





int GPF_LIBGGI_setup_output(gpf_handle_t handle,
			struct gpf_pipeline_item_t *pipe)
{
	struct libggigpf_priv *priv = NULL;
	struct gpf_pipeline_t *pipeline = NULL;
	color_greypriv *col_greypriv;
	color_truepriv *col_truepriv;

	int redtot = 0;
	int greentot = 0;
	int bluetot = 0;



	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(pipe != NULL);

	pipeline = handle->pipeline;
	priv = LIBGGI_PRIV(handle->opio_output);
	col_greypriv = COLOR_GREYPRIV(priv);
	col_truepriv = COLOR_TRUEPRIV(priv);


	LIB_ASSERT(pipe->mark[PIPELINEITEM_FITS][INFOLIST_INPUT] == NULL);
	LIB_ASSERT(pipe->mark[PIPELINEITEM_FITS][INFOLIST_OUTPUT] != NULL);

	memcpy(&priv->pf, &pipe->mark[PIPELINEITEM_FITS][INFOLIST_OUTPUT]->pf,
		sizeof(struct gpf_pixelformat_t));
	priv->nr = pipe->mark[PIPELINEITEM_FITS][INFOLIST_OUTPUT]->nr;



	if (!GPF_LIBGGI_perform_conversion(priv)) {
		LIB_ASSERT(pipeline->buf_conv == NULL);
		LIB_ASSERT(pipeline->buf_conv_size == 0);

		priv->doconv = GPF_LIBGGI_NoConv_output;
		return GGI_OK;
	}	/* if */

	LIB_ASSERT(pipeline->buf_conv != NULL);
	LIB_ASSERT(pipeline->buf_conv_size > 0);

	priv->doconv = GPF_LIBGGI_DoConv_output;

	if (priv->pf.flags & GPF_PIPE_DF_GREYSCALE) {
		col_greypriv->shift_output = 24 - priv->pf.depth;
		priv->domap = GPF_color_GREY_mapcolor;

		return GGI_OK;
	}	/* if */

	redtot   = calc_total(priv->pf.type.rgba.red_mask);
	greentot = calc_total(priv->pf.type.rgba.green_mask);
	bluetot  = calc_total(priv->pf.type.rgba.blue_mask);

	col_truepriv->red_map_output    = redtot - 16;
	col_truepriv->red_mask_output   = priv->pf.type.rgba.red_mask;

	col_truepriv->green_map_output  = greentot - 16;
	col_truepriv->green_mask_output = priv->pf.type.rgba.green_mask;

	col_truepriv->blue_map_output   = bluetot - 16;
	col_truepriv->blue_mask_output  = priv->pf.type.rgba.blue_mask;

	priv->domap = GPF_color_TRUE_mapcolor;

	return GGI_OK;
}	/* GPF_LIBGGI_setup_output */

