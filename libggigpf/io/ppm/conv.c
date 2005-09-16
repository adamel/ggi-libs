/*
 ******************************************************************************

 LIBGPF: ppm io target pre/post conversion functions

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

#include "ppm_gpf.h"


ssize_t GPF_PPM_transfernextstreamblock_input(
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
	struct ppmgpf_priv *priv = NULL;
	struct timeval seekend;

	LIB_ASSERT(handle != NULL, "handle == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	DPRINT_TRANSFER("io-ppm (input): used in handle %p, pipe: %p\n",
			handle, pipeitem);

	pipeline = hnd_pipeline->pipeline;
	opio = hnd_pipeline->opio_input;
	priv = PPM_PRIV(opio);

	LIB_ASSERT(PIPE_READBUF(pipeitem) != NULL, "PIPE_READBUF(pipeitem) == NULL\n");
	LIB_ASSERT(PIPE_READBUFSIZE(pipeitem) > 0, "PIPE_READBUFSIZE(pipeitem) == 0\n");
	LIB_ASSERT(PIPE_WRITEBUF(pipeitem) != NULL, "PIPE_WRITEBUF(pipeitem) == NULL\n");
	LIB_ASSERT(PIPE_WRITEBUFSIZE(pipeitem) > 0, "PIPE_WRITEBUFISZE(pipeitem) == 0\n");


	LIBGPF_TS_CLEAR(&seekend);
	seekend.tv_sec = priv->max_frames;

	if (_gpf_ts_seekend_is_known(&seekend)) {
		_gpf_ts_maxlimit(transfered_timestamps,
				 transfered_timestamps, &seekend);
	}	/* if */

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
		fprintf(stderr, "io-ppm (input): gpfDataMgrPipeSetup() failed\n");
		rc = transfer_size;
		goto exit;
	}	/* if */

	rc = gpfDataMgrProducer(hnd_pipeline, pipeitem,
				transfer_size, transfer_size,
				GPF_PIPE_INPUT);

	if ((rc == 0) && (PIPE_READCACHESIZE(pipeitem) == 0)) {
		DPRINT_TRANSFER("io-ppm (input): There's no more data to read\n");
		hnd_pipeline->pipe_index = NULL;
		goto exit;
	}	/* if */
	if (rc < 0) {
		DPRINT("io-ppm (input): error %i occured during reading\n", rc);
		goto exit;
	}	/* if */

	/* Check here, if there's another frame */
	if (priv->is_frame_finished(priv, pipeitem)) {
		priv->max_frames++;
		DPRINT_TRANSFER("io-ppm (input): there's another frame (%i)\n",
				priv->max_frames);
	}	/* if */

	pipeitem->readbytes = rc;

	rc = gpfDataMgrConsumer(hnd_pipeline, pipeitem,
			(ssize_t)pipeitem->readbytes, (ssize_t)pipeitem->readbytes,
			GPF_PIPE_INPUT);
	if (rc < 0) {
		DPRINT("io-ppm (input): error %i occured during write\n", rc);
		goto exit;
	}	/* if */

	gpfDataMgrPipeFinish(hnd_pipeline, pipeitem, rc, GPF_PIPE_INPUT);

exit:
	pipeitem->buf_conv = NULL;
	pipeitem->buf_conv_size = 0;

	return rc;
}	/* GPF_PPM_transfernextstreamblock_input */



