/*
 ******************************************************************************

 LIBGPF: libggi io target functions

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

#include "libggi_gpf.h"


int GPF_LIBGGI_open(gpf_handle_t handle, struct gpf_handle_opio_t *opio)
{
	int rc;
	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	rc = opio->opproto->open(handle, opio);
	if (rc != GGI_OK) {
		goto exit;
	}	/* if */

#if 0
	opio->conv->request(hnd, opio,
		GPF_BUFFER, &(priv->buf), );
#endif


exit:
	return rc;
}	/* GPF_LIBGGI_open */


int GPF_LIBGGI_close(gpf_handle_t handle, struct gpf_handle_opio_t *opio)
{
	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	return opio->opproto->close(handle, opio);
}	/* GPF_LIBGGI_close */




int GPF_LIBGGI_selectimage(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio, int num_image)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);


	if (opio->type & GPF_DLTYPE_INPUT) {
		int rc;

		rc = ggiSetReadFrame(priv->vis, num_image);
		ggiSetDisplayFrame(priv->vis, num_image);
		return rc;
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		int rc;

		rc = ggiSetWriteFrame(priv->vis, num_image);
		ggiSetDisplayFrame(priv->vis, num_image);
		return rc;
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_LIBGGI_selectimage */


int GPF_LIBGGI_getselectedimage(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio, int *num_image)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);


	if (opio->type & GPF_DLTYPE_INPUT) {
		*num_image = ggiGetReadFrame(priv->vis);
		return (*num_image > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		*num_image = ggiGetWriteFrame(priv->vis);
		return (*num_image > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_LIBGGI_getselectedimage */


int GPF_LIBGGI_getnumimages(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio, int *num_images)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	return priv->mode.frames;
}	/* GPF_LIBGGI_getnumimages */




int GPF_LIBGGI_startstream(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	handle->started = 1;

	return GGI_OK;
}	/* GPF_LIBGGI_startstream */


int GPF_LIBGGI_stopstream(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	handle->started = 0;

	return GGI_OK;
}	/* GPF_LIBGGI_stopstream */




int GPF_LIBGGI_donextstreamdatablock(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);


	if (gpfIsStopped(handle)) return GGI_OK;

	if (opio->type & GPF_DLTYPE_INPUT) {
		return opio->opproto->read(handle, opio, priv->buf, priv->bufsize);
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		return opio->opproto->write(handle, opio, priv->buf, priv->bufsize);
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_LIBGGI_donextstreamdatablock */
