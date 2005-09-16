/*
 ******************************************************************************

 LIBGPF: null io target pre/post conversion functions

 Copyright (C) 2002-2003 Christoph Egger	[Christoph_Egger@t-online.de]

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

#include "null_gpf.h"


ssize_t GPF_NULL_transfernextstreamblock_input(
				gpf_handle_t handle,
				struct gpf_handle_pipeline_t *hnd_pipeline,
				struct gpf_pipeline_item_t *pipeitem,
				struct timeval *transfered_timestamps)
{
	ssize_t rc;
	ssize_t transfer_size;
	size_t frame_size;
	struct gpf_pipeline_t *pipeline = NULL;
	struct gpf_handle_opio_t *opio = NULL;
	struct nullgpf_priv *priv = NULL;

	LIB_ASSERT(handle != NULL, "handle == NULL\n");
	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	DPRINT_TRANSFER("io-null (input): used in handle: %p, pipeitem: %p\n",
			handle, pipeitem);

	pipeline = hnd_pipeline->pipeline;
	opio = hnd_pipeline->opio_input;
	priv = NULL_PRIV(opio);

	LIB_ASSERT(PIPE_READBUF(pipeitem) != NULL, "PIPE_READBUF(pipeitem) == NULL\n");
	LIB_ASSERT(PIPE_READBUFSIZE(pipeitem) > 0, "PIPE_READBUFSIZE(pipeitem) == 0\n");
	LIB_ASSERT(PIPE_WRITEBUF(pipeitem) != NULL, "PIPE_WRITEBUF(pipeitem) == NULL\n");
	LIB_ASSERT(PIPE_WRITEBUFSIZE(pipeitem) > 0, "PIPE_WRITEBUFISZE(pipeitem) == 0\n");

	FIXME("%s:%s:%i: Limit timestamp to SEEK_END, if it exceeds\n",
		DEBUG_INFO);

	/* It is known that 1 frame == 1 second
	 * and never transfer more than one frame at once
	 * because you would overwrite the previous one before
	 * it has a chance to complete its transfer.
	 */
	if (transfered_timestamps->tv_sec > 1.0) {
		transfered_timestamps->tv_sec = 1.0;
		transfered_timestamps->tv_usec = 0.0;
	}	/* if */

	frame_size = PIPE_READBUFSIZE(pipeitem);
	transfer_size = gpfDataMgrPipeSetup(hnd_pipeline, pipeitem, 
				frame_size, transfered_timestamps, 
				GPF_PIPE_INPUT);
	if (transfer_size < 0) {
		/* error occured */
		fprintf(stderr, "io-null (input): gpfDataMgrPipeSetup() failed\n");
		rc = transfer_size;
		goto exit;
	}	/* if */

	rc = gpfDataMgrProducer(hnd_pipeline, pipeitem,
				transfer_size, transfer_size,
				GPF_PIPE_INPUT);
	if ((rc == 0) && (PIPE_READCACHESIZE(pipeitem) == 0)) {
		hnd_pipeline->pipe_index = NULL;
		goto exit;
	}	/* if */
	if (rc < 0) {
		goto exit;
	}	/* if */

	pipeitem->readbytes = rc;

	rc = gpfDataMgrConsumer(hnd_pipeline, pipeitem,
			(ssize_t)pipeitem->readbytes, (ssize_t)pipeitem->readbytes,
			GPF_PIPE_INPUT);
	if (rc < 0) {
		DPRINT("io-null (input): error %i occured during write\n", rc);
		goto exit;
	}	/* if */

	gpfDataMgrPipeFinish(hnd_pipeline, pipeitem, rc, GPF_PIPE_INPUT);
	
exit:
	pipeitem->buf_conv = NULL;
	pipeitem->buf_conv_size = 0;

	return rc;
}	/* GPF_NULL_transfernextstreamblock_input */



ssize_t GPF_NULL_transfernextstreamblock_output(
				gpf_handle_t handle,
				struct gpf_handle_pipeline_t *hnd_pipeline,
				struct gpf_pipeline_item_t *pipeitem,
				struct timeval *transfered_timestamps)
{
	ssize_t rc;
	ssize_t tmp_size;
	ssize_t transfer_size;
	size_t frame_size;
	struct gpf_handle_opio_t *opio = NULL;
	struct gpf_pipeline_t *pipeline = NULL;
	struct nullgpf_priv *priv = NULL;

	LIB_ASSERT(handle != NULL, "handle == NULL\n");
	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	DPRINT_TRANSFER("io-null (output): used in handle: %p, pipeitem: %p\n",
			handle, pipeitem);

	pipeline = hnd_pipeline->pipeline;
	opio = hnd_pipeline->opio_output;
	priv = NULL_PRIV(opio);

	LIB_ASSERT(PIPE_READBUF(pipeitem) != NULL, "PIPE_READBUF(pipeitem) == NULL\n");
	LIB_ASSERT(PIPE_READBUFSIZE(pipeitem) > 0, "PIPE_READBUFSIZE(pipeitem) == 0\n");
	LIB_ASSERT(pipeitem->prev != NULL, "pipeitem->prev == NULL\n");

	frame_size = PIPE_READBUFSIZE(pipeitem);
	transfer_size = gpfDataMgrPipeSetup(hnd_pipeline, pipeitem, 
				frame_size, transfered_timestamps, 
				GPF_PIPE_OUTPUT);
	if (transfer_size < 0) {
		/* error occured */
		fprintf(stderr, "io-null (output): gpfDataMgrPipeSetup() failed\n");
		rc = transfer_size;
		goto exit;
	}	/* if */

	tmp_size = transfer_size;

	do {
		rc = gpfDataMgrProducer(hnd_pipeline, pipeitem,
					tmp_size, transfer_size,
					GPF_PIPE_OUTPUT);
		if (rc < 0) {
			fprintf(stderr, "io-null (output): error %i during reading occured\n",
				rc);
			return rc;
		}	/* if */
		if (rc == 0) break;     /* ready? */

		pipeitem->readbytes += rc;
		DPRINT_TRANSFER("io-null (output): %i bytes were read, now try to write them\n",
					rc);

		/* performs conversion if needed */
		rc = gpfDataMgrConsumer(hnd_pipeline, pipeitem, rc, rc,
					GPF_PIPE_OUTPUT);
		if (rc < 0) {
			fprintf(stderr, "io-null (output): error %i during writing occured\n", rc);
			return rc;
		}	/* if */

		DPRINT_TRANSFER("io-null (output): %i bytes written\n", rc);

		pipeitem->writebytes += rc;
		tmp_size -= rc;
	} while (rc > 0);

	rc = gpfDataMgrPipeFinish(hnd_pipeline, pipeitem, -1, 
					GPF_PIPE_OUTPUT);
exit:
	return rc;
}	/* GPF_NULL_transfernextstreamblock_output */
