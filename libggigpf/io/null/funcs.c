/*
 ******************************************************************************

 LIBGPF: null io target functions

 Copyright (C) 2002 Christoph Egger	[Christoph_Egger@t-online.de]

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

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <ctype.h>



int GPF_NULL_open(struct gpf_handle_opio_t *opio)
{
	int rc = GGI_OK;
	int flags = 0;
	struct nullgpf_priv *priv;


	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	priv = NULL_PRIV(opio);


	/* When your target doesn't require a distingstion
	 * whether it accts as input or output target,
	 * then you can remove this
	 */
	if (LIBGPF_IO_ISINPUT(opio)) {
		goto read;
	}	/* if */

	if (LIBGPF_IO_ISOUTPUT(opio)) {
		goto write;
	}	/* if */


read:
	rc = opio->opproto->open(opio, flags);
	if (rc != GGI_OK) {
		goto err0;
	}	/* if */

	/* A must: Tell the pipeline management some information
	 * to solve a chicken/egg problem.
	 */
	opio->pipeitem->width = GGI_AUTO;
	opio->pipeitem->height = GGI_AUTO;
	opio->pipeitem->depth = GGI_AUTO;	/* Significant bits per pixel */
	opio->pipeitem->size = GGI_AUTO;	/* Bits per pixel */

	return rc;


write:
	rc = opio->opproto->open(opio, flags);
	if (rc != GGI_OK) {
		goto err0;
	}	/* if */


	return rc;

err0:
	DPRINT_TARGET("%s:%s:%i: leave with rc: %i\n",
			DEBUG_INFO, rc);
	return rc;
}	/* GPF_NULL_open */


int GPF_NULL_close(struct gpf_handle_opio_t *opio)
{
	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	return opio->opproto->close(opio);
}	/* GPF_NULL_close */



int GPF_NULL_timestamp(struct gpf_handle_opio_t *opio,
			struct timeval *tv, int whence)
{
	struct nullgpf_priv *priv;

	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = NULL_PRIV(opio);

	switch (whence & GPF_SEEK_OPMASK) {
	case GPF_SEEK_GET:
		switch (whence & GPF_SEEK_POSMASK) {

		/* case GPF_SEEK_REL and GPF_SEEK_ABS are
		 * already handled in libgpf/gpf/gpf.c
		 */
		case GPF_SEEK_LAST:
			if (LIBGPF_IO_ISINPUT(opio)) {
				memcpy(tv, &opio->last_ts,
					sizeof(struct timeval));
				return GGI_OK;
			}	/* if */
			if (LIBGPF_IO_ISOUTPUT(opio)) {
				return GGI_ENOMATCH;
			}	/* if */
			return GGI_ENOMATCH;

		case GPF_SEEK_END:

			/* Return the value GPF_SEEK_END - tv seconds,
			 * where GPF_SEEK_END is the last timestamp
			 * of a video (for example). tv is simply the
			 * given parameter.
			 * If this is not possible, then just fail here
			 * and return GGI_ENOMATCH.
			 *
			 * Hint: Use _gpf_ts_sub() to do the subtraction.
			 */

			FIXME("%s:%s:%i: GPF_SEEK_GET | GPF_SEEK_END "
				"not implemented\n",
				DEBUG_INFO);
			return GGI_ENOMATCH;

		}	/* switch */
		break;

	case GPF_SEEK_SET:

		switch (whence & GPF_SEEK_POSMASK) {
		case GPF_SEEK_REL:
			FIXME("%s:%s:%i: GPF_SEEK_SET | GPF_SEEK_REL "
				"not implemented\n",
				DEBUG_INFO);
			break;
		case GPF_SEEK_ABS:
			FIXME("%s:%s:%i: GPF_SEEK_SET | GPF_SEEK_ABS "
				"not implemented\n",
				DEBUG_INFO);
			break;

		case GPF_SEEK_LAST:
			FIXME("%s:%s:%i: GPF_SEEK_SET | GPF_SEEK_LAST "
				"not implemented\n",
				DEBUG_INFO);
			break;
		case GPF_SEEK_END:
			FIXME("%s:%s:%i: GPF_SEEK_SET | GPF_SEEK_END "
				"not implemented\n",
				DEBUG_INFO);
			break;
		}	/* switch */
		break;
	}	/* switch */

	return GGI_ENOMATCH;
}	/* GPF_NULL_timestamp */





ssize_t GPF_NULL_read(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	ssize_t rc;
	struct nullgpf_priv *priv;

	DPRINT_TARGET("%s:%s:%i: opio: %p, buf: %p, size: %i\n",
			DEBUG_INFO, opio, buf, size);
	priv = NULL_PRIV(opio);


	/* Read the data here */

	/* No conversion is required here
	 */

	rc = opio->opproto->read(opio, buf, size);

	DPRINT_TARGET("%s:%s:%i: read data: %i\n",
			DEBUG_INFO, rc);
	if (rc < 0) {
		/* error occured */
		goto exit;
	}	/* if */

exit:
	return rc;
}	/* GPF_NULL_read */


ssize_t GPF_NULL_write(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	ssize_t rc;
	struct nullgpf_priv *priv;

	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = NULL_PRIV(opio);

	rc = opio->opproto->write(opio, buf, size);

	return rc;
}	/* GPF_NULL_write */




