/*
 ******************************************************************************

 LIBGPF: ppm io target functions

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

#include "ppm_gpf.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <ctype.h>


int GPF_PPM_open(gpf_handle_t handle, struct gpf_handle_opio_t *opio)
{
	int rc = GGI_OK;
	int flags = 0;
	struct ppmgpf_priv *priv;
	char str[MAX_LINELEN];
	char *buf;


	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	priv = PPM_PRIV(opio);


	if (opio->type & GPF_DLTYPE_INPUT) {
		flags = O_SYNC | O_RDONLY;
		goto read;
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		flags = O_SYNC | O_CREAT | O_TRUNC | O_WRONLY /* O_RDWR */;
		goto write;
	}	/* if */

	rc = GGI_ENODEVICE;
	goto exit;

read:
	rc = opio->opproto->open(handle, opio, flags);
	if (rc != GGI_OK) {
		goto err0;
	}	/* if */

	GPFDPRINT_TARGET("%s:%s:%i: allocate %i bytes buffer\n",
			DEBUG_INFO, MAX_LINELEN);
	priv->buf = malloc(MAX_LINELEN);
	if (!priv->buf) {
		rc = GGI_ENOMEM;
		goto err1;
	}	/* if */

	rc = opio->opproto->read_str(handle, opio, priv->buf, MAX_LINELEN);
	if (rc < 0) {
		/* read error occured */
		GPFDPRINT_TARGET("%s:%s:%i: read error: %s\n",
				DEBUG_INFO, strerror(rc));
		goto err2;
	}	/* if */

	buf = priv->buf;

	sprintf(str, "%c%c", buf[0], buf[1]);

	fprintf(stderr, "%s:%s:%i: buf: %s\n", DEBUG_INFO, buf);

	if (strncmp(str, "P6", 2) == 0) {
		fprintf(stderr, "%s:%s:%i: format: P6\n", DEBUG_INFO);
		priv->format = PPM_FORMAT_P6;
	} else if (strncmp(str, "P3", 2) == 0) {
		fprintf(stderr, "%s:%s:%i: format: P3\n", DEBUG_INFO);
		priv->format = PPM_FORMAT_P3;
	} else {
		fprintf(stderr, "io-ppm: Unknown file format\n");
		rc = GGI_ENODEVICE;
		goto err2;
	}	/* if */

	rc = opio->opproto->read_str(handle, opio, priv->buf, MAX_LINELEN);
	if (rc < 0) {
		/* read error occured */
		GPFDPRINT_TARGET("%s:%s:%i: read error: %s\n",
				DEBUG_INFO, strerror(rc));
		goto err2;
	}	/* if */

	fprintf(stderr, "%s:%s:%i: buf: %s\n", DEBUG_INFO, buf);
	sscanf(buf, "%d", &priv->width);

	rc = opio->opproto->read_str(handle, opio, priv->buf, MAX_LINELEN);
	if (rc < 0) {
		/* read error occured */
		GPFDPRINT_TARGET("%s:%s:%i: read error: %s\n",
				DEBUG_INFO, strerror(rc));
		goto err2;
	}	/* if */

	fprintf(stderr, "%s:%s:%i: buf: %s\n", DEBUG_INFO, buf);
	sscanf(buf, "%d", &priv->height);

	rc = opio->opproto->read_str(handle, opio, priv->buf, MAX_LINELEN);
	if (rc < 0) {
		/* read error occured */
		GPFDPRINT_TARGET("%s:%s:%i: read error: %s\n",
				DEBUG_INFO, strerror(rc));
		goto err2;
	}	/* if */

	fprintf(stderr, "%s:%s:%i: buf: %s\n", DEBUG_INFO, buf);
	sscanf(buf, "%d", &priv->depth);

	fprintf(stderr, "%s:%s:%i: width: %i, height: %i, depth: %i\n",
		DEBUG_INFO, priv->width, priv->height, priv->depth);

