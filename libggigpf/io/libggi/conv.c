/*
 ******************************************************************************

 LIBGPF: libggi io target pre/post conversion functions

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


static ssize_t GPF_LIBGGI_DoTransfer(struct gpf_handle_opio_t *opio,
				struct gpf_pipeline_t *pipeline,
	                        struct gpf_pipeline_item_t *pipe)
{
	ssize_t rc;
	struct libggigpf_priv *priv = NULL;

	LIB_ASSERT(opio != NULL);
	LIB_ASSERT(pipeline != NULL);
	LIB_ASSERT(pipe != NULL);

	priv = LIBGGI_PRIV(opio);

	rc = priv->doconv(opio, pipeline, pipe);
	fprintf(stderr, "%s:%s:%i: rc: %i\n", DEBUG_INFO, rc);

	return rc;
}	/* GPF_LIBGGI_DoTransfer */





ssize_t GPF_LIBGGI_transfernextstreamblock_input(gpf_handle_t handle,
					struct gpf_pipeline_item_t *pipe)
{
	ssize_t rc;
	struct gpf_pipeline_t *pipeline = NULL;
	struct gpf_handle_opio_t *opio = NULL;
	struct libggigpf_priv *priv = NULL;

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(pipe != NULL);

	GPFDPRINT_TARGET("%s:%s:%i: handle: %p, pipe: %p\n",
			DEBUG_INFO, handle, pipe);

	priv = LIBGGI_PRIV(opio);

	pipeline = handle->pipeline;
	opio = handle->opio_input;

	fprintf(stderr, "read_buf: %i, write_buf: %i\n",
		pipeline->read_buf, pipeline->write_buf);

	LIB_ASSERT(PIPELINE_READBUF(pipeline) != NULL);
	LIB_ASSERT(PIPELINE_READBUFSIZE(pipeline) > 0);
	LIB_ASSERT(PIPELINE_WRITEBUF(pipeline) != NULL);
	LIB_ASSERT(PIPELINE_WRITEBUFSIZE(pipeline) > 0);

	rc = opio->read(opio,
			PIPELINE_READBUF(pipeline),
			PIPELINE_READBUFSIZE(pipeline));
	fprintf(stderr, "%s:%s:%i: rc: %i\n", DEBUG_INFO, rc);

	rc = GPF_LIBGGI_DoTransfer(opio, pipeline, pipe);
	fprintf(stderr, "%s:%s:%i: rc: %i\n", DEBUG_INFO, rc);

	return rc;
}	/* GPF_LIBGGI_transfernextstreamblock_input */



ssize_t GPF_LIBGGI_transfernextstreamblock_output(gpf_handle_t handle,
					struct gpf_pipeline_item_t *pipe)
{
	ssize_t rc;
	struct gpf_handle_opio_t *opio = NULL;
	struct gpf_pipeline_t *pipeline = NULL;

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(pipe != NULL);

	GPFDPRINT_TARGET("%s:%s:%i: handle: %p, pipe: %p\n",
			DEBUG_INFO, handle, pipe);

	pipeline = handle->pipeline;
	opio = handle->opio_output;

	fprintf(stderr, "read_buf: %i, write_buf: %i\n",
		pipeline->read_buf, pipeline->write_buf);

	LIB_ASSERT(PIPELINE_READBUF(pipeline) != NULL);
	LIB_ASSERT(PIPELINE_READBUFSIZE(pipeline) > 0);
	LIB_ASSERT(PIPELINE_WRITEBUF(pipeline) != NULL);
	LIB_ASSERT(PIPELINE_WRITEBUFSIZE(pipeline) > 0);

	rc = GPF_LIBGGI_DoTransfer(opio, pipeline, pipe);
	fprintf(stderr, "%s:%s:%i: rc: %i\n", DEBUG_INFO, rc);

	rc = opio->write(opio,
			PIPELINE_WRITEBUF(pipeline),
			PIPELINE_WRITEBUFSIZE(pipeline));
	fprintf(stderr, "%s:%s:%i: rc: %i\n", DEBUG_INFO, rc);

	return rc;
}	/* GPF_LIBGGI_transfernextstreamblock_output */




ssize_t GPF_LIBGGI_NoConv_input(struct gpf_handle_opio_t *opio,
			struct gpf_pipeline_t *pipeline,
			struct gpf_pipeline_item_t *pipe)
{
	ssize_t rc;

