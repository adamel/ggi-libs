/*
 ******************************************************************************

 LIBGPF: libggi io target functions (read/write)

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


static int GPF_proto_open(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			const char *location, int flags)
{
	int rc = GGI_OK;
	struct libggigpf_priv *priv;

	GPFDPRINT_LIBS("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	LIB_ASSERT(priv->vis != NULL);

	if (priv->openvis) {
		priv->vis = ggiOpen( (priv->target[0] == '\0') ?
				NULL : priv->target );
		if (!priv->vis) {
			rc = GGI_ENOMEM;
			goto err0;
		}	/* if */

		ggiCheckMode(priv->vis, &(priv->mode));
		rc = ggiSetMode(priv->vis, &(priv->mode));
		if (rc != GGI_OK) {
			goto err1;
		}	/* if */

		return GGI_OK;
	}	/* if */

	/* nothing to do here, because we can assume here
	 * that we have a valid ggi visual given by
	 * params.
	 */
	ggiGetMode(priv->vis, &(priv->mode));

	return GGI_OK;

err1:
	ggiClose(priv->vis);
err0:
	return rc;
}	/* GPF_proto_open */


static int GPF_proto_close(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_LIBS("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	LIB_ASSERT(priv->vis != NULL);

	if (priv->openvis) {
		ggiClose(priv->vis);
	}	/* if */

	/* The visual given by a parameter must be
	 * closed external.
	 */
	return GGI_OK;
}	/* GPF_proto_close */




static ssize_t GPF_proto_read(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	int rc = GGI_OK;
	struct libggigpf_priv *priv;
	size_t width, height;

	GPFDPRINT_LIBS("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	switch (priv->opmode) {
	case OPMODE_FRAME:

		width = priv->mode.virt.x;
		height = priv->mode.virt.y;

		if (priv->xoffset > 0) {
			/* complete line */
			width = priv->mode.virt.x - priv->xoffset;

			if (size < width) width = size;

			ggiGetBox(priv->vis, priv->xoffset, priv->yoffset,
					width, 1, buf);
			buf += width * GT_ByPP(priv->mode.graphtype);
			size -= width * GT_ByPP(priv->mode.graphtype);
			priv->xoffset += width;
			priv->yoffset++;

			if (priv->xoffset >= priv->mode.virt.x) {
				priv->xoffset = 0;
			}	/* if */
			if (priv->yoffset >= priv->mode.virt.y) {
				priv->yoffset = 0;
			}	/* if */

			LIB_ASSERT(priv->xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->yoffset < priv->mode.virt.y);
		}	/* if */


		height = size / priv->mode.virt.x;
		ggiGetBox(priv->vis, priv->xoffset, priv->yoffset,
				priv->mode.virt.x, height, buf);
		buf += width * GT_ByPP(priv->mode.graphtype);
		size -= width * GT_ByPP(priv->mode.graphtype);
		priv->xoffset += priv->mode.virt.x;
		priv->yoffset += height;

		if (priv->xoffset >= priv->mode.virt.x) {
			priv->xoffset = 0;
		}	/* if */
		if (priv->yoffset >= priv->mode.virt.y) {
			priv->yoffset = 0;
		}	/* if */
		LIB_ASSERT(priv->xoffset < priv->mode.virt.x);
		LIB_ASSERT(priv->yoffset < priv->mode.virt.y);

		if (size > 0) {
			width = priv->mode.virt.x - priv->xoffset;

			if (size < width) width = size;

			ggiGetBox(priv->vis, priv->xoffset, priv->yoffset,
					width, 1, buf);
			size -= width * GT_ByPP(priv->mode.graphtype);
			LIB_ASSERT(size == 0);

			priv->xoffset += width;
			priv->yoffset++;
			if (priv->xoffset >= priv->mode.virt.x) {
				priv->xoffset = 0;
			}	/* if */
			if (priv->yoffset >= priv->mode.virt.y) {
				priv->yoffset = 0;
			}	/* if */

			LIB_ASSERT(priv->xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->yoffset < priv->mode.virt.y);
		}	/* if */

		LIB_ASSERT(size == 0);
		break;


	case OPMODE_HLINE:
		break;

	case OPMODE_VLINE:
		break;

	}	/* switch */

	return rc;
}	/* GPF_proto_read */


static ssize_t GPF_proto_write(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	int rc = GGI_OK;
	struct libggigpf_priv *priv;
	size_t width, height;

	GPFDPRINT_LIBS("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	switch (priv->opmode) {
	case OPMODE_FRAME:

		width = priv->mode.virt.x;
		height = priv->mode.virt.y;

		if (priv->xoffset > 0) {
			/* complete line */
			width = priv->mode.virt.x - priv->xoffset;

			if (size < width) width = size;

			ggiPutBox(priv->vis, priv->xoffset, priv->yoffset,
					width, 1, buf);
			buf += width * GT_ByPP(priv->mode.graphtype);
			size -= width * GT_ByPP(priv->mode.graphtype);
			priv->xoffset += width;
			priv->yoffset++;

			if (priv->xoffset >= priv->mode.virt.x) {
				priv->xoffset = 0;
			}	/* if */
			if (priv->yoffset >= priv->mode.virt.y) {
				priv->yoffset = 0;
			}	/* if */

			LIB_ASSERT(priv->xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->yoffset < priv->mode.virt.y);
		}	/* if */


		height = size / priv->mode.virt.x;
		ggiPutBox(priv->vis, priv->xoffset, priv->yoffset,
				priv->mode.virt.x, height, buf);
		buf += width * GT_ByPP(priv->mode.graphtype);
		size -= width * GT_ByPP(priv->mode.graphtype);
		priv->xoffset += priv->mode.virt.x;
		priv->yoffset += height;

		if (priv->xoffset >= priv->mode.virt.x) {
			priv->xoffset = 0;
		}	/* if */
		if (priv->yoffset >= priv->mode.virt.y) {
			priv->yoffset = 0;
		}	/* if */
		LIB_ASSERT(priv->xoffset < priv->mode.virt.x);
		LIB_ASSERT(priv->yoffset < priv->mode.virt.y);

		if (size > 0) {
			width = priv->mode.virt.x - priv->xoffset;

			if (size < width) width = size;

			ggiPutBox(priv->vis, priv->xoffset, priv->yoffset,
					width, 1, buf);
			size -= width * GT_ByPP(priv->mode.graphtype);
			LIB_ASSERT(size == 0);

			priv->xoffset += width;
			priv->yoffset++;
			if (priv->xoffset >= priv->mode.virt.x) {
				priv->xoffset = 0;
			}	/* if */
			if (priv->yoffset >= priv->mode.virt.y) {
				priv->yoffset = 0;
			}	/* if */

			LIB_ASSERT(priv->xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->yoffset < priv->mode.virt.y);
		}	/* if */

		LIB_ASSERT(size == 0);
		break;

	case OPMODE_HLINE:
		break;

	case OPMODE_VLINE:
		break;

	}	/* switch */

	return rc;
}	/* GPF_proto_write */





int GPF_LIBGGI_init(gpf_handle_t handle,
		struct gpf_handle_opio_t *opio,
		const char *args, va_list ap)
{
	GPFDPRINT_LIBS("%s:%s:%i: called\n", DEBUG_INFO);

	opio->opproto->open = GPF_proto_open;
	opio->opproto->close = GPF_proto_close;

	opio->opproto->read = GPF_proto_read;
	opio->opproto->write = GPF_proto_write;

	return GGI_OK;
}	/* GPF_LIBGGI_init */
