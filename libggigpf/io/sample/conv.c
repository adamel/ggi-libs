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


ssize_t GPF_<sample>_transfernextstreamblock_input(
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
	struct <sample>gpf_priv *priv = NULL;

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(hnd_pipeline != NULL);
	LIB_ASSERT(pipeitem != NULL);

	GPFDPRINT_TRANSFER("io-<sample> (input): used in handle: %p, pipeitem: %p\n",
			handle, pipeitem);

	pipeline = hnd_pipeline->pipeline;
	opio = hnd_pipeline->opio_input;
	priv = <sample>_PRIV(opio);

	LIB_ASSERT(PIPE_READBUF(pipeitem) != NULL);
	LIB_ASSERT(PIPE_READBUFSIZE(pipeitem) > 0);
	LIB_ASSERT(PIPE_WRITEBUF(pipeitem) != NULL);
	LIB_ASSERT(PIPE_WRITEBUFSIZE(pipeitem) > 0);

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

	frame_size = <calculate the frame_size here>;
	transfer_size = gpfDataMgrPipeSetup(hnd_pipeline, pipeitem,
				frame_size, transfered_timestamps,
				GPF_PIPE_INPUT);
	if (transfer_size < 0) {
		/* error occured */
		fprintf(stderr, "io-<sample> (input): gpfDataMgrPipeSetup failed\n");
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
			pipeitem->readbytes, pipeitem->readbytes,
			GPF_PIPE_INPUT);
	if (rc < 0) {
		GPFDPRINT("io-<sample> (input): error %i occured during write\n", rc);
		goto exit;
	}	/* if */

	gpfConsumeData(hnd_pipeline, pipeitem, rc, GPF_PIPE_INPUT);

exit:
	pipeitem->buf_conv = NULL;
	pipeitem->buf_conv_size = 0;

	return rc;
}	/* GPF_<sample>_transfernextstreamblock_input */



ssize_t GPF_<sample>_transfernextstreamblock_output(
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
	struct <sample>gpf_priv *priv = NULL;

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(hnd_pipeline != NULL);
	LIB_ASSERT(pipeitem != NULL);

	GPFDPRINT_TRANSFER("io-<sample> (output): used in handle: %p, pipeitem: %p\n",
			handle, pipeitem);

	pipeline = hnd_pipeline->pipeline;
	opio = hnd_pipeline->opio_output;
	priv = <sample>_PRIV(opio);

	LIB_ASSERT(PIPE_READBUF(pipeitem) != NULL);
	LIB_ASSERT(PIPE_READBUFSIZE(pipeitem) > 0);
	LIB_ASSERT(pipeitem->prev != NULL);

	frame_size = <calculate the frame_size here>;
	transfer_size = gpfDataMgrPipeSetup(hnd_pipeline, pipeitem,
				frame_size, transfered_timestamps,
				GPF_PIPE_OUTPUT);
	if (transfer_size < 0) {
		/* error occured */
		fprintf(stderr, "io-<sample> (output): gpfDatamgrPipeSetup failed\n");
		rc = transfer_size;
		goto exit;
	}	/* if */

	tmp_size = transfer_size;

	do {
		rc = gpfDataMgrProducer(hnd_pipeline, pipeitem,
					tmp_size, transfer_size,
					GPF_PIPE_OUTPUT);
		if (rc < 0) {
			fprintf(stderr, "io-<sample> (output): error %i during reading occured\n",
				rc);
			return rc;
		}	/* if */
		if (rc == 0) break;     /* ready? */

		pipe->readbytes += rc;
		GPFDPRINT_TRANSFER("io-<sample> (output): %i bytes were read, now try to write them\n", rc);

		/* performs conversion if needed */
		rc = gpfDataMgrConsumer(hnd_pipeline, pipeitem, rc, rc,
					GPF_PIPE_OUTPUT);
		if (rc < 0) {
			fprintf(stderr, "io-<sample> (output): error %i during writing occured\n",
				rc);
			return rc;
		}	/* if */

		GPFDPRINT_TRANSFER("io-<sample> (output): %i bytes written\n", rc);

		pipe->writebytes += rc;
		tmp_size -= rc;
	} while (rc > 0);

	rc = gpfDataMgrPipeFinish(hnd_pipeline, pipeitem, -1,
					GPF_PIPE_OUTPUT);

	return rc;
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

	if (size_out < 2) return 0;

	bufc_in = (char *)buf_in;
	bufc_out = (short *)buf_out;

	conv_bytes = size_in;
	while (conv_bytes--) {
		bufc_out[0] = (unsigned short)(bufc_in[0] << 8 | bufc_in[0]);
		bufc_in++;
		bufc_out++;
		size_out -= 2;

		if ((size_out == 0) && (conv_bytes > 0)) {
			rc = size_in - conv_bytes;

			GPFDPRINT_TARGET("%s:%s:%i: output buffer not large"
					" enough to complete conversion (%u,%i)\n",
					DEBUG_INFO, size_in, rc);
			return rc;
		}	/* if */
	}	/* while */

	rc = size_in - conv_bytes;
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

	if (size_out < 1) return 0;

	bufc_in = (short *)buf_in;
	bufc_out = (char *)buf_out;

	conv_bytes = size_in;
	while (conv_bytes--) {
		bufc_out[0] = (unsigned char)(bufc_in[0] >> 8);
		bufc_in++;
		bufc_out++;
		size_out--;
		conv_bytes -= 2;

		if ((size_out == 0) && (conv_bytes > 0)) {
			rc = size_in - conv_bytes;

			GPFDPRINT_TARGET("%s:%s:%i: output buffer not large"
					" enough to complete conversion (%u,%i)\n",
					DEBUG_INFO, size_in, rc);
			return rc;
		}	/* if */
	}	/* while */

	rc = size_in - conv_bytes;
	return rc;
}	/* GPF_<sample>_conv_<func2> */
