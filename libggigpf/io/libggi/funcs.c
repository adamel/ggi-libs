/*
 ******************************************************************************

 LIBGPF: libggi io target functions

 Copyright (C) 2001-2002 Christoph Egger	[Christoph_Egger@t-online.de]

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

#include "libggi_gpf.h"


int GPF_LIBGGI_open(struct gpf_handle_opio_t *opio)
{
	int rc;
	struct libggigpf_priv *priv;

	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);


	rc = opio->opproto->open(opio, 0);

	/* Probably you wanna add an option,
	 * which allows you to choose between the
	 * visible and the virtual visual size...
	 */
	opio->pipeitem->width = priv->mode.virt.x;
	opio->pipeitem->height = priv->mode.virt.y;
	opio->pipeitem->depth = GT_DEPTH(priv->mode.graphtype);
	opio->pipeitem->size = GT_SIZE(priv->mode.graphtype);

	return rc;
}	/* GPF_LIBGGI_open */


int GPF_LIBGGI_close(struct gpf_handle_opio_t *opio)
{
	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	return opio->opproto->close(opio);
}	/* GPF_LIBGGI_close */



int GPF_LIBGGI_timestamp(struct gpf_handle_opio_t *opio,
			struct timeval *tv, int whence)
{
	struct libggigpf_priv *priv;
	struct timeval seekstart, seekend;
	struct timeval tmp;


	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	LIBGPF_TS_CLEAR(&tmp);
	LIBGPF_TS_CLEAR(&seekstart);
	LIBGPF_TS_CLEAR(&seekend);
	seekend.tv_sec = priv->mode.frames;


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

			_gpf_ts_sub(tv, &tmp, tv);
			if (LIBGPF_TS_NEG(tv)) {
				return GGI_ENOMATCH;
			}	/* if */

			return GGI_OK;
		}	/* switch */
		break;

	case GPF_SEEK_SET:

		switch (whence & GPF_SEEK_POSMASK) {
		case GPF_SEEK_REL:

			_gpf_ts_add(&tmp, &opio->cur_ts, tv);
			if (_gpf_ts_limit(&tmp, &tmp, &seekstart, &seekend)) {
				/* position exceeds ranges */
				return GGI_ENOMATCH;
			}	/* if */

			opio->cur_ts = tmp;

			FIXME("%s:%s:%i: tell GPF_LIBGGI_read()/write() "
				"to move their position to new timestamp\n"
				DEBUG_INFO);

			return GGI_OK;

		case GPF_SEEK_ABS:

			if (_gpf_ts_limit(&tmp, tv, &seekstart, &seekend)) {
				/* position exceeds ranges */
				return GGI_ENOMATCH;
			}	/* if */

			opio->cur_ts = tmp;

			FIXME("%s:%s:%i: tell GPF_LIBGGI_read()/write() "
				"to move their position to new timestamp\n"
				DEBUG_INFO);

			return GGI_OK;

		case GPF_SEEK_LAST:

			_gpf_ts_add(&tmp, &opio->last_ts, tv);
			if (_gpf_ts_limit(&tmp, &tmp, &seekstart, &seekend)) {
				/* position exceeds ranges */
				return GGI_ENOMATCH;
			}	/* if */

			opio->cur_ts = tmp;

			FIXME("%s:%s:%i: tell GPF_LIBGGI_read()/write() "
				"to move their position to new timestamp\n"
				DEBUG_INFO);

			return GGI_OK;

		case GPF_SEEK_END:

			_gpf_ts_add(&tmp, &seekend, tv);
			if (_gpf_ts_limit(&tmp, &tmp, &seekstart, &seekend)) {
				/* position exceeds ranges */
				return GGI_ENOMATCH;
			}	/* if */

			opio->cur_ts = tmp;

			FIXME("%s:%s:%i: tell GPF_LIBGGI_read()/write() "
				"to move their position to new timestamp\n"
				DEBUG_INFO);

			return GGI_OK;

		}	/* switch */
		break;
	}	/* switch */

	return GGI_ENOMATCH;
}	/* GPF_LIBGGI_timestamp */



