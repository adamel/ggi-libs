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
					struct gpf_pipeline_item_t *prev,
					struct gpf_pipeline_item_t *curr,
					struct gpf_pipeline_item_t *next)
{
	struct gpf_pipeline_t *pipeline = NULL;
	struct gpf_pipeline_item_t *pipe = NULL;
	struct rawgpf_priv *priv;
	size_t buf_size;
	int rc;


	pipe = curr;
	pipeline = handle->pipeline;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RAW_PRIV(pipe);

	GPFDPRINT_PIPE("%s:%s:%i: ok, stream is not stopped, so proceed\n",
			DEBUG_INFO);

#warning Reallocate Buffer-Sizes, when GPF_PIPE_OPT4MEMORY flag is set

	buf_size = pipe->input->buf_size;

	LIB_ASSERT(pipe->input->buf_size == pipe->output->buf_size);
	LIB_ASSERT(pipeline->buf0_size >= buf_size);
	LIB_ASSERT(pipeline->buf1_size >= buf_size);

	if (pipe->input->buf_size > pipe->output->buf_size) {
		buf_size = pipe->output->buf_size;
	}	/* if */
	if (pipe->output->buf_size < pipe->output->buf_size) {
		buf_size = pipe->input->buf_size;
	}	/* if */

	GPFDPRINT_PIPE("%s:%s:%i: input/output buf-size (%i), "
			"used buf_size (%i)\n",
			DEBUG_INFO,
			pipe->input->buf_size,
			pipe->output->buf_size,
			buf_size);


	rc = pipeline->read(handle, handle->opio_input,
				pipeline->buf[pipeline->read_buf],
				pipeline->width, pipeline->height,
				buf_size);

	if (rc != GGI_OK) {
		GPFDPRINT_PIPE("%s:%s:%i: leave after reading - rc: %i\n",
				DEBUG_INFO, rc);
		return rc;
	}	/* if */

	if (handle->pipe->buf_input != handle->pipe->buf_output) {
		memcpy(handle->pipe->buf_output,
			handle->pipe->buf_input, buf_size);
	}	/* if */

	rc = pipeline->write(handle, handle->opio_output,
				pipeline->buf[pipeline->write_buf],
				pipeline->width, pipeline->height,
				buf_size);

	if (rc != GGI_OK) {
		GPFDPRINT_PIPE("%s:%s:%i: leave after writing - rc: %i\n",
				DEBUG_INFO, rc);
	}	/* if */

	return rc;
}	/* GPF_RAW_transfernextstreamblock */
