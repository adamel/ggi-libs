/*
 ******************************************************************************

 LIBGPF: ppm io target functions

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

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <ctype.h>





static ssize_t read_str(struct gpf_handle_opio_t *opio,
		void *buf, size_t size)
{
	ssize_t rc = 0;
	size_t maxsize;
	unsigned char *buf_str;
	struct ppmgpf_priv *priv;

	priv = PPM_PRIV(opio);

	DPRINT_TARGET("%s:%s:%i: called (buf: %p, size: %lu)\n",
			DEBUG_INFO, buf, size);
	maxsize = size;
	buf_str = (unsigned char *)buf;
	while (size--) {
		rc = opio->opproto->read(opio, buf_str, 1);
		if (rc <= 0) break;

		if (buf_str[0] == '\n') break;
		buf_str++;
	}	/* while */


	DPRINT_TARGET("%s:%s:%i: read data (%p, %lu) - rc (%li)\n",
			DEBUG_INFO, buf, size, rc);

	return (rc < 0) ? rc : (ssize_t)(maxsize - size);
}	/* read_str */


static ssize_t write_str(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	ssize_t rc = 0;
	size_t maxsize;
	unsigned char *str;
	struct ppmgpf_priv *priv;

	priv = PPM_PRIV(opio);

	DPRINT_TARGET("%s:%s:%i: called (buf: %p, size: %lu)\n",
			DEBUG_INFO, buf, size);

	maxsize = size;
	str = (unsigned char *)buf;
	for (; (size > 0) && (*str != '\0'); str++, size--) {
		rc = opio->opproto->write(opio, str, 1);
		if (rc <= 0) break;
	}	/* for */

	DPRINT_TARGET("%s:%s:%i: write data (%p, %lu) - rc (%li)\n",
			DEBUG_INFO, buf, size, rc);

	return (rc < 0) ? rc : (ssize_t)(maxsize - size);
}	/* write_str */




static int open4output(struct gpf_handle_opio_t *opio,
			struct gpf_pipeline_item_t *pipeitem,
			struct ppmgpf_priv *priv)
{
	int rc = GGI_OK;
	char buf[MAX_LINELEN];

	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(priv != NULL, "priv == NULL\n");

	memset(buf, 0, MAX_LINELEN);


	LIB_ASSERT(pipeitem->prev != NULL, "pipeitem->prev == NULL\n");

	priv->width = opio->pipeitem->width = pipeitem->prev->width;
	priv->height = opio->pipeitem->height = pipeitem->prev->height;
	priv->bypp = PF_ByPP(opio->pipeitem->size);

	switch (priv->bypp) {
	case 3:
		priv->depth = 255;
		DPRINT_TARGET("%s:%s:%i: bypp: %i, depth: %i\n",
				DEBUG_INFO, priv->bypp, priv->depth);
		break;
	case 6:
		priv->depth = 65535;
		DPRINT_TARGET("%s:%s:%i: bypp: %i, depth: %i\n",
				DEBUG_INFO, priv->bypp, priv->depth);
		break;
	default:
		fprintf(stderr, "unsupported pixel format (bypp = %i)\n",
			priv->bypp);
		rc = GGI_ENOMATCH;
		goto err0;
	}	/* switch */


	if (priv->doconv) {
		LIB_ASSERT(priv->width > 0, "priv->width == 0\n");
		LIB_ASSERT(priv->height > 0, "priv->height == 0\n");
		LIB_ASSERT(priv->bypp > 0, "priv->bypp == 0\n");

		priv->bufsize = priv->width * priv->height * priv->bypp;
		priv->buf = calloc(1, priv->bufsize);
		if (!priv->buf) {
			rc = GGI_ENOMEM;
			priv->bufsize = 0;
			goto err0;
		}	/* if */
	}	/* if */