	LIB_ASSERT(opio != NULL);
	LIB_ASSERT(pipeline != NULL);
	LIB_ASSERT(pipe != NULL);

	LIB_ASSERT(pipeline->buf_conv == NULL);
	LIB_ASSERT(pipeline->buf_conv_size == 0);

	pipeline->buf_conv = PIPELINE_READBUF(pipeline);
	pipeline->buf_conv_size = PIPELINE_READBUFSIZE(pipeline);

	rc = pipeline->write(pipeline, 1 /* realloc */);
	fprintf(stderr, "%s:%s:%i: rc: %i\n", DEBUG_INFO, rc);

	return rc;
}	/* GPF_LIBGGI_NoConv_input */


ssize_t GPF_LIBGGI_NoConv_output(struct gpf_handle_opio_t *opio,
			struct gpf_pipeline_t *pipeline,
			struct gpf_pipeline_item_t *pipe)
{
	ssize_t rc;

	LIB_ASSERT(opio != NULL);
	LIB_ASSERT(pipeline != NULL);
	LIB_ASSERT(pipe != NULL);

	LIB_ASSERT(pipeline->buf_conv == NULL);
	LIB_ASSERT(pipeline->buf_conv_size == 0);

	pipeline->buf_conv = PIPELINE_WRITEBUF(pipeline);
	pipeline->buf_conv_size = PIPELINE_WRITEBUFSIZE(pipeline);

	rc = pipeline->read(pipeline, 1 /* cache */);
	fprintf(stderr, "%s:%s:%i: rc: %i\n", DEBUG_INFO, rc);

	return rc;
}	/* GPF_LIBGGI_NoConv_output */





ssize_t GPF_LIBGGI_DoConv_input(struct gpf_handle_opio_t *opio,
			struct gpf_pipeline_t *pipeline,
			struct gpf_pipeline_item_t *pipe)
{
	struct libggigpf_priv *priv = NULL;
	ssize_t readbytes;
	ssize_t writebytes;
	ssize_t conv_bytes;

	LIB_ASSERT(pipeline != NULL);
	LIB_ASSERT(pipe != NULL);

	priv = LIBGGI_PRIV(opio);

	LIB_ASSERT(pipeline->buf_conv != NULL);
	LIB_ASSERT(pipeline->buf_conv_size > 0);

	conv_bytes = 0;
#if 0
	while ((readbytes = pipeline->read(pipeline, 1 /* cache */)) > 0) {
		LIB_ASSERT(readbytes == pipeline->buf_conv_size);

		priv->dounmap(priv, pipeline->buf_conv,
				priv->input_data_size,
				pipeline->buf_conv_size);

		writebytes = pipeline->write(pipeline, 1 /* realloc */);
		LIB_ASSERT(writebytes == pipeline->buf_conv_size);

		conv_bytes += writebytes;
	}	/* while */
#endif

	return conv_bytes;
}	/* GPF_LIBGGI_DoConv_input */



ssize_t GPF_LIBGGI_DoConv_output(struct gpf_handle_opio_t *opio,
			struct gpf_pipeline_t *pipeline,
			struct gpf_pipeline_item_t *pipe)
{
	struct libggigpf_priv *priv = NULL;
	ssize_t readbytes;
	ssize_t writebytes;
	ssize_t conv_bytes;

	LIB_ASSERT(pipeline != NULL);
	LIB_ASSERT(pipe != NULL);

	priv = LIBGGI_PRIV(opio);

	LIB_ASSERT(pipeline->buf_conv != NULL);
	LIB_ASSERT(pipeline->buf_conv_size > 0);

	conv_bytes = 0;
#if 0
	while ((readbytes = pipeline->read(pipeline, 1 /* cache */)) > 0) {
		LIB_ASSERT(readbytes == pipeline->buf_conv_size);

		priv->domap(priv, pipeline->buf_conv,
				pipeline->buf_conv_size,
				priv->output_data_size);

		writebytes = pipeline->write(pipeline, 1 /* realloc */);
		LIB_ASSERT(writebytes == pipeline->buf_conv_size);

		conv_bytes += writebytes;
	}	/* while */
#endif

	return conv_bytes;
}	/* GPF_LIBGGI_DoConv_output */

