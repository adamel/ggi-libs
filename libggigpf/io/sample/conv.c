/*
 ******************************************************************************

 LIBGPF: <sample> io target pre/post conversion functions

 Copyright (C) 2002 <Author>     [<you@there.com>]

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

#include "<sample>_gpf.h"


ssize_t GPF_<sample>_transfernextstreamblock_input(gpf_handle_t handle,
					struct gpf_pipeline_item_t *pipe,
					size_t transfer_size)
{
	ssize_t rc;
	struct gpf_pipeline_t *pipeline = NULL;
	struct gpf_handle_opio_t *opio = NULL;
	struct <sample>gpf_priv *priv = NULL;

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(pipe != NULL);

	GPFDPRINT_TARGET("%s:%s:%i: handle: %p, pipe: %p\n",
			DEBUG_INFO, handle, pipe);

	pipeline = handle->pipeline;
	opio = handle->opio_input;
	priv = <sample>_PRIV(opio);

	LIB_ASSERT(PIPE_READBUF(pipe) != NULL);
	LIB_ASSERT(PIPE_READBUFSIZE(pipe) > 0);
	LIB_ASSERT(PIPE_WRITEBUF(pipe) != NULL);
	LIB_ASSERT(PIPE_WRITEBUFSIZE(pipe) > 0);

	LIB_ASSERT(pipe->buf_conv == NULL);
	LIB_ASSERT(pipe->buf_conv_size == 0);
	pipe->buf_conv = PIPE_READBUF(pipe);
	pipe->buf_conv_size = PIPE_READBUFSIZE(pipe);

	rc = opio->read(opio,
			PIPE_READBUF(pipe),
			PIPE_READBUFSIZE(pipe));
	if (rc == 0) {
		handle->pipe_index = NULL;
		pipe->buf_conv = NULL;
		pipe->buf_conv_size = 0;
		return rc;
	}	/* if */
	GPFDPRINT_TARGET("%s:%s:%i: rc: %i\n", DEBUG_INFO, rc);

	rc = pipeline->write(pipe, 1 /* realloc */);
	GPFDPRINT_TARGET("%s:%s:%i: rc: %i\n", DEBUG_INFO, rc);

	pipe->buf_conv = NULL;
	pipe->buf_conv_size = 0;
	handle->pipe_index = handle->pipe_index->next;
	LIB_ASSERT(pipe->next != NULL);
	PIPE_READBUFPOS(pipe->next) = 0;
	PIPE_WRITEBUFPOS(pipe) = 0;

	return rc;
}	/* GPF_<sample>_transfernextstreamblock_input */



ssize_t GPF_<sample>_transfernextstreamblock_output(gpf_handle_t handle,
					struct gpf_pipeline_item_t *pipe,
					size_t transfer_size)
{
	ssize_t sum;
	ssize_t rc;
	struct gpf_handle_opio_t *opio = NULL;
	struct gpf_pipeline_t *pipeline = NULL;
	struct <sample>gpf_priv *priv = NULL;

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(pipe != NULL);

	GPFDPRINT_TARGET("%s:%s:%i: handle: %p, pipe: %p\n",
			DEBUG_INFO, handle, pipe);

	pipeline = handle->pipeline;
	opio = handle->opio_output;
	priv = <sample>_PRIV(opio);

	LIB_ASSERT(PIPE_READBUF(pipe) != NULL);
	LIB_ASSERT(PIPE_READBUFSIZE(pipe) > 0);

	if (pipe->buf_conv_size != PIPE_READBUFSIZE(pipe)) {
		void *buf_tmp;

		buf_tmp = realloc(pipe->buf_conv,
			PIPE_READBUFSIZE(pipe));
		if (!buf_tmp) {
		free(pipe->buf_conv);
			pipe->buf_conv = NULL;
			pipe->buf_conv_size = 0;
			return GGI_ENOMEM;
		}	/* if */
		pipe->buf_conv = buf_tmp;
		pipe->buf_conv_size = PIPE_READBUFSIZE(pipe);
	}	/* if */

	sum = 0;
	do {
		rc = pipeline->read(pipe, pipe->buf_conv_size, 1 /* cache */);
		if (rc == 0) {
			PIPE_READBUFPOS(pipe) = 0;
			handle->pipe_index = handle->pipe_index->prev;
			return sum;
		}	/* if */

		GPFDPRINT_TARGET("%s:%s:%i: rc: %i\n", DEBUG_INFO, rc);

		rc = opio->write(opio,
				pipe->buf_conv,
				pipe->buf_conv_size);
		GPFDPRINT_TARGET("%s:%s:%i: rc: %i\n", DEBUG_INFO, rc);
		sum += rc;
	} while (rc > 0);

	PIPE_READBUFPOS(pipe) = 0;
	handle->pipe_index = handle->pipe_index->next;
	return sum;
}	/* GPF_<sample>_transfernextstreamblock_output */





#warning Add your own conversion routines here, you defined in <sample>_gpf.h


/* These two conversion functions are only implementation examples!
 * Change them to your own needs.
 * See the <sample>_gpf.h file for the prototype declaration.
 */

ssize_t GPF_<sample>_conv_<func1>(struct <sample>gpf_priv *priv,
                        void *buf_in, void *buf_out,
                        size_t size_in, size_t size_out)
{
	ssize_t rc = 0;
	size_t conv_bytes;
	char *bufc_in;
	short *bufc_out;

	bufc_in = (char *)buf_in;
	bufc_out = (short *)buf_out;

	LIB_ASSERT(size_in == size_out * 2);

	conv_bytes = size_out;
	while (conv_bytes--) {
		bufc_out[0] = bufc_in[0] << 8 | bufc_in[0];
		bufc_in++;
		bufc_out++;
	}	/* while */

	rc = size_out - conv_bytes;
	return rc;
}	/* GPF_<sample>_conv_<func1> */


ssize_t GPF_<sample>_conv_<func2>(struct <sample>gpf_priv *priv,
			void *buf_in, void *buf_out,
			size_t size_in, size_t size_out)
{
	ssize_t rc = 0;
	size_t conv_bytes;
	short *bufc_in;
	char *bufc_out;

	bufc_in = (short *)buf_in;
	bufc_out = (char *)buf_out;

	LIB_ASSERT(size_in == size_out * 2);

	conv_bytes = size_out;
	while (conv_bytes--) {
		bufc_out[0] = bufc_in[0] >> 8;
		bufc_in++;
		bufc_out++;
	}	/* while */

	rc = size_out - conv_bytes;
	return rc;
}	/* GPF_<sample>_conv_<func2> */
