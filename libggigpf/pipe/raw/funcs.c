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
					struct gpf_pipeline_item_t *prev_pipe,
					struct gpf_pipeline_item_t *curr_pipe,
					struct gpf_pipeline_item_t *next_pipe)
{
	struct gpf_pipeline_t *pipeline = NULL;
	struct rawgpf_priv *priv;
	size_t buf_size;
	int rc;


	pipeline = handle->pipeline;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RAW_PRIV(curr_pipe);

	GPFDPRINT_PIPE("%s:%s:%i: ok, stream is not stopped, so proceed\n",
			DEBUG_INFO);

#warning Reallocate Buffer-Sizes, when GPF_PIPE_OPT4MEMORY flag is set

	buf_size = curr_pipe->input->buf_size;

	LIB_ASSERT(curr_pipe->input->buf_size == curr_pipe->output->buf_size);
	LIB_ASSERT(pipeline->buf0_size >= buf_size);
	LIB_ASSERT(pipeline->buf1_size >= buf_size);

	if (curr_pipe->input->buf_size > curr_pipe->output->buf_size) {
		buf_size = curr_pipe->output->buf_size;
	}	/* if */
	if (curr_pipe->output->buf_size < curr_pipe->output->buf_size) {
		buf_size = curr_pipe->input->buf_size;
	}	/* if */

	GPFDPRINT_PIPE("%s:%s:%i: input/output buf-size (%i), "
			"used buf_size (%i)\n",
			DEBUG_INFO,
			curr_pipe->input->buf_size,
			curr_pipe->output->buf_size,
			buf_size);


	rc = pipeline->read(pipeline, prev_pipe, curr_pipe,
				buf_size);

	if (rc != GGI_OK) {
		GPFDPRINT_PIPE("%s:%s:%i: leave after reading - rc: %i\n",
				DEBUG_INFO, rc);
		return rc;
	}	/* if */

	rc = pipeline->write(pipeline, curr_pipe, next_pipe,
				buf_size);

	if (rc != GGI_OK) {
		GPFDPRINT_PIPE("%s:%s:%i: leave after writing - rc: %i\n",
				DEBUG_INFO, rc);
	}	/* if */

	return rc;
}	/* GPF_RAW_transfernextstreamblock */
