/*
 ******************************************************************************

 LIBGPF: pipe functions

 Copyright (C) 2001 Christoph Egger   [Christoph_Egger@t-online.de]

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

#include <ggi/internal/gpf.h>
#include <ggi/internal/gpf_internal.h>
#include <ggi/internal/gpf_debug.h>

#include <stdlib.h>
#include <string.h>


static int _gpfCheckPipe(gpf_handle_t handle, char **pipe_modul)
{
	LIB_ASSERT(pipe_modul != NULL);
	LIB_ASSERT(pipe_modul[0] == NULL);

	/* figure out, which conversion sublib fits
	 */
	pipe_modul[0] = "pipe-raw";

	return GGI_OK;
}	/* _gpfCheckPipe */



static int _gpfGetBufAddr(gpf_handle_t handle)
{
	struct gpf_handle_pipe_t *pipe = NULL;
	int rc = GGI_OK;
	int i;

	GPFDPRINT_CORE("%s:%s:%i: called\n", DEBUG_INFO);

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(handle->opio_input != NULL);
	LIB_ASSERT(handle->opio_output != NULL);

	pipe = handle->pipe;

	pipe->buf_input = NULL;
	pipe->buf_input_size = 0;
	pipe->input_flags = 0;

	pipe->buf_output = NULL;
	pipe->buf_output_size = 0;
	pipe->output_flags = 0;

	/* Ask output target for a buffer address to write to.
	 */
	pipe->buf_output = handle->opio_output->pipe_query(handle,
				handle->opio_output,
				&pipe->buf_output_size,
				&pipe->output_flags);

	if (pipe->buf_output != NULL) {
		/* we got a buffer address from the
		 * output target
		 *
		 * So we check, if the input target accepts the address.
		 */
		rc = handle->opio_input->pipe_check(handle,
				handle->opio_input,
				&pipe->buf_output,
				pipe->buf_output_size,
				&pipe->input_flags);

		if (rc == GGI_OK) {
			/* Input accepts buffer address
			 * This is the ideomatic way!
			 */

			pipe->buf_input = pipe->buf_output;
			pipe->buf_input_size = pipe->buf_output_size;
			pipe->input_flags = pipe->output_flags;

			return GGI_OK;
		} else {
			goto query_input_target4buffer;
		}	/* if */

	} else {

query_input_target4buffer:

		/* Ask input target for a buffer address to read from.
		 */
		pipe->buf_input = handle->opio_input->pipe_query(handle,
				handle->opio_input,
				&pipe->buf_input_size,
				&pipe->input_flags);

		if (pipe->buf_input != NULL) {
			/* we got a buffer address from the
			 * output target
			 *
			 * So we check, if the output target
			 * accepts the address.
			 */
			rc = handle->opio_output->pipe_check(handle,
					handle->opio_output,
					&pipe->buf_input,
					pipe->buf_input_size,
					&pipe->output_flags);
			if (rc == GGI_OK) {
				/* Input accepts buffer address
				 */

				pipe->buf_output = pipe->buf_input;
				pipe->buf_output_size = pipe->buf_input_size;
				pipe->output_flags = pipe->input_flags;

				return GGI_OK;
			} else {
				goto alloc_output_buffer;
			}	/* if */
		} else {

			/* we make three attempts before failing
			 */
			for (i = 0; i < 3; i++) {
				LIB_ASSERT(pipe->buf_input_size > 0);
				pipe->buf_input = calloc(1,
							pipe->buf_input_size);
				if (!pipe->buf_input) {
					/* not enough memory */
					if (pipe->input_flags &
						 GPF_PIPE_BUFSIZE_MAYSMALLER) {
#warning Downsize buffer more efficiently
						pipe->buf_input_size--;
						continue;
					} else {
						/* fail */
						return GGI_ENOMEM;
					}	/* if */
				}	/* if */

				rc = handle->opio_input->pipe_check(handle,
						handle->opio_input,
						&pipe->buf_input,
						pipe->buf_input_size,
						&pipe->input_flags);

				if (rc == GGI_OK) {
					/* success */
					break;
				}	/* if */

				rc = GGI_ENOMEM;
			}	/* for */

			if (rc != GGI_OK) {
				return rc;
			}	/* if */	

			if (pipe->buf_output != NULL) {
				return GGI_OK;
			}	/* if */

			rc = handle->opio_output->pipe_check(handle,
					handle->opio_output,
					&pipe->buf_input,
					pipe->buf_input_size,
					&pipe->output_flags);

			if (rc == GGI_OK) {
				pipe->buf_output = pipe->buf_input;
				pipe->buf_output_size = pipe->buf_input_size;
				return GGI_OK;
			}	/* if */

alloc_output_buffer:
			/* we make three attempts before failing
			 */
			for (i = 0; i < 3; i++) {
				LIB_ASSERT(pipe->buf_output_size > 0);
				pipe->buf_output = calloc(1,
						pipe->buf_output_size);
				if (!pipe->buf_output) {
					/* not enough memory */
					if (pipe->output_flags &
						 GPF_PIPE_BUFSIZE_MAYSMALLER) {
#warning Downsize buffer more efficiently
						pipe->buf_output_size--;
						continue;
					} else {
						/* fail */
						return GGI_ENOMEM;
					}	/* if */
				}	/* if */

				rc = handle->opio_input->pipe_check(handle,
						handle->opio_output,
						&pipe->buf_output,
						pipe->buf_output_size,
						&pipe->output_flags);

				if (rc == GGI_OK) {
					/* success */
					break;
				}	/* if */

				rc = GGI_ENOMEM;
			}	/* for */

			if (rc != GGI_OK) {
				if (pipe->buf_input) free(pipe->buf_input);
				return rc;
			}	/* if */	

			LIB_ASSERT(rc == GGI_OK);
			return GGI_OK;
		}	/* if */
	}	/* if */

	/* should never be called */
	LIB_ASSERT(1 == 0);

	/* fail here */
	return GGI_ENODEVICE;
}	/* _gpfGetBufAddr */


int _gpfOpenPipe(gpf_handle_t hnd)
{
	struct gpf_handle_pipe_t *pipe = NULL;
	char *pipe_modul = NULL;
	int rc;

	LIB_ASSERT(hnd != NULL);

	GPFDPRINT_CORE("open pipe");

	pipe = calloc(1, sizeof(struct gpf_handle_pipe_t));
	if (!pipe) {
		rc = GGI_ENOMEM;
		goto err0;
	}	/* if */


	hnd->pipe = pipe;

	rc = _gpfGetBufAddr(hnd);
	if (rc != GGI_OK) {
		goto err0;
	}	/* if */

	rc = _gpfCheckPipe(hnd, &pipe_modul);
	if (rc != GGI_OK) {
		goto err1;
	}	/* if */

	rc = _gpfOpenDL(hnd, NULL, pipe_modul, NULL, NULL, GPF_DLTYPE_PIPE);
	if (rc != GGI_OK) {
		goto err2;
	}	/* if */

	LIB_ASSERT(hnd->pipe != NULL);
	return GGI_OK;

err2:
err1:
	free(pipe);
	hnd->pipe = NULL;
err0:
	return rc;
}	/* _gpfOpenPipe */


int _gpfClosePipe(gpf_handle_t hnd)
{
	int rc;

	LIB_ASSERT(hnd != NULL);

	do {
		rc = _gpfCloseDL(hnd, NULL, GPF_DLTYPE_PIPE);
		if (rc != GGI_OK) {
			break;
		}	/* if */

		free(hnd->pipe);
		hnd->pipe = NULL;
	} while (0);

	return rc;
}	/* _gpfClosePipe */