int GPF_NULL_setup_input(gpf_handle_t handle,
			struct gpf_handle_pipeline_t *hnd_pipeline,
			struct gpf_pipeline_item_t *pipeitem,
			int pipeline_channel)
{
	int rc;
	size_t data_size;
	struct nullgpf_priv *priv = NULL;

	LIB_ASSERT(handle != NULL, "handle == NULL\n");
	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	priv = NULL_PRIV(hnd_pipeline->opio_input);

	LIB_ASSERT(PIPE_READBUF(pipeitem) == NULL, "PIPE_READBUF(pipeitem) already initialized?\n");
	LIB_ASSERT(PIPE_WRITEBUF(pipeitem) == NULL, "PIPE_WRITEBUF(pipeitem) already initialized?\n");

	DPRINT("io-null (input): setting it up to act as input target\n");

	LIB_ASSERT(pipeitem->width > 0, "pipeitem->width already initialized?\n");
	LIB_ASSERT(pipeitem->height > 0, "pipeitem->height already initialized?\n");

	LIB_ASSERT(PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) != NULL,
		"PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) == NULL\n");
	LIB_ASSERT(PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT) == NULL,
		"PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT) already initialized?\n");

	memcpy(&priv->pf, &PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT)->pf,
		sizeof(struct gpf_pixelformat_t));
	priv->nr = PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT)->nr;

	/* Set up some internal function pointers, if necessary
	 */

	data_size = pipeitem->width * pipeitem->height * 1;
	LIB_ASSERT(data_size > 0, "data_size == 0");

	/* set total amount of transfering timestamps */
	LIBGPF_TS_CLEAR(&LIBGPF_TS_TOTAL(handle));
	LIBGPF_TS_TOTAL(handle).tv_sec = -1;	/* -1 means unknown */

	/* set transfer rate
	 * if no timestamps are available then using 1 second as 
	 * 1 frame is recommended
	 */
	LIBGPF_TS_CLEAR(&LIBGPF_TS_TRANSFER(handle));
	LIBGPF_TS_TRANSFER(handle).tv_sec = 1;

	/* the amount of memory, that we have to transfer */
	rc = _gpf_alloc_readbuf(pipeitem, data_size);
	if (rc != GGI_OK) {
		DPRINT("%s:%s:%i: io-null (input): memory allocation failed\n",
			DEBUG_INFO);
		goto err0;
	}	/* if */

	rc = _gpf_alloc_writebuf(pipeitem, data_size);
	if (rc != GGI_OK) {
		DPRINT("%s:%s:%i: io-null (input): memory allocation failed\n",
			DEBUG_INFO);
		goto err1;
	}	/* if */

	LIB_ASSERT(pipeitem->buf_conv == NULL,
		"pipeitem->buf_conv already initialized?\n");
	LIB_ASSERT(pipeitem->buf_conv_size == 0,
		"pipeitem->buf_conv_size already set?\n");


	return GGI_OK;

err1:
	_gpf_free_readbuf(pipeitem);
err0:
	return GGI_ENOMEM;
}	/* GPF_NULL_setup_input */



int GPF_NULL_setup_output(gpf_handle_t handle,
			struct gpf_handle_pipeline_t *hnd_pipeline,
			struct gpf_pipeline_item_t *pipeitem,
			int pipeline_channel)
{
	struct nullgpf_priv *priv = NULL;
	struct gpf_pipeline_t *pipeline = NULL;

	LIB_ASSERT(handle != NULL, "handle == NULL\n");
	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	pipeline = hnd_pipeline->pipeline;
	priv = NULL_PRIV(hnd_pipeline->opio_output);

	DPRINT("io-null (output): setting it up to act as output target\n");

	LIB_ASSERT(PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) == NULL,
		"PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) already initialized?\n");
	LIB_ASSERT(PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT) != NULL,
		"PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT) == NULL\n");

	memcpy(&priv->pf, &PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT)->pf,
		sizeof(struct gpf_pixelformat_t));
	priv->nr = PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT)->nr;

	/* Set up some internal function pointers, if necessary
	 */

	DPRINT("io-null (output): performs no conversion\n");

	return GGI_OK;
}	/* GPF_NULL_setup_output */


int GPF_NULL_getformat(struct gpf_pipeline_item_t *pipeitem,
			struct gpf_pipeline_item_t *from_pipe,
			int chain)
{
	struct nullgpf_priv *priv;
	priv = (struct nullgpf_priv *)LIBGPF_PIPE_PRIVATE(pipeitem);

	switch (chain) {
	case INFOLIST_INPUT:
		DPRINT_PIPEMGR("io-null: get needed memory size for the output\n");

		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT) == NULL,
			"PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT) already initialized?\n");
		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT) != NULL,
			"PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT) == NULL\n");


		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT)->memory_usage > 0,
			"PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT)->memory_usage == 0\n");
		priv->output_data_size =
			PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT)->memory_usage;
		return GGI_OK;

	case INFOLIST_OUTPUT:
		DPRINT_PIPEMGR("io-null: get needed memory size for the input\n");

		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT)->memory_usage > 0,
			"PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT)->memory_usage == 0");
		priv->input_data_size =
			PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT)->memory_usage;
		return GGI_OK;

	}	/* switch */

	return GGI_OK;
}	/* GPF_NULL_getformat */