	if (priv->format == PPM_FORMAT_P6) {
		snprintf(buf, MAX_LINELEN, "P6\n%d %d\n%d\n",
			priv->width, priv->height, priv->depth);

		FIXME("%s:%s:%i: Get the information how much frames we "
			"must store, if possible\n", DEBUG_INFO);

		/* When the input target stores no information how much
		 * frames it has - like the ppm target - then it is not
		 * possible to figure out how much frames we have to store.
		 *
		 * For the beginning we can assume, that at least one frame
		 * is available.
		 */
		priv->max_frames = 1;
	}	/* if */
	if (priv->format == PPM_FORMAT_P3) {
		snprintf(buf, MAX_LINELEN, "P3\n%d %d\n%d\n",
			priv->width, priv->height, priv->depth);

		/* This format can never store more than one frame.
		 * Therefore, we must either store each frame in a
		 * separate file or we must throw all other frames
		 * away!
		 */
		priv->max_frames = 1;
	}	/* if */

	rc = write_str(opio, buf, MAX_LINELEN);
	if (rc < 0) {
		goto err0;
	}	/* if */

	return GGI_OK;


err0:
	fprintf(stderr, "%s:%s:%i: err0\n", DEBUG_INFO);
	opio->opproto->close(opio);

	DPRINT_TARGET("%s:%s:%i: leave with rc: %i\n",
			DEBUG_INFO, rc);
	return rc;
}	/* open4output */





int GPF_PPM_open(struct gpf_handle_opio_t *opio)
{
	int rc = GGI_OK;
	int flags = 0;
	struct ppmgpf_priv *priv;
	char buf[MAX_LINELEN];


	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	priv = PPM_PRIV(opio);
	memset(buf, 0, MAX_LINELEN);


	if (LIBGPF_IO_ISINPUT(opio)) {
		flags = O_RDONLY;
		goto read;
	}	/* if */

	if (LIBGPF_IO_ISOUTPUT(opio)) {
		flags = O_CREAT | O_TRUNC | O_WRONLY /* O_RDWR */;
		goto write;
	}	/* if */

	rc = GGI_ENODEVICE;
	goto exit;

read:
	rc = opio->opproto->open(opio, flags);
	if (rc != GGI_OK) {
		goto err0;
	}	/* if */

	/* ppm's P3 format has never more than 1 frame stored.
	 * The P6 format can store multiple frames, but it stores
	 * no information how much frames it actually has.
	 * That means, we can figure that out during
	 * the reading transfer process. So, for the beginning
	 * we can only assume, that there is only one frame.
	 */
	priv->max_frames = 1;

#define READSTR	\
	do {								\
		rc = read_str(opio, buf, MAX_LINELEN);			\
		if (rc < 0) {						\
			/* read error occured */			\
			DPRINT_TARGET("%s:%s:%i: read error: %s\n",	\
					DEBUG_INFO, strerror(rc));	\
			goto err1;					\
		}	/* if */					\
	} while ( (buf[0] == COMMENT_CHAR) || (isspace((uint8_t)buf[0])));


	READSTR;

	DPRINT_TARGET("%s:%s:%i: buf: %s\n", DEBUG_INFO, buf);

	if (strncmp(buf, "P6", 2) == 0) {
		DPRINT_TARGET("%s:%s:%i: format: P6\n", DEBUG_INFO);
		priv->format = PPM_FORMAT_P6;
	} else if (strncmp(buf, "P3", 2) == 0) {
		DPRINT_TARGET("%s:%s:%i: format: P3\n", DEBUG_INFO);
		priv->format = PPM_FORMAT_P3;
	} else {
		fprintf(stderr, "io-ppm (input): %c%c: Unknown file format!\n",
			buf[0], buf[1]);
		rc = GGI_ENOMATCH;
		goto err1;
	}	/* if */

	READSTR;

	sscanf(buf, "%d %d", &priv->width, &priv->height);

	READSTR;

	sscanf(buf, "%d", &priv->depth);

	priv->bypp = (priv->depth > 255) ? 2*3 : 1*3;
	if (priv->depth > 65535) {
		rc = GGI_ENOMATCH;
		goto err1;
	}	/* if */

	DPRINT_TARGET("%s:%s:%i: width: %i, height: %i, depth: %i, bypp: %i\n",
		DEBUG_INFO, priv->width, priv->height, priv->depth, priv->bypp);

	opio->pipeitem->width = priv->width;
	opio->pipeitem->height = priv->height;
	LIB_ASSERT(priv->bypp > 0, "priv->bypp == 0\n");
	opio->pipeitem->depth = opio->pipeitem->size = (priv->bypp * 8);

	rc = GGI_OK;
	goto exit;

#undef READSTR


write:
	if ((opio->pipeitem->width == 0) || (opio->pipeitem->height == 0)) {
		/* Ooops! This target is probably opened _before_
		 * the input one. Fail!
		 */
		rc = GGI_ENOMATCH;
		goto err0;
	}	/* if */

	rc = opio->opproto->open(opio, flags);
	if (rc != GGI_OK) {
		goto err0;
	}	/* if */

	priv->width = opio->pipeitem->width;
	priv->height = opio->pipeitem->height;
	priv->bypp = PF_ByPP(opio->pipeitem->size);

exit:
	LIB_ASSERT(rc == GGI_OK, "rc != GGI_OK\n");
	return GGI_OK;

err1:
	opio->opproto->close(opio);
err0:
	DPRINT_TARGET("%s:%s:%i: leave with rc: %i\n",
			DEBUG_INFO, rc);
	return rc;
}	/* GPF_PPM_open */


