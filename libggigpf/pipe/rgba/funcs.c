/*
 ******************************************************************************

 LIBGPF: rgba io pipe functions

 Copyright (C) 2001-2002 Christoph Egger	[Christoph_Egger@t-online.de]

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


ssize_t GPF_RGBA_transfernextstreamblock(gpf_handle_t handle,
				struct gpf_pipeline_item_t *pipe,
				size_t transfer_size)
{
	struct gpf_pipeline_t *pipeline;
	struct rgbagpf_priv *priv;
	size_t data_size;
	size_t writesize;
	void *buf_tmp;
	ssize_t rc;


	pipeline = handle->pipeline;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RGBA_PRIV(pipe);


	LIB_ASSERT(pipe->prev != NULL);

	pipe->width = pipe->prev->width;
	pipe->height = pipe->prev->height;

	/* the amount of memory, that we have to transfer */
	data_size = PIPE_READBUFSIZE(pipe);
	LIB_ASSERT(data_size > 0);

	/* The size to make the conversion possible */
	if (pipe->buf_conv_size != sizeof(ggi_color)) {
		pipe->buf_conv_size = sizeof(ggi_color);

		buf_tmp = realloc(pipe->buf_conv, pipe->buf_conv_size);
		if (buf_tmp == NULL) {
			rc = GGI_ENOMEM;
			goto err0;
		}	/* if */
		pipe->buf_conv = buf_tmp;
	}	/* if */

#if 0
	writesize = pipe->width * pipe->height * ByPP(priv->pf_output.size);
#else
	writesize = pipe->width * ByPP(priv->pf_output.size);
#endif

	LIB_ASSERT(PIPE_READBUFSIZE(pipe) >= priv->input_data_size);

	if (PIPE_WRITEBUFSIZE(pipe) != writesize) {
		buf_tmp = realloc(PIPE_WRITEBUF(pipe), writesize);
		if (buf_tmp == NULL) {
			rc = GGI_ENOMEM;
			goto err1;
		}	/* if */
		PIPE_WRITEBUF(pipe) = buf_tmp;
		PIPE_WRITEBUFSIZE(pipe) = writesize;
	}	/* if */


	GPFDPRINT_PIPE("%s:%s:%i: input/output buf-size (%i, %i), "
			"priv->io_data_size (%i, %i), writesize (%i)\n",
			DEBUG_INFO,
			PIPE_READBUFSIZE(pipe),
			PIPE_WRITEBUFSIZE(pipe),
			priv->input_data_size,
			priv->output_data_size,
			writesize);


	rc = priv->doconversion(pipeline, pipe,	writesize);

	if (rc < 0) {
		GPFDPRINT_PIPE("%s:%s:%i: error after conversion - rc: %i\n",
				DEBUG_INFO, rc);
	}	/* if */

	if (rc == 0) {
		/* Get more data from input */
		handle->pipe_index = handle->pipe_index->prev;
	} else {
		/* Proceed to next pipe */
		handle->pipe_index = handle->pipe_index->next;
	}	/* if */

	return rc;

err1:
	free(PIPE_WRITEBUF(pipe));
	PIPE_WRITEBUF(pipe) = NULL;
	PIPE_WRITEBUFSIZE(pipe) = 0;
err0:
	free(pipe->buf_conv);
	pipe->buf_conv = NULL;
	pipe->buf_conv_size = 0;
	return rc;
}	/* GPF_RGBA_transfernextstreamnextblock */



int GPF_RGBA_getformat(struct gpf_pipeline_item_t *pipe,
			struct gpf_pipeline_item_t *from_pipe,
			int chain)
{
	struct rgbagpf_priv *priv;

	priv = RGBA_PRIV(pipe);

	switch (chain) {
	case INFOLIST_INPUT:
		GPFDPRINT_PIPE("%s:%s:%i: get the format description for the output\n",
				DEBUG_INFO);

		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT) == NULL);
		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT) != NULL);

		memcpy(&priv->pf_output,
			&(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT)->pf),
			sizeof(struct gpf_pixelformat_t));

		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT)->memory_usage > 0);
		priv->output_data_size =
			PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT)->memory_usage;
		return GGI_OK;

	case INFOLIST_OUTPUT:
		GPFDPRINT_PIPE("%s:%s:%i: get the format description for the input\n",
				DEBUG_INFO);

		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT) != NULL);
		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT) == NULL);

		memcpy(&priv->pf_input,
			&(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT)->pf),
			sizeof(struct gpf_pixelformat_t));

		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT)->memory_usage > 0);
		priv->input_data_size =
			PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT)->memory_usage;
		return GGI_OK;

	}	/* switch */

	return GGI_ENODEVICE;
}	/* GPF_RGBA_getformat */

