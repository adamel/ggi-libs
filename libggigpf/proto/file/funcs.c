/*
 ******************************************************************************

 LIBGPF: file protocol functions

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

#include "file_gpf.h"



int GPF_FILE_open(gpf_handle_t handle,
		struct gpf_handle_opio_t *opio, int flags)
{
	int rc = GGI_OK;
	struct filegpf_priv *priv;

	priv = FILE_PRIV(opio);

	priv->fd = open(priv->location, flags);
	if (priv->fd == -1) {
		rc = errno;
	}	/* if */

	GPFDPRINT_PROTO("%s:%s:%i: opened file (%s, %i) - rc (%i)\n",
			DEBUG_INFO, priv->location, priv->fd, rc);
	opio->opproto->is_eos = 0;

	return rc;
}	/* GPF_FILE_open */


int GPF_FILE_close(gpf_handle_t handle,
		struct gpf_handle_opio_t *opio)
{
	int rc;
	struct filegpf_priv *priv;

	priv = FILE_PRIV(opio);

	rc = close(priv->fd);
	if (rc == -1) rc = errno;

	GPFDPRINT_PROTO("%s:%s:%i: closed file (%i) - rc (%i)\n",
			DEBUG_INFO, priv->fd, rc);

	return rc;
}	/* GPF_FILE_close */


ssize_t GPF_FILE_read(gpf_handle_t handle,
		struct gpf_handle_opio_t *opio,
		void *buf, size_t size)
{
	ssize_t rc;
	struct filegpf_priv *priv;

	priv = FILE_PRIV(opio);

	GPFDPRINT_PROTO("%s:%s:%i: called (fd: %i, buf: %p, size: %i)\n",
			DEBUG_INFO, priv->fd, buf, size);

	rc = read(priv->fd, buf, size);
	if (rc == -1) rc = (errno >= 0) ? -errno : errno;

	if (rc != size && rc >= 0) {
		opio->opproto->is_eos = 1;
	}	/* if */

	GPFDPRINT_PROTO("%s:%s:%i: read data (%i, %p, %i) - rc (%i)\n",
			DEBUG_INFO, priv->fd, buf, size, rc);

	return rc;
}	/* GPF_FILE_read */


ssize_t GPF_FILE_write(gpf_handle_t handle,
		struct gpf_handle_opio_t *opio,
		void *buf, size_t size)
{
	ssize_t rc;
	struct filegpf_priv *priv;

	priv = FILE_PRIV(opio);

	GPFDPRINT_PROTO("%s:%s:%i: called (fd: %i, buf: %p, size: %i)\n",
			DEBUG_INFO, priv->fd, buf, size);

	rc = write(priv->fd, buf, size);
	if (rc == -1) rc = errno;

	if (rc != size && rc >= 0) {
		opio->opproto->is_eos = 1;
	}	/* if */

	GPFDPRINT_PROTO("%s:%s:%i: wrote data (%i, %p, %i) - rc (%i)\n",
			DEBUG_INFO, priv->fd, buf, size, rc);

	return rc;
}	/* GPF_FILE_write */


int GPF_FILE_eos(gpf_handle_t handle,
		struct gpf_handle_opio_t *opio)
{
	return opio->opproto->is_eos;
}	/* GPF_FILE_eos */