#if 0
	SKIPWHITE(buf);

	fprintf(stderr, "%s:%s:%i: buf[0]: %c, buf[1]: %c\n",
		DEBUG_INFO, buf[0], buf[1]);

	rc = opio->opproto->read_str(handle, opio, priv->buf, MAX_LINELEN);
	if (rc < 0) {
		/* read error occured */
		GPFDPRINT_TARGET("%s:%s:%i: read error: %s\n",
				DEBUG_INFO, strerror(rc));
		goto err2;
	}	/* if */


	while (isalpha(buf)) {
		if (buf[0] == '#') {
			SKIPTOEND(buf);
		} else {
			buf++;
		}	/* if */
	}	/* while */

	sscanf(buf, "%d", &priv->depth);
	SKIPWHITE(buf);

	while (isalpha(buf)) {
		if (buf[0] == '#') {
			SKIPTOEND(buf);
		} else {
			buf++;
		}	/* if */
	}	/* while */
#endif

	priv->bypp = (priv->depth > 255) ? 2 : 1;
	if (priv->depth > 65535) {
		rc = GGI_ENODEVICE;
		goto err2;
	}	/* if */
	goto exit;


write:
	rc = opio->opproto->open(handle, opio, flags);
	if (rc != GGI_OK) {
		goto err0;
	}	/* if */

	priv->width = ((int *)priv->buf)[0];
	priv->height = ((int *)priv->buf)[1];
	priv->depth = ((int *)priv->buf)[2]; 

	if (priv->format == PPM_FORMAT_P6) {
		sprintf(str, "P6\n%d %d %i\n",
			priv->width, priv->height, priv->depth);
	}	/* if */
	if (priv->format == PPM_FORMAT_P3) {
		sprintf(str, "P3\n%d %d %i\n", 
			priv->width, priv->height, priv->depth);
	}	/* if */

	rc = opio->opproto->write(handle, opio, str, strlen(str));

	goto exit;


exit:
	LIB_ASSERT(rc == GGI_OK);
	return GGI_OK;

err2:
	fprintf(stderr, "%s:%s:%i: err2\n", DEBUG_INFO);
	if (priv->buf != NULL) free(priv->buf);
err1:
	fprintf(stderr, "%s:%s:%i: err1\n", DEBUG_INFO);
	opio->opproto->close(handle, opio);
err0:
	fprintf(stderr, "%s:%s:%i: err0\n", DEBUG_INFO);
	GPFDPRINT_TARGET("%s:%s:%i: leave with rc: %i\n",
			DEBUG_INFO, rc);
	return rc;
}	/* GPF_PPM_open */


int GPF_PPM_close(gpf_handle_t handle, struct gpf_handle_opio_t *opio)
{
	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	return opio->opproto->close(handle, opio);
}	/* GPF_PPM_close */




int GPF_PPM_setcurrframe(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio, int num_frame)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);


	if (opio->type & GPF_DLTYPE_INPUT) {
		if (num_frame != 1) return GGI_ENODEVICE;
		handle->cur_frame = num_frame;
		return GGI_OK;
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		if (num_frame != 1) return GGI_ENODEVICE;
		handle->cur_frame = num_frame;
		return GGI_OK;
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_PPM_setcurrframe */


int GPF_PPM_getcurrframe(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio, int *num_frame)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);


	if (opio->type & GPF_DLTYPE_INPUT) {
		*num_frame = 1;
		LIB_ASSERT(*num_frame == handle->cur_frame);
		return (*num_frame > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		*num_frame = 1;
		LIB_ASSERT(*num_frame == handle->cur_frame);
		return (*num_frame > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_PPM_getcurrframe */


int GPF_PPM_getnumframes(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio, int *num_frames)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);

	return 1;
}	/* GPF_PPM_getnumframes */




ssize_t GPF_PPM_read(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);


	return GGI_OK;
}	/* GPF_PPM_read */


ssize_t GPF_PPM_write(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);


	return GGI_OK;
}	/* GPF_PPM_write */
