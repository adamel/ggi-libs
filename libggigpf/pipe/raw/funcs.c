/*
 ******************************************************************************

 LIBGPF: raw io pipe functions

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

#include "raw_gpf.h"


ssize_t GPF_RAW_transfernextstreamblock(gpf_handle_t handle,
					struct gpf_pipeline_item_t *pipe)
{
	struct gpf_pipeline_t *pipeline = NULL;
	struct rawgpf_priv *priv;
	size_t data_size;
	void *buf_tmp;
	int rc;


	pipeline = handle->pipeline;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RAW_PRIV(pipe);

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


	rc = pipeline->read(pipeline, 1 /* cache */);
	if (rc != GGI_OK) {
		GPFDPRINT_PIPE("%s:%s:%i: leave after reading - rc: %i\n",
				DEBUG_INFO, rc);
		return rc;
	}	/* if */

	rc = pipeline->write(pipeline, 1 /* realloc */);
	if (rc != GGI_OK) {
		GPFDPRINT_PIPE("%s:%s:%i: leave after writing - rc: %i\n",
				DEBUG_INFO, rc);
	}	/* if */

	return rc;
}	/* GPF_RAW_transfernextstreamblock */



int GPF_RAW_setup(gpf_handle_t handle,
		struct gpf_pipeline_item_t *pipe)
{

	/* nothing to do here */

	return GGI_OK;
}	/* GPF_RAW_setup */