int GPF_PPM_close(struct gpf_handle_opio_t *opio)
{
	struct ppmgpf_priv *priv;

	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);

	if (priv->doconv) {
		free(priv->buf);
		priv->bufsize = 0;
		priv->buf = NULL;
	}	/* if */

	return opio->opproto->close(opio);
}	/* GPF_PPM_close */




int GPF_PPM_timestamp(struct gpf_handle_opio_t *opio,
			struct timeval *tv, int whence)
{
	struct ppmgpf_priv *priv;

	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);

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
}	/* GPF_PPM_timestamp */



ssize_t GPF_PPM_read(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	ssize_t rc;
	struct ppmgpf_priv *priv;

	DPRINT_TARGET("%s:%s:%i: opio: %p, buf: %p, size: %lu\n",
			DEBUG_INFO, opio, buf, size);
	priv = PPM_PRIV(opio);

	if (priv->doconv) {
		LIB_ASSERT(priv->buf != NULL, "priv->buf == NULL\n");
		LIB_ASSERT(priv->bufsize > 0, "priv->bufsize == 0\n");

		rc = opio->opproto->read(opio, priv->buf,
					priv->bufsize);
		DPRINT_TARGET("%s:%s:%i: read data: %li\n",
				DEBUG_INFO, rc);

		if (rc < 0) {
			/* error occured */
			goto exit;
		}	/* if */

		rc = priv->func_conv(priv, priv->buf, buf,
					priv->bufsize, size);
	} else {
		rc = opio->opproto->read(opio, buf, size);

		DPRINT_TARGET("%s:%s:%i: read data: %li\n",
				DEBUG_INFO, rc);
		if (rc < 0) {
			/* error occured */
			goto exit;
		}	/* if */
	}	/* if */

	priv->readbytes += rc;

exit:
	return rc;
}	/* GPF_PPM_read */


ssize_t GPF_PPM_write(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	ssize_t rc;
	struct ppmgpf_priv *priv;

	DPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);

	if (priv->doconv) {
		LIB_ASSERT(priv->buf != NULL, "priv->buf == NULL\n");
		LIB_ASSERT(priv->bufsize > 0, "priv->bufsize == 0\n");

		rc = priv->func_conv(priv, buf, priv->buf,
					size, priv->bufsize);
		if (rc < 0) {
			/* an error occured */
			return rc;
		}	/* if */

		rc = opio->opproto->write(opio, priv->buf, priv->bufsize);
	} else {
		rc = opio->opproto->write(opio, buf, size);
	}	/* if */

	if (rc >= 0) priv->writebytes += rc;

	return rc;
}	/* GPF_PPM_write */




