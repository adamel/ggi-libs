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
	int rc;
	int flags = 0;
	struct ppmgpf_priv *priv;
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
	LIB_ASSERT(flags != 0);

	rc = opio->opproto->open(handle, opio, flags);
	if (rc != GGI_OK) {
		goto exit;
	}	/* if */


	{
	char str[MAX_LINELEN];
	char *buf;

	/* We don't know how much bytes the header has, but we know
	 * it has at least 8 bytes.
	 */
	rc = opio->opproto->read(handle, opio, priv->buf, 8);

	buf = priv->buf;

	sprintf(str, "%c%c", ((char *)buf)[0], ((char *)buf)[1]);

	if (strncmp(str, "P6", 2) == 0) {
		priv->format = PPM_FORMAT_P6;
	} else if (strncmp(str, "P3", 2) == 0) {
		priv->format = PPM_FORMAT_P3;
	}	/* if */

	buf += 2;

	sscanf(buf, "%d %d", &priv->width, &priv->height);

	SKIPWHITE(buf);
	while (isalpha(buf)) buf++;
	SKIPWHITE(buf);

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

	priv->bypp = (priv->depth > 255) ? 2 : 1;
	if (priv->depth > 65535) {
		rc = GGI_ENODEVICE;
		goto exit;
	}	/* if */
	}
	goto exit;


write:
	LIB_ASSERT(flags != 0);

	rc = opio->opproto->open(handle, opio, flags);
	if (rc != GGI_OK) {
		goto exit;
	}	/* if */

	{
	char str[MAX_LINELEN];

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
	}

	goto exit;


exit:
	return rc;
}	/* GPF_PPM_open */


int GPF_PPM_close(gpf_handle_t handle, struct gpf_handle_opio_t *opio)
{
	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	return opio->opproto->close(handle, opio);
}	/* GPF_PPM_close */




int GPF_PPM_selectimage(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio, int num_image)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);


	if (opio->type & GPF_DLTYPE_INPUT) {
		if (num_image != 1) return GGI_ENODEVICE;

		return GGI_OK;
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		if (num_image != 1) return GGI_ENODEVICE;

		return GGI_OK;
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_PPM_selectimage */


int GPF_PPM_getselectedimage(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio, int *num_image)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);


	if (opio->type & GPF_DLTYPE_INPUT) {
		*num_image = 1;
		return (*num_image > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		*num_image = 1;
		return (*num_image > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_PPM_getselectedimage */


int GPF_PPM_getnumimages(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio, int *num_images)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);

	return 1;
}	/* GPF_PPM_getnumimages */




int GPF_PPM_startstream(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);

	handle->started = 1;

	return GGI_OK;
}	/* GPF_PPM_startstream */


int GPF_PPM_stopstream(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);

	handle->started = 0;

	return GGI_OK;
}	/* GPF_PPM_stopstream */




int GPF_PPM_donextstreamdatablock(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);


	if (gpfIsStopped(handle)) return GGI_OK;

	if (opio->type & GPF_DLTYPE_INPUT) {
		return opio->opproto->read(handle, opio,
					priv->buf, priv->bufsize);
#warning evaluate buf-data
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		return opio->opproto->write(handle, opio,
					priv->buf, priv->bufsize);

#warning evaluate buf-data
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_PPM_donextstreamdatablock */