ssize_t GPF_PPM_transfernextstreamblock_output(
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
	struct ppmgpf_priv *priv = NULL;

	LIB_ASSERT(handle != NULL, "handle == NULL\n");
	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	DPRINT_TRANSFER("io-ppm (output): uses handle: %p, pipeitem: %p\n",
			handle, pipeitem);

	pipeline = hnd_pipeline->pipeline;
	opio = hnd_pipeline->opio_output;
	priv = PPM_PRIV(opio);

	LIB_ASSERT(PIPE_READBUF(pipeitem) != NULL, "PIPE_READBUF(pipeitem) == NULL\n");
	LIB_ASSERT(PIPE_READBUFSIZE(pipeitem) > 0, "PIPE_READBUFSIZE(pipeitem) == 0\n");
	LIB_ASSERT(pipeitem->prev != NULL, "pipeitem->prev == NULL\n");

	opio->pipeitem->width = pipeitem->prev->width;
	opio->pipeitem->height = pipeitem->prev->height;

	frame_size = priv->width * priv->height * priv->bypp;
	transfer_size = gpfDataMgrPipeSetup(hnd_pipeline, pipeitem, 
				frame_size, transfered_timestamps, 
				GPF_PIPE_OUTPUT);
	if (transfer_size < 0) {
		/* error occured */ 
		fprintf(stderr, "io-ppm (input): gpfDataMgrPipeSetup() failed\n");
		rc = transfer_size;
		goto exit;
	}	/* if */

	tmp_size = transfer_size;

	while (tmp_size > 0) {
		rc = gpfDataMgrProducer(hnd_pipeline, pipeitem,
					tmp_size, transfer_size,
					GPF_PIPE_OUTPUT);
		if (rc < 0) {
			fprintf(stderr, "io-ppm (output): error %i during reading occured\n",
				rc);
			return rc;
		}	/* if */
		if (rc == 0) break;	/* ready? */

		pipeitem->readbytes += rc;
		DPRINT_TRANSFER("io-ppm (output): %i bytes were read, now try to write them\n", rc);

		/* Check here, if there's another frame */
		if (priv->is_frame_finished(priv, pipeitem)) {
			priv->max_frames++;
			DPRINT_TRANSFER("io-ppm (input): there's another frame (%i)\n",
					priv->max_frames);
		}	/* if */

		/* performs conversion if needed */
		rc = gpfDataMgrConsumer(hnd_pipeline, pipeitem, rc, rc,
					GPF_PIPE_OUTPUT);
		if (rc < 0) {
			fprintf(stderr, "io-ppm (output): error %i during writing occured\n",
				rc);
			return rc;
		}	/* if */

		DPRINT_TRANSFER("io-ppm (output): %i bytes written\n", rc);

		pipeitem->writebytes += rc;
		tmp_size -= rc;
	}	/* while */

	rc = gpfDataMgrPipeFinish(hnd_pipeline, pipeitem, -1, 
					GPF_PIPE_OUTPUT);
exit:
	return rc;
}	/* GPF_PPM_transfernextstreamblock_output */






ssize_t GPF_PPM_conv_8to16(struct ppmgpf_priv *priv,
			void *buf_in, void *buf_out,
			size_t size_in, size_t size_out)
{
	ssize_t rc = 0;
	size_t conv_bytes;
	unsigned char *bufc_in;
	unsigned short *bufc_out;

	if (size_out < 2) return 0;

	bufc_in = (unsigned char *)buf_in;
	bufc_out = (unsigned short *)buf_out;

	conv_bytes = size_in;
	while (conv_bytes--) {
		bufc_out[0] = (unsigned short)(bufc_in[0] << 8 | bufc_in[0]);
		bufc_in++;
		bufc_out++;
		size_out -= 2;

		if ((size_out == 0) && (conv_bytes > 0)) {
			rc = size_in - conv_bytes;

			DPRINT_TARGET("%s:%s:%i: output buffer not large"
					" enough to complete conversion (%u,%i)\n",
					DEBUG_INFO, size_in, rc);
			return rc;
		}	/* if */
	}	/* while */

	rc = size_in - conv_bytes;
	return rc;
}	/* GPF_PPM_conv_8to16 */



ssize_t GPF_PPM_conv_16to8(struct ppmgpf_priv *priv,
			void *buf_in, void *buf_out,
			size_t size_in, size_t size_out)
{
	ssize_t rc = 0;
	size_t conv_bytes;
	unsigned short *bufc_in;
	unsigned char *bufc_out;

	if (size_out < 1) return 0;

	bufc_in = (unsigned short *)buf_in;
	bufc_out = (unsigned char *)buf_out;

	conv_bytes = size_in;
	while (conv_bytes > 0) {
		bufc_out[0] = (unsigned char)(bufc_in[0] >> 8);
		bufc_in++;
		bufc_out++;
		size_out--;
		conv_bytes -= 2;

		if ((size_out == 0) && (conv_bytes > 0)) {
			rc = size_in - conv_bytes;

			DPRINT_TARGET("%s:%s:%i: output buffer not large"
					" enough to complete conversion (%u,%i)\n",
					DEBUG_INFO, size_in, rc);
			return rc;
		}	/* if */
	}	/* while */

	rc = size_in - conv_bytes;
	return rc;
}	/* GPF_PPM_conv_16to8 */
