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


int GPF_LIBGGI_open(struct gpf_handle_opio_t *opio)
{
	int rc;
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);


	rc = opio->opproto->open(opio, 0);

	/* Probably you wanna add an option,
	 * which allows you to choose between the
	 * visible and the virtual visual size...
	 */
	opio->pipe->width = priv->mode.virt.x;
	opio->pipe->height = priv->mode.virt.y;
	opio->pipe->depth = GT_DEPTH(priv->mode.graphtype);
	opio->pipe->size = GT_SIZE(priv->mode.graphtype);

	return rc;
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


	if (LIBGPF_IO_ISINPUT(opio)) {
		int rc;

		rc = ggiSetReadFrame(priv->vis, num_frame);
		ggiSetDisplayFrame(priv->vis, num_frame);
		if (rc == GGI_OK) opio->cur_frame = num_frame;
		return rc;
	}	/* if */

	if (LIBGPF_IO_ISOUTPUT(opio)) {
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


	if (LIBGPF_IO_ISINPUT(opio)) {
		*num_frame = ggiGetReadFrame(priv->vis);
		LIB_ASSERT(*num_frame == opio->cur_frame);
		return (*num_frame > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	if (LIBGPF_IO_ISOUTPUT(opio)) {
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
		if ((GT_SCHEME(priv->mode.graphtype) & GT_PALETTE)
		   || (GT_SCHEME(priv->mode.graphtype) & GT_STATIC_PALETTE))
		{
			/* perform conversion */
			return 1;
		}	/* if */

		/* no conversion */
		return 0;
	case 1:
		/* perform conversion */
		return 1;
	}	/* switch */

	LIB_ASSERT(priv->nr < 2);
	return 0;
}	/* GPF_LIBGGI_perform_conversion */







int GPF_LIBGGI_setup_input(gpf_handle_t handle,
			struct gpf_pipeline_item_t *pipe)
{
	char *buf;
	size_t data_size;
	struct libggigpf_priv *priv = NULL;
	struct gpf_pipeline_t *pipeline = NULL;


	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(pipe != NULL);

	pipeline = handle->pipeline;
	priv = LIBGGI_PRIV(handle->opio_input);


	LIB_ASSERT(PIPELINE_READBUF(pipeline) == NULL);
	LIB_ASSERT(PIPELINE_WRITEBUF(pipeline) == NULL);

	LIB_ASSERT(pipe->width > 0);
	LIB_ASSERT(pipe->height > 0);

	LIB_ASSERT(PIPELINEITEM_MARK(pipe, INFOLIST_INPUT) != NULL);
	LIB_ASSERT(PIPELINEITEM_MARK(pipe, INFOLIST_OUTPUT) == NULL);

	memcpy(&priv->pf, &PIPELINEITEM_MARK(pipe, INFOLIST_INPUT)->pf,
		sizeof(struct gpf_pixelformat_t));
	priv->nr = PIPELINEITEM_MARK(pipe, INFOLIST_INPUT)->nr;


	data_size = pipe->width * pipe->height * ByPP(priv->pf.size);
	LIB_ASSERT(data_size > 0);

	/* the amount of memory, that we have to transfer */
	buf = calloc(1, data_size);
	if (!buf) {
		GPFDPRINT_TARGET("%s:%s:%i: memory allocation failed\n",
				DEBUG_INFO);
		goto err0;
	}	/* if */

	PIPELINE_READBUF(pipeline) = buf;
	PIPELINE_READBUFSIZE(pipeline) = data_size;

	buf = calloc(1, data_size);
	if (!buf) {
		GPFDPRINT_TARGET("%s:%s:%i: memory allocation failed\n",
				DEBUG_INFO);
		goto err1;
	}	/* if */

	PIPELINE_WRITEBUF(pipeline) = buf;
	PIPELINE_WRITEBUFSIZE(pipeline) = data_size;

	LIB_ASSERT(pipeline->buf_conv == NULL);
	LIB_ASSERT(pipeline->buf_conv_size == 0);

	if (!GPF_LIBGGI_perform_conversion(priv)) {
		GPFDPRINT_TARGET("%s:%s:%i: perform no conversion\n",
				DEBUG_INFO);
		priv->doconv = 0;
		return GGI_OK;
	}	/* if */

	GPFDPRINT_TARGET("%s:%s:%i: conversion enabled\n",
			DEBUG_INFO);
	priv->doconv = 1;
	return GGI_OK;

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

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(pipe != NULL);

	pipeline = handle->pipeline;
	priv = LIBGGI_PRIV(handle->opio_output);


	LIB_ASSERT(PIPELINEITEM_MARK(pipe, INFOLIST_INPUT) == NULL);
	LIB_ASSERT(PIPELINEITEM_MARK(pipe, INFOLIST_OUTPUT) != NULL);

	memcpy(&priv->pf, &PIPELINEITEM_MARK(pipe, INFOLIST_OUTPUT)->pf,
		sizeof(struct gpf_pixelformat_t));
	priv->nr = PIPELINEITEM_MARK(pipe, INFOLIST_OUTPUT)->nr;


	if (!GPF_LIBGGI_perform_conversion(priv)) {
		GPFDPRINT_TARGET("%s:%s:%i: perform no conversion\n",
				DEBUG_INFO);
		priv->doconv = 0;
		return GGI_OK;
	}	/* if */

	GPFDPRINT_TARGET("%s:%s:%i: conversion enabled\n",
			DEBUG_INFO);
	priv->doconv = 1;

	return GGI_OK;
}	/* GPF_LIBGGI_setup_output */



int GPF_LIBGGI_getformat(struct gpf_pipeline_item_t *pipe,
			struct gpf_pipeline_item_t *from_pipe,
			int chain)
{
	GPFDPRINT_TARGET("%s:%s:%i: no rely on \"foreign\" format descriptions\n",
			DEBUG_INFO);

	/* the libggi target is no GPF_PIPE_DF_ALLVARIANTS flag.
	 * So we only implement this as a dummy function to avoid
	 * a crash in the pipeline management.
	 */

	return GGI_OK;
}	/* GPF_LIBGGI_getformat */