#if 0
int GPF_LIBGGI_setcurrframe(struct gpf_handle_opio_t *opio,
				int num_frame)
{
	struct libggigpf_priv *priv;

	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);


	if (LIBGPF_IO_ISINPUT(opio)) {
		int rc;

		rc = ggiSetReadFrame(priv->vis, num_frame);
		ggiSetDisplayFrame(priv->vis, num_frame);
		if (rc == GGI_OK) opio->cur_frame = num_frame;
		return rc;
	}	/* if */

	if (LIBGPF_IO_ISOUTPUT(opio)) {
		int rc;

		rc = ggiSetWriteFrame(priv->vis, num_frame);
		ggiSetDisplayFrame(priv->vis, num_frame);
		if (rc == GGI_OK) opio->cur_frame = num_frame;
		return rc;
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_LIBGGI_setcurrframe */


int GPF_LIBGGI_getcurrframe(struct gpf_handle_opio_t *opio,
				int *num_frame)
{
	struct libggigpf_priv *priv;

	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);


	if (LIBGPF_IO_ISINPUT(opio)) {
		*num_frame = ggiGetReadFrame(priv->vis);
		LIB_ASSERT(*num_frame == opio->cur_frame,
			"num_frame != opio->cur_frame\n");
		return (*num_frame > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	if (LIBGPF_IO_ISOUTPUT(opio)) {
		*num_frame = ggiGetWriteFrame(priv->vis);
		LIB_ASSERT(*num_frame == opio->cur_frame,
			"*num_frame != opio->cur_frame\n");
		return (*num_frame > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_LIBGGI_getcurrframe */
#endif



ssize_t GPF_LIBGGI_read(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	struct libggigpf_priv *priv;

	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	return opio->opproto->read(opio, buf, size);
}	/* GPF_LIBGGI_read */


ssize_t GPF_LIBGGI_write(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	struct libggigpf_priv *priv;

	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	return opio->opproto->write(opio, buf, size);
}	/* GPF_LIBGGI_write */






static int GPF_LIBGGI_perform_conversion(struct libggigpf_priv *priv)
{
	LIB_ASSERT(priv != NULL, "priv == NULL\n");


	switch (priv->nr) {
	case 0:
		if ((GT_SCHEME(priv->mode.graphtype) & GT_PALETTE)
		   || (GT_SCHEME(priv->mode.graphtype) & GT_STATIC_PALETTE))
		{
			/* perform conversion */
			return 1;
		}	/* if */

		/* no conversion */
		return 0;
	case 1:
		/* perform conversion */
		return 1;
	}	/* switch */

	LIB_ASSERT(priv->nr < 2, "priv->nr >= 2\n");
	return 0;
}	/* GPF_LIBGGI_perform_conversion */







int GPF_LIBGGI_setup_input(gpf_handle_t handle,
			struct gpf_handle_pipeline_t *hnd_pipeline,
			struct gpf_pipeline_item_t *pipeitem,
			int pipeline_channel)
{
	int rc;
	size_t data_size;
	struct libggigpf_priv *priv = NULL;
	struct gpf_pipeline_t *pipeline = NULL;


	LIB_ASSERT(handle != NULL, "handle == NULL\n");
	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	pipeline = hnd_pipeline->pipeline;
	priv = LIBGGI_PRIV(hnd_pipeline->opio_input);

	DPRINT("io-libggi (input): setting it up to act as input target\n");


	LIB_ASSERT(PIPE_READBUF(pipeitem) == NULL,
		"PIPE_READBUF(pipeitem) already initialized?\n");
	LIB_ASSERT(PIPE_WRITEBUF(pipeitem) == NULL,
		"PIPE_WRITEBUF(pipeitem) already initialized?\n");

	LIB_ASSERT(pipeitem->width > 0, "pipeitem->width == 0\n");
	LIB_ASSERT(pipeitem->height > 0, "pipeitem->height == 0\n");

	LIB_ASSERT(PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) != NULL,
		"PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) == NULL\n");
	LIB_ASSERT(PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT) == NULL,
		"PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT) already initialized?\n");

	memcpy(&priv->pf, &PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT)->pf,
		sizeof(struct gpf_pixelformat_t));
	priv->nr = PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT)->nr;

	/* Set up some internal function pointers, if necessary
	 */

	data_size = pipeitem->width * pipeitem->height * PF_ByPP(priv->pf.size);
	LIB_ASSERT(data_size > 0, "data_size == 0\n");

	/* set total amount of transfering timestamps */
	LIBGPF_TS_CLEAR(&LIBGPF_TS_TOTAL(handle));
	LIBGPF_TS_TOTAL(handle).tv_sec = priv->mode.frames;
	LIB_ASSERT(priv->mode.frames > 0, "priv->mode.frames == 0\n");

	/* set transfer rate (1 second means 1 frame) */
	LIBGPF_TS_CLEAR(&LIBGPF_TS_TRANSFER(handle));
	LIBGPF_TS_TRANSFER(handle).tv_sec = 1;

	/* the amount of memory, that we have to transfer */
	rc = _gpf_alloc_readbuf(pipeitem, data_size);
	if (rc != GGI_OK) {
		DPRINT_PIPEMGR("%s:%s:%i: io-libggi (input): memory allocation failed\n",
			DEBUG_INFO);
		goto err0;
	}	/* if */

	rc = _gpf_alloc_writebuf(pipeitem, data_size);
	if (rc != GGI_OK) {
		DPRINT_PIPEMGR("%s:%s:%i: io-libggi (input): memory allocation failed\n",
			DEBUG_INFO);
		goto err1;
	}	/* if */

	LIB_ASSERT(pipeitem->buf_conv == NULL,
		"pipeitem->buf_conv already initialized?\n");
	LIB_ASSERT(pipeitem->buf_conv_size == 0,
		"pipeitem->buf_conv_size already initialized?\n");

	if (!GPF_LIBGGI_perform_conversion(priv)) {
		DPRINT("io-libggi (input): performs no conversion\n");
		priv->doconv = 0;
		return GGI_OK;
	}	/* if */

	DPRINT("io-libggi (input): conversion enabled\n");
	priv->doconv = 1;
	return GGI_OK;

err1:
	_gpf_free_readbuf(pipeitem);
err0:
	return GGI_ENOMEM;
}	/* GPF_LIBGGI_setup_input */





int GPF_LIBGGI_setup_output(gpf_handle_t handle,
			struct gpf_handle_pipeline_t *hnd_pipeline,
			struct gpf_pipeline_item_t *pipeitem,
			int pipeline_channel)
{
	struct libggigpf_priv *priv = NULL;
	struct gpf_pipeline_t *pipeline = NULL;

	LIB_ASSERT(handle != NULL, "handle == NULL\n");
	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	pipeline = hnd_pipeline->pipeline;
	priv = LIBGGI_PRIV(hnd_pipeline->opio_output);

	DPRINT("io-libggi (output): setting it up to act as output target\n");


	LIB_ASSERT(PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) == NULL,
		"PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) already initialized?\n");
	LIB_ASSERT(PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT) != NULL,
		"PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT) == NULL\n");

	memcpy(&priv->pf, &PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT)->pf,
		sizeof(struct gpf_pixelformat_t));
	priv->nr = PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT)->nr;

	/* Set up some internal function pointers, if necessary
	 */

	if (!GPF_LIBGGI_perform_conversion(priv)) {
		DPRINT("io-libggi (output): performs no conversion\n");
		priv->doconv = 0;
		return GGI_OK;
	}	/* if */

	DPRINT("io-libggi (output): conversion enabled\n");
	priv->doconv = 1;

	return GGI_OK;
}	/* GPF_LIBGGI_setup_output */



int GPF_LIBGGI_getformat(struct gpf_pipeline_item_t *pipeitem,
			struct gpf_pipeline_item_t *from_pipe,
			int chain)
{
	DPRINT_PIPEMGR("io-libggi: no rely on \"foreign\" format descriptions\n");

	/* the libggi target is no GPF_PIPE_DF_ALLVARIANTS flag.
	 * So we only implement this as a dummy function to avoid
	 * a crash in the pipeline management.
	 */

	return GGI_OK;
}	/* GPF_LIBGGI_getformat */
