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


#define SUBLIB_NAMELENGTH	512

enum gpf_pipe_sublib_t {

	GPF_SUBLIB_RAW		= 0,
	GPF_SUBLIB_VIS		= 1,
	GPF_SUBLIB_RGBA		= 2,
	GPF_SUBLIB_YUV		= 3,

	GPF_SUBLIB_MAXNUM	= 4,
	GPF_SUBLIB_UNDEFINED	= GPF_SUBLIB_MAXNUM+1,
};

static char *sublibname[GPF_SUBLIB_MAXNUM] = {

	"raw",
	"vis",
	"rgba",
	"yuv",
};


static int _gpfCheckPipe(gpf_handle_t handle, char *pipe_modul,
			int *input_colorflags, int *output_colorflags)
{
	int rc;

	enum gpf_pipe_sublib_t input_sublib, output_sublib;


	LIB_ASSERT(pipe_modul != NULL);

	GPFDPRINT_CORE("%s:%s:%i: called\n", DEBUG_INFO);


	input_sublib = output_sublib = GPF_SUBLIB_UNDEFINED;

	/* figure out, which conversion sublib fits
	 */

	/* Query input target first
	 */
	rc = handle->opio_input->pipe_colorquery(handle,
			handle->opio_input, input_colorflags,
			input_colorflags[0], output_colorflags[0]);
	LIB_ASSERT(rc == GGI_OK);

	/* then the output
	 */
	rc = handle->opio_output->pipe_colorquery(handle, 
			handle->opio_output, output_colorflags,
			input_colorflags[0], output_colorflags[0]);
	LIB_ASSERT(rc == GGI_OK);


	if (input_colorflags[0] & GPF_PIPE_DF_GGIVIS) {
		input_sublib = GPF_SUBLIB_VIS;
	} else if (input_colorflags[0] & GPF_PIPE_DF_RAW) {
		input_sublib = GPF_SUBLIB_RAW;
	} else if ((input_colorflags[0] & GPF_PIPE_DF_RGBA_MASK)
	   || (input_colorflags[0] & GPF_PIPE_DF_BGRA_MASK))
	{
		input_sublib = GPF_SUBLIB_RGBA;
	} else if (input_colorflags[0] & GPF_PIPE_DF_YUV_MASK) {
		input_sublib = GPF_SUBLIB_YUV;
	}	/* if */



	if (output_colorflags[0] & GPF_PIPE_DF_GGIVIS) {
		output_sublib = GPF_SUBLIB_VIS;
	} else if (output_colorflags[0] & GPF_PIPE_DF_RAW) {
		output_sublib = GPF_SUBLIB_RAW;
	} else if ((output_colorflags[0] & GPF_PIPE_DF_RGBA_MASK)
	   || (output_colorflags[0] & GPF_PIPE_DF_BGRA_MASK))
	{
		output_sublib = GPF_SUBLIB_RGBA;
	} else if (output_colorflags[0] & GPF_PIPE_DF_YUV_MASK) {
		output_sublib = GPF_SUBLIB_YUV;
	}	/* if */


	if ((input_sublib == GPF_SUBLIB_UNDEFINED)
	   || (output_sublib == GPF_SUBLIB_UNDEFINED))
	{
		return GGI_ENODEVICE;
	}	/* if */


	/* add "pipe-" prefix to string */
	sprintf(pipe_modul, "pipe-%s2%s", sublibname[input_sublib], sublibname[output_sublib]);

	fprintf(stderr, "%s:%s:%i: pipe_modul: %s\n", DEBUG_INFO, pipe_modul);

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

	GPFDPRINT_CORE("%s:%s:%i: ask output target for buf-addr\n",
			DEBUG_INFO);

	/* Ask output target for a buffer address to write to.
	 */
	pipe->buf_output = handle->opio_output->pipe_bufquery(handle,
				handle->opio_output,
				&pipe->buf_output_size,
				&pipe->output_flags);

	if (pipe->buf_output != NULL) {
		/* we got a buffer address from the
		 * output target
		 *
		 * So we check, if the input target accepts the address.
		 */
		GPFDPRINT_CORE("%s:%s:%i: we got a buf-addr (%p, %i)\n",
				DEBUG_INFO,
				pipe->buf_output, pipe->buf_output_size);

		rc = handle->opio_input->pipe_bufcheck(handle,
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

			GPFDPRINT_CORE("%s:%s:%i: accepts output buf-addr - "
					"output: (%p, %i) input: (%p, %i)\n",
					DEBUG_INFO,
					pipe->buf_output,
					pipe->buf_output_size,
					pipe->buf_input,
					pipe->buf_input_size);

			return GGI_OK;
		} else {

			GPFDPRINT_CORE("%s:%s:%i: input target don't
					accepts output's buffer-address \n",
					DEBUG_INFO);

			goto query_input_target4buffer;
		}	/* if */

	} else {

query_input_target4buffer:

		GPFDPRINT_CORE("%s:%s:%i: ask input target for buf-addr\n",
				DEBUG_INFO);

		/* Ask input target for a buffer address to read from.
		 */
		pipe->buf_input = handle->opio_input->pipe_bufquery(handle,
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

			GPFDPRINT_CORE("%s:%s:%i: we got a buf-addr (%p, %i)\n",
				DEBUG_INFO,
				pipe->buf_input, pipe->buf_input_size);

			rc = handle->opio_output->pipe_bufcheck(handle,
					handle->opio_output,
					&pipe->buf_input,
					pipe->buf_input_size,
					&pipe->output_flags);
			if (rc == GGI_OK) {
				/* Output accepts buffer address
				 */

				pipe->buf_output = pipe->buf_input;
				pipe->buf_output_size = pipe->buf_input_size;
				pipe->output_flags = pipe->input_flags;


				GPFDPRINT_CORE("%s:%s:%i: accepts input buf-addr - "
					"output: (%p, %i) input: (%p, %i)\n",
					DEBUG_INFO,
					pipe->buf_output,
					pipe->buf_output_size,
					pipe->buf_input,
					pipe->buf_input_size);


				return GGI_OK;
			} else {

				GPFDPRINT_CORE("%s:%s:%i: output target don't
					accepts input's buffer-address\n",
					DEBUG_INFO);

				goto alloc_output_buffer;
			}	/* if */
		} else {

			GPFDPRINT_CORE("%s:%s:%i: allocate buffer for input\n",
					DEBUG_INFO);

			/* we make three attempts before failing
			 */
			for (i = 0; i < 3; i++) {

				GPFDPRINT_CORE("%s:%s:%i: attempt #%i\n",
					DEBUG_INFO, i);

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

				rc = handle->opio_input->pipe_bufcheck(handle,
						handle->opio_input,
						&pipe->buf_input,
						pipe->buf_input_size,
						&pipe->input_flags);

				if (rc == GGI_OK) {
					/* success */
					break;
				}	/* if */

				rc = GGI_ENOMEM;
				/* TODO: handle input_flags appropriately here
				 */
			}	/* for */

			if (rc != GGI_OK) {
				GPFDPRINT_CORE("%s:%s:%i: failed - rc: %i\n",
					DEBUG_INFO, rc);
				return rc;
			}	/* if */	

			GPFDPRINT_CORE("%s:%s:%i: success! - input-addr: (%p, %i)\n",
					DEBUG_INFO,
					pipe->buf_input, pipe->buf_input_size);

			/* Special case: output target returned a
			 * buffer-address, which isn't accepted by the input.
			 */
			if (pipe->buf_output != NULL) {
				GPFDPRINT_CORE("%s:%s:%i: Oh! - special case: "
					"output target returned a buf-addr, "
					"which isn't accepted by the input\n",
					DEBUG_INFO);
				return GGI_OK;
			}	/* if */

			rc = handle->opio_output->pipe_bufcheck(handle,
					handle->opio_output,
					&pipe->buf_input,
					pipe->buf_input_size,
					&pipe->output_flags);

			if (rc == GGI_OK) {
				pipe->buf_output = pipe->buf_input;
				pipe->buf_output_size = pipe->buf_input_size;

				GPFDPRINT_CORE("%s:%s:%i: output accepts "
					"input buf-addr - "
					"output: (%p, %i) input: (%p, %i)\n",
					DEBUG_INFO,
					pipe->buf_output,
					pipe->buf_output_size,
					pipe->buf_input,
					pipe->buf_input_size);

				return GGI_OK;
			}	/* if */

alloc_output_buffer:

			GPFDPRINT_CORE("%s:%s:%i: allocate buffer for output\n",
					DEBUG_INFO);

			/* we make three attempts before failing
			 */
			for (i = 0; i < 3; i++) {

				GPFDPRINT_CORE("%s:%s:%i: attempt #%i\n",
					DEBUG_INFO, i);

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

				rc = handle->opio_input->pipe_bufcheck(handle,
						handle->opio_output,
						&pipe->buf_output,
						pipe->buf_output_size,
						&pipe->output_flags);

				if (rc == GGI_OK) {
					/* success */
					break;
				}	/* if */

				rc = GGI_ENOMEM;
				/* TODO: handle input_flags appropriately here
				 */
			}	/* for */

			if (rc != GGI_OK) {
				if (pipe->buf_input) free(pipe->buf_input);

				GPFDPRINT_CORE("%s:%s:%i: failed - rc: %i\n",
					DEBUG_INFO, rc);
				return rc;
			}	/* if */	

			GPFDPRINT_CORE("%s:%s:%i: input accepts output buf-addr - "
					"output: (%p, %i) input: (%p, %i)\n",
					DEBUG_INFO,
					pipe->buf_output,
					pipe->buf_output_size,
					pipe->buf_input,
					pipe->buf_input_size);


			LIB_ASSERT(rc == GGI_OK);
			return GGI_OK;
		}	/* if */
	}	/* if */

	/* should never be called */
	LIB_ASSERT(1 == 0);

	/* fail here */
	return GGI_ENODEVICE;
}	/* _gpfGetBufAddr */