static int GPF_PPM_perform_conversion(struct ppmgpf_priv *priv)
{
	LIB_ASSERT(priv != NULL, "priv == NULL\n");


	switch (priv->nr) {
	case 0:
		/* This is r8g8b8 */

		switch (priv->bypp) {
		case 1:
			/* no conversion */
			return 0;
		case 2:
			/* perform conversion */
			return 1;
		}	/* switch */

	case 1:
		/* This is r16g16b16 */

		switch (priv->bypp) {
		case 1:
			/* perform conversion */
			return 1;
		case 2:
			/* no conversion */
			return 0;
		}	/* switch */
	}	/* switch */

	LIB_ASSERT(priv->nr < 2, "priv->nr >= 2\n");
	return 0;
}	/* GPF_PPM_perform_conversion */




int GPF_PPM_setup_input(gpf_handle_t handle,
			struct gpf_handle_pipeline_t *hnd_pipeline,
			struct gpf_pipeline_item_t *pipeitem,
			int pipeline_channel)
{
	int rc;
	size_t data_size;
	struct ppmgpf_priv *priv = NULL;


	LIB_ASSERT(handle != NULL, "handle == NULL\n");
	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	priv = PPM_PRIV(hnd_pipeline->opio_input);

	LIB_ASSERT(PIPE_READBUF(pipeitem) == NULL,
		"PIPE_READBUF(pipeitem) already initialized?\n");
	LIB_ASSERT(PIPE_WRITEBUF(pipeitem) == NULL,
		"PIPE_WRITEBUF(pipeitem) already initialized?\n");

	DPRINT("io-ppm (input): setting it up to act as input target\n");

	LIB_ASSERT(pipeitem->width > 0, "pipeitem->width == 0\n");
	LIB_ASSERT(pipeitem->height > 0, "pipeitem->height == 0\n");


	LIB_ASSERT(PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) != NULL,
		"PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) == NULL\n");
	LIB_ASSERT(PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT) == NULL,
		"PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT) already initialized?\n");

	memcpy(&priv->pf, &PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT)->pf,
		sizeof(struct gpf_pixelformat_t));
	priv->nr = PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT)->nr;

	/* set up some internal function pointers */
	priv->is_frame_finished = _ppm_input_is_frame_finished;
	priv->readbytes = 0;

	data_size = pipeitem->width * pipeitem->height * PF_ByPP(priv->pf.size);
	LIB_ASSERT(data_size > 0, "data_size == 0\n");

	/* set total amount of transfering timestamps */
	LIBGPF_TS_CLEAR(&LIBGPF_TS_TOTAL(handle));
	LIBGPF_TS_TOTAL(handle).tv_sec = -1;	/* -1 means unknown */

	/* set transfer rate (1 second means 1 frame) */
	LIBGPF_TS_CLEAR(&LIBGPF_TS_TRANSFER(handle));
	LIBGPF_TS_TRANSFER(handle).tv_sec = 1;

	/* the amount of memory, that we have to transfer */
	rc = _gpf_alloc_readbuf(pipeitem, data_size);
	if (rc != GGI_OK) {
		DPRINT("%s:%s:%i: io-ppm (input): memory allocation failed\n",
			DEBUG_INFO);
		goto err0;
	}	/* if */

	rc = _gpf_alloc_writebuf(pipeitem, data_size);
	if (rc != GGI_OK) {
		DPRINT("%s:%s:%i: io-ppm (input): memory allocation failed\n",
			DEBUG_INFO);
		goto err1;
	}	/* if */

	LIB_ASSERT(pipeitem->buf_conv == NULL, "pipeitem->buf_conv already initialized?\n");
	LIB_ASSERT(pipeitem->buf_conv_size == 0, "pipeitem->buf_conv_size already initialized?\n");

	if (!GPF_PPM_perform_conversion(priv)) {
		DPRINT("io-ppm (input): performs no conversion\n");
		priv->doconv = 0;
		priv->func_conv = NULL;
		priv->buf = NULL;
		priv->bufsize = 0;
		return GGI_OK;
	}	/* if */

	DPRINT("io-ppm (input): conversion enabled\n");
	priv->doconv = 1;

	LIB_ASSERT(priv->width > 0, "priv->width == 0\n");
	LIB_ASSERT(priv->height > 0, "priv->height == 0\n");
	LIB_ASSERT(PF_ByPP(priv->pf.size) > 0, "PF_ByPP(priv->pf.size) == 0\n");

	priv->bufsize = priv->width * priv->height * PF_ByPP(priv->pf.size);
	priv->buf = calloc(1, priv->bufsize);
	if (!priv->buf) {
		priv->bufsize = 0;
		goto err2;
	}	/* if */

	switch (priv->bypp) {
	case 1:
		priv->func_conv = GPF_PPM_conv_8to16;
		break;
	case 2:
		priv->func_conv = GPF_PPM_conv_16to8;
		break;
	}	/* switch */

	return GGI_OK;

