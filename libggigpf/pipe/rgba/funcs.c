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


ssize_t GPF_RGBA_transfernextstreamblock(gpf_handle_t handle,
				struct gpf_pipeline_item_t *pipe)
{
	struct gpf_pipeline_t *pipeline;
	struct rgbagpf_priv *priv;
	size_t data_size;
	void *buf_tmp;
	int rc;


	pipeline = handle->pipeline;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RGBA_PRIV(pipe);

	GPFDPRINT_PIPE("%s:%s:%i: ok, stream is not stopped, so proceed\n",
			DEBUG_INFO);


	/* the amount of memory, that we have to transfer */
	data_size = pipeline->buf_size[pipeline->read_buf];
	LIB_ASSERT(data_size > 0);

	/* The size to make the conversion possible */
	if (priv->input_data_size > priv->output_data_size) {
		pipeline->buf_conv_size = priv->input_data_size;
	} else {
		pipeline->buf_conv_size = priv->output_data_size;
	}	/* if */

	buf_tmp = realloc(pipeline->buf_conv, pipeline->buf_conv_size);
	if (buf_tmp == NULL) {
		rc = GGI_ENOMEM;
		return rc;
	}	/* if */
	pipeline->buf_conv = buf_tmp;


	LIB_ASSERT(pipeline->buf_size[pipeline->read_buf]
			>= priv->input_data_size);

#warning Downsize the write buffer to data_size, if GPF_PIPE_OPT4MEMORY flag is set
	if (pipeline->buf_size[pipeline->write_buf] < data_size) {
		buf_tmp = realloc(pipeline->buf[pipeline->write_buf],
				data_size);
		if (buf_tmp == NULL) {
			rc = GGI_ENOMEM;
			return rc;
		}	/* if */
		pipeline->buf[pipeline->write_buf] = buf_tmp;
		pipeline->buf_size[pipeline->write_buf] = data_size;
	}	/* if */


	GPFDPRINT_PIPE("%s:%s:%i: input/output buf-size (%i), "
			"used buf_size (%i)\n",
			DEBUG_INFO,
			priv->input_data_size,
			priv->output_data_size,
			data_size);


	rc = priv->doconversion(pipeline, pipe,	data_size);

	if (rc != GGI_OK) {
		GPFDPRINT_PIPE("%s:%s:%i: error after conversion - rc: %i\n",
				DEBUG_INFO, rc);
	}	/* if */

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