va_list _gpfArgs2valist(void *dummy, ...)
{
	va_list ap;

	va_start(ap, dummy);

	return ap;
}	/* _gpfArgs2valist */



int _gpfOpenPipe(gpf_handle_t hnd)
{
	struct gpf_handle_pipe_t *pipe = NULL;
	char pipe_modul[SUBLIB_NAMELENGTH];
	int input_flags, output_flags;
	va_list dl_args;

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
		goto err1;
	}	/* if */

	input_flags = output_flags = GPF_PIPE_DF_GIVEMEINFORMATION;

	for (;;) {
		rc = _gpfCheckPipe(hnd, pipe_modul,
				 &input_flags, &output_flags);
		if (rc != GGI_OK) {
			goto err1;
		}	/* if */

		dl_args = _gpfArgs2valist(NULL, input_flags, output_flags);

		rc = _gpfOpenDL(hnd, NULL, pipe_modul,
				"-input: %X -output: %X",
				dl_args, GPF_DLTYPE_PIPE);
		va_end(dl_args);

		if (rc == GGI_OK) {
			break;
		}	/* if */


		if ((input_flags & GPF_PIPE_DF_NOMOREALTERNATIVES)
		  && (output_flags & GPF_PIPE_DF_NOMOREALTERNATIVES))
		{
			goto err2;
		}	/* if */

		if (!(input_flags & GPF_PIPE_DF_NOMOREALTERNATIVES)) {
			input_flags |= GPF_PIPE_DF_GIVEMEINFORMATION;
		}	/* if */

		if (!(output_flags & GPF_PIPE_DF_NOMOREALTERNATIVES)) {
			output_flags |= GPF_PIPE_DF_GIVEMEINFORMATION;
		}	/* if */
	}	/* for */

	LIB_ASSERT(hnd->pipe != NULL);
	LIB_ASSERT(rc == GGI_OK);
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
