/*
 ******************************************************************************

 LIBGPF: plain functions

 Copyright (C) 2001 Christoph Egger	[Christoph_Egger@t-online.de]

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
#include <ggi/internal/gpf_debug.h>

#include <string.h>


/* get the most important image data
 */
int gpfGetFileInfo(gpf_handle_t handle, struct gpf_fileinfo_t **info)
{
	int rc;

	if (handle == NULL) return GGI_EARGINVAL;
	if (info == NULL) return GGI_EARGINVAL;
	if (info[0] != NULL) return GGI_EARGINVAL;

	info[0] = calloc(1, sizeof(struct gpf_fileinfo_t));
	if (!info[0]) {
		/* not enough memory */
		rc = GGI_ENOMEM;
		goto err0;
	}	/* if */

	memcpy(info[0], &(handle->fileinfo), sizeof(struct gpf_fileinfo_t));
	LIB_ASSERT(info[0]->datasize == handle->fileinfo.datasize);

	if (info[0]->datasize != 0) {
		info[0]->data = calloc(1, info[0]->datasize);
		if (!info[0]->data) {
			/* not enough memory */
			rc = GGI_ENOMEM;
			goto err1;
		}	/* if */

		memcpy(info[0]->data, handle->fileinfo.data, info[0]->datasize);
	}	/* if */

	return GGI_OK;

err1:
	free(info[0]);
	info[0] = NULL;
err0:
	return rc;
}	/* gpfGetFileInfo */


enum gpf_flags gpfSetFlags(gpf_handle_t handle, enum gpf_flags flags)
{
	enum gpf_flags tmp;

	tmp = (LIBGPF_FLAGS(handle) & GPF_RESPONSE_MASK);
	flags &= GPF_REQUEST_MASK;
	flags |= (LIBGPF_FLAGS(handle) & ~GPF_REQUEST_MASK);

	LIBGPF_FLAGS(handle) = flags;

	return tmp;
}	/* gpfSetFlags */


enum gpf_flags gpfGetFlags(gpf_handle_t handle)
{
	return (handle->flags & GPF_RESPONSE_MASK);
}	/* gpfGetFlags */


int gpfIsStopped(gpf_handle_t handle)
{
	return (!handle->started) ? 1 : 0;
}	/* gpfIsStopped */



int gpfStartStream(gpf_handle_t handle)
{
	if (gpfIsEOF(handle)) {
		GPFDPRINT_CORE("%s:%s:%i: stream is at the end - don't start it\n",
			DEBUG_INFO);
		gpfStopStream(handle);
	} else {
		handle->started = 1;
		GPFDPRINT_CORE("%s:%s:%i: stream started\n",
			DEBUG_INFO);
	}	/* if */

	return GGI_OK;
}	/* gpfStartStream */


int gpfStopStream(gpf_handle_t handle)
{
	handle->started = 0;
	GPFDPRINT_CORE("%s:%s:%i: stream stopped\n",
			DEBUG_INFO);
	return GGI_OK;
}	/* gpfStopStream */


int gpfIsEOF(gpf_handle_t handle)
{
	int is_eof;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);

	is_eof = handle->opio_input->opproto->feof(handle,
					handle->opio_input);
	GPFDPRINT_CORE("%s:%s:%i: input stream is %s\n",
			DEBUG_INFO, (is_eof) ? "eof" : "not eof");
	if (is_eof) return is_eof;

	is_eof = handle->opio_output->opproto->feof(handle,
					handle->opio_output);
	GPFDPRINT_CORE("%s:%s:%i: output stream is %s\n",
			DEBUG_INFO, (is_eof) ? "eof" : "not eof");
	if (is_eof) return is_eof;

	GPFDPRINT_CORE("%s:%s:%i: no stream is eof\n",
			DEBUG_INFO);
	return GGI_OK;
}	/* gpfIsEOF */
