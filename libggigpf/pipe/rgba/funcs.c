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


int GPF_RGBA_startstream(gpf_handle_t handle)
{
	struct rgbagpf_priv *priv;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RGBA_PRIV(handle);

	if (gpfIsEOF(handle)) {
		GPFDPRINT_PIPE("%s:%s:%i: stream is at the end - don't start it\n",
				DEBUG_INFO);
		gpfStopStream(handle);
	} else {
		handle->started = 1;
		GPFDPRINT_PIPE("%s:%s:%i: stream started\n",
				DEBUG_INFO);
	}	/* if */

	return GGI_OK;
}	/* GPF_RGBA_startstream */


int GPF_RGBA_stopstream(gpf_handle_t handle)
{
	struct rgbagpf_priv *priv;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RGBA_PRIV(handle);

	handle->started = 0;
	GPFDPRINT_PIPE("%s:%s:%i: stream stopped\n",
			DEBUG_INFO);

	return GGI_OK;
}	/* GPF_RGBA_stopstream */


int GPF_RGBA_feof(gpf_handle_t handle)
{
	struct rgbagpf_priv *priv;
	int is_eof;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RGBA_PRIV(handle);

	is_eof = handle->opio_input->opproto->feof(handle,
					handle->opio_input);
	GPFDPRINT_PIPE("%s:%s:%i: input stream is %s\n",
			DEBUG_INFO, (is_eof) ? "eof" : "not eof");
	if (is_eof) return is_eof;

	is_eof = handle->opio_output->opproto->feof(handle,
					handle->opio_output);
	GPFDPRINT_PIPE("%s:%s:%i: output stream is %s\n",
			DEBUG_INFO, (is_eof) ? "eof" : "not eof");
	if (is_eof) return is_eof;

	GPFDPRINT_PIPE("%s:%s:%i: no stream is eof\n",
			DEBUG_INFO);
	return 0;
}	/* GPF_RGBA_feof */


int GPF_RGBA_donextstreamdatablock(gpf_handle_t handle,
                                gpfIndicatorCallback cbI)
{
	struct rgbagpf_priv *priv;
	size_t buf_size;
	int rc;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RGBA_PRIV(handle);

	if (gpfIsEOF(handle)) gpfStopStream(handle);
	if (gpfIsStopped(handle)) return GGI_OK;

	GPFDPRINT_PIPE("%s:%s:%i: ok, stream is not stopped, so proceed\n",
			DEBUG_INFO);

	buf_size = handle->pipe->buf_input_size;
	if (handle->pipe->buf_input_size > handle->pipe->buf_output_size) {
		buf_size = handle->pipe->buf_output_size;
	}	/* if */
	if (handle->pipe->buf_input_size < handle->pipe->buf_output_size) {
		buf_size = handle->pipe->buf_input_size;
	}	/* if */

	GPFDPRINT_PIPE("%s:%s:%i: input/output buf-size (%i), "
			"used buf_size (%i)\n",
			DEBUG_INFO,
			handle->pipe->buf_input_size,
			handle->pipe->buf_output_size,
			buf_size);


	rc = handle->opio_input->read(handle, handle->opio_input,
				handle->pipe->buf_input,
				buf_size);

	if (rc != GGI_OK) {
		GPFDPRINT_PIPE("%s:%s:%i: error after reading - rc: %i\n",
				DEBUG_INFO, rc);
		return rc;
	}	/* if */


	rc = priv->doconversion(handle,
			handle->pipe->buf_input,
			handle->pipe->buf_output,
			buf_size);

	if (rc != GGI_OK) {
		GPFDPRINT_PIPE("%s:%s:%i: error after conversion - rc: %i\n",
				DEBUG_INFO, rc);
	}	/* if */


	if (handle->pipe->buf_input != handle->pipe->buf_output) {
		memcpy(handle->pipe->buf_output,
			handle->pipe->buf_input, buf_size);
	}	/* if */

	rc = handle->opio_output->write(handle, handle->opio_output,
				handle->pipe->buf_output,
				buf_size);

	if (rc != GGI_OK) {
		GPFDPRINT_PIPE("%s:%s:%i: error after writing - rc: %i\n",
				DEBUG_INFO, rc);
	}	/* if */

	return rc;
}	/* GPF_RGBA_donextstreamdatablock */