err2:
	_gpf_free_writebuf(pipeitem);
err1:
	_gpf_free_readbuf(pipeitem);
err0:
	return GGI_ENOMEM;
}	/* GPF_PPM_setup_input */




int GPF_PPM_setup_output(gpf_handle_t handle,
			struct gpf_handle_pipeline_t *hnd_pipeline,
			struct gpf_pipeline_item_t *pipeitem,
			int pipeline_channel)
{
	int rc;
	struct ppmgpf_priv *priv = NULL;

	LIB_ASSERT(handle != NULL, "handle == NULL\n");
	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	priv = PPM_PRIV(hnd_pipeline->opio_output);

	DPRINT("io-ppm (output): setting it up to act as output target\n");

	LIB_ASSERT(PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) == NULL,
		"PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) already initialized?\n");
	LIB_ASSERT(PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT) != NULL,
		"PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPU) == NULL\n");

	memcpy(&priv->pf, &PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT)->pf,
		sizeof(struct gpf_pixelformat_t));
	priv->nr = PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT)->nr;
	priv->writebytes = 0;

	/* set up some internal function pointers */
	priv->is_frame_finished = _ppm_output_is_frame_finished;

	if (!GPF_PPM_perform_conversion(priv)) {
		DPRINT("io-ppm (output): performs no conversion\n");
		priv->doconv = 0;
	} else {
		DPRINT("io-ppm (output): conversion enabled\n");
		priv->doconv = 1;
	}	/* if */


	rc = open4output(hnd_pipeline->opio_output, pipeitem, priv);


	return rc;
}	/* GPF_PPM_setup_output */


int GPF_PPM_getformat(struct gpf_pipeline_item_t *pipeitem,
			struct gpf_pipeline_item_t *from_pipe,
			int chain)
{
	DPRINT_PIPEMGR("io-ppm: no rely on \"foreign\" format descriptions\n");

	/* the ppm target has no GPF_PIPE_DF_ALLVARIANTS flag.
	 * So we only implement this as a dummy function to avoid
	 * a crash in the pipeline management.
	 */

	return GGI_OK;
}	/* GPF_PPM_getformat */





int _ppm_input_is_frame_finished(struct ppmgpf_priv *priv,
				struct gpf_pipeline_item_t *pipeitem)
{
	size_t frame_size;

	if (priv->format == PPM_FORMAT_P6) {
		frame_size = priv->width * priv->height * priv->bypp;

		if ((priv->readbytes % frame_size) == 0) return 1;
	}	/* if */
	if (priv->format == PPM_FORMAT_P3) {
		FIXME("%s:%s:%i: PPM_FORMAT_P3 ignored\n",
			DEBUG_INFO);
	}	/* if */

	return 0;
}	/* _ppm_input_is_frame_finished */



int _ppm_output_is_frame_finished(struct ppmgpf_priv *priv,
				struct gpf_pipeline_item_t *pipeitem)
{
	size_t frame_size;

	if (priv->format == PPM_FORMAT_P6) {
		frame_size = priv->width * priv->height * priv->bypp;

		if ((priv->writebytes % frame_size) == 0) return 1;
	}	/* if */
	if (priv->format == PPM_FORMAT_P3) {
		FIXME("%s:%s:%i: PPM_FORMAT_P3 ignored\n",
			DEBUG_INFO);
	}	/* if */

	return 0;
}	/* _ppm_output_is_frame_finished */
