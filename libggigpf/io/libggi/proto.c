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
			int flags)
{
	int rc = GGI_OK;
	struct libggigpf_priv *priv;

	GPFDPRINT_PROTO("%s:%s:%i: called\n", DEBUG_INFO);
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

	priv->read_xoffset = priv->read_yoffset = 0;
	priv->write_xoffset = priv->write_yoffset = 0;
	ggiGetMode(priv->vis, &(priv->mode));

	/* nothing more do here, because we can assume here
	 * that we have a valid ggi visual given by
	 * params.
	 */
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

	GPFDPRINT_PROTO("%s:%s:%i: called\n", DEBUG_INFO);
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
	size_t size_bypp;	/* size bytes per pixel */

	GPFDPRINT_PROTO("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	size_bypp = size / GT_ByPP(priv->mode.graphtype);

#warning Handle case of "query_count = 1 and 3"

	switch (priv->opmode) {
	case OPMODE_FRAME:
		width = priv->mode.virt.x;
		height = priv->mode.virt.y;

		if (priv->read_xoffset > 0) {
			/* complete line */
			width = priv->mode.virt.x - priv->read_xoffset;

			if (size_bypp < width) width = size_bypp;

			ggiGetBox(priv->vis, priv->read_xoffset,
					priv->read_yoffset,
					width, 1, buf);
			buf += width * GT_ByPP(priv->mode.graphtype);
			size_bypp -= width;
			priv->read_xoffset += width;

			if (priv->read_xoffset >= priv->mode.virt.x) {
				priv->read_xoffset = 0;
				priv->read_yoffset++;
			}	/* if */
			if (priv->read_yoffset >= priv->mode.virt.y) {
				priv->read_xoffset = 0;
				priv->read_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->read_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->read_yoffset < priv->mode.virt.y);
		}	/* if */


		width = priv->mode.virt.x;
		height = size_bypp / width;
		if (size_bypp % width != 0) height--;
		ggiGetBox(priv->vis, priv->read_xoffset, priv->read_yoffset,
				width, height, buf);
		buf += (width * GT_ByPP(priv->mode.graphtype)) * height;
		size_bypp -= (width * height);
		priv->read_xoffset += width;
		priv->read_yoffset += height;

		if (priv->read_xoffset >= priv->mode.virt.x) {
			priv->read_xoffset = 0;
		}	/* if */
		if (priv->read_yoffset >= priv->mode.virt.y) {
			priv->read_yoffset = 0;
			priv->read_xoffset = 0;
			opio->opproto->is_eof = 1;
		}	/* if */

		LIB_ASSERT(priv->read_xoffset < priv->mode.virt.x);
		LIB_ASSERT(priv->read_yoffset < priv->mode.virt.y);

		if (size_bypp > 0) {
			LIB_ASSERT(size_bypp < priv->mode.virt.x);
			width = priv->mode.virt.x - priv->read_xoffset;

			if (size_bypp < width) width = size_bypp;

			ggiGetHLine(priv->vis,
				priv->read_xoffset, priv->read_yoffset,
				width, buf);
			size_bypp -= width;
			LIB_ASSERT(size_bypp == 0);

			priv->read_xoffset += width;
			if (priv->read_xoffset >= priv->mode.virt.x) {
				priv->read_xoffset = 0;
				priv->read_yoffset++;
			}	/* if */
			if (priv->read_yoffset >= priv->mode.virt.y) {
				priv->read_yoffset = 0;
				priv->read_xoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->read_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->read_yoffset < priv->mode.virt.y);
		}	/* if */

		LIB_ASSERT(size_bypp == 0);
		break;


	case OPMODE_HLINE:
		width = priv->mode.virt.x;
		height = priv->mode.virt.y;

		if (priv->read_xoffset > 0) {
			/* complete line */
			width = priv->mode.virt.x - priv->read_xoffset;

			if (size_bypp < width) width = size_bypp;

			ggiGetHLine(priv->vis, priv->read_xoffset, priv->read_yoffset,
					width, buf);
			buf += width * GT_ByPP(priv->mode.graphtype);
			size_bypp -= width;
			priv->read_xoffset += width;

			if (priv->read_xoffset >= priv->mode.virt.x) {
				priv->read_xoffset = 0;
				priv->read_yoffset++;
			}	/* if */
			if (priv->read_yoffset >= priv->mode.virt.y) {
				priv->read_xoffset = 0;
				priv->read_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->read_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->read_yoffset < priv->mode.virt.y);
		}	/* if */


		width = priv->mode.virt.x;
		height = size_bypp / width;
		if (size_bypp % width != 0) height--;
		while (height--) {
			ggiGetHLine(priv->vis, priv->read_xoffset, priv->read_yoffset,
					width, buf);					
			buf += width * GT_ByPP(priv->mode.graphtype);
			size_bypp -= width;
			priv->read_xoffset += width;
			if (priv->read_xoffset >= priv->mode.virt.x) {
				priv->read_xoffset = 0;
				priv->read_yoffset++;
			}	/* if */
			if (priv->read_yoffset >= priv->mode.virt.y) {
				priv->read_xoffset = 0;
				priv->read_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->read_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->read_yoffset < priv->mode.virt.y);
		}	/* while */


		if (size_bypp > 0) {
			LIB_ASSERT(size_bypp < priv->mode.virt.x);
			width = priv->mode.virt.x - priv->read_xoffset;

			if (size_bypp < width) width = size_bypp;

			ggiGetHLine(priv->vis, priv->read_xoffset, priv->read_yoffset,
					width, buf);
			size_bypp -= width;
			LIB_ASSERT(size_bypp == 0);

			priv->read_xoffset += width;
			if (priv->read_xoffset >= priv->mode.virt.x) {
				priv->read_xoffset = 0;
				priv->read_yoffset++;
			}	/* if */
			if (priv->read_yoffset >= priv->mode.virt.y) {
				priv->read_xoffset = 0;
				priv->read_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->read_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->read_yoffset < priv->mode.virt.y);
		}	/* if */

		LIB_ASSERT(size_bypp == 0);
		break;

	case OPMODE_VLINE:
		width = priv->mode.virt.x;
		height = priv->mode.virt.y;

		if (priv->read_yoffset > 0) {
			/* complete line */
			height = priv->mode.virt.y - priv->read_yoffset;

			if (size_bypp < height) height = size_bypp;

			ggiGetVLine(priv->vis,
				priv->read_xoffset, priv->read_yoffset,
				height, buf);
			buf += height * GT_ByPP(priv->mode.graphtype);
			size_bypp -= height;
			priv->read_yoffset += height;

			if (priv->read_yoffset >= priv->mode.virt.y) {
				priv->read_xoffset++;
				priv->read_yoffset = 0;
			}	/* if */
			if (priv->read_xoffset >= priv->mode.virt.x) {
				priv->read_xoffset = 0;
				priv->read_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->read_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->read_yoffset < priv->mode.virt.y);
		}	/* if */


		height = priv->mode.virt.y;
		width = size_bypp / height;
		if (size_bypp % height != 0) width--;
		while (width--) {
			ggiGetVLine(priv->vis,
				priv->read_xoffset, priv->read_yoffset,
				height, buf);					
			buf += height * GT_ByPP(priv->mode.graphtype);
			size_bypp -= height;
			priv->read_yoffset += height;

			if (priv->read_yoffset >= priv->mode.virt.y) {
				priv->read_xoffset++;
				priv->read_yoffset = 0;
			}	/* if */
			if (priv->read_xoffset >= priv->mode.virt.x) {
				priv->read_xoffset = 0;
				priv->read_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->read_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->read_yoffset < priv->mode.virt.y);
		}	/* while */


		if (size_bypp > 0) {
			LIB_ASSERT(size_bypp < priv->mode.virt.y);
			height = priv->mode.virt.y - priv->read_yoffset;

			if (size_bypp < height) height = size_bypp;

			ggiGetVLine(priv->vis,
				priv->read_xoffset, priv->read_yoffset,
				height, buf);
			size_bypp -= height;
			LIB_ASSERT(size_bypp == 0);

			priv->read_yoffset += height;
			if (priv->read_yoffset >= priv->mode.virt.y) {
				priv->read_xoffset++;
				priv->read_yoffset = 0;
			}	/* if */
			if (priv->read_xoffset >= priv->mode.virt.x) {
				priv->read_xoffset = 0;
				priv->read_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->read_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->read_yoffset < priv->mode.virt.y);
		}	/* if */

		LIB_ASSERT(size_bypp == 0);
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
	size_t size_bypp;

	GPFDPRINT_PROTO("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	size_bypp = size / GT_ByPP(priv->mode.graphtype);

#warning Handle case of "query_count = 1 and 3"

	switch (priv->opmode) {
	case OPMODE_FRAME:
		width = priv->mode.virt.x;
		height = priv->mode.virt.y;

		if (priv->write_xoffset > 0) {
			/* complete line */
			width = priv->mode.virt.x - priv->write_xoffset;

			if (size_bypp < width) width = size_bypp;

			ggiPutBox(priv->vis,
				priv->write_xoffset, priv->write_yoffset,
				width, 1, buf);
			buf += width * GT_ByPP(priv->mode.graphtype);
			size_bypp -= width;
			priv->write_xoffset += width;

			if (priv->write_xoffset >= priv->mode.virt.x) {
				priv->write_xoffset = 0;
				priv->write_yoffset++;
			}	/* if */
			if (priv->write_yoffset >= priv->mode.virt.y) {
				priv->write_xoffset = 0;
				priv->write_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->write_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->write_yoffset < priv->mode.virt.y);
		}	/* if */


		width = priv->mode.virt.x;
		height = size_bypp / width;
		if (size_bypp % width != 0) height--;
		ggiPutBox(priv->vis,
			priv->write_xoffset, priv->write_yoffset,
			width, height, buf);
		buf += (width * GT_ByPP(priv->mode.graphtype)) * height;
		size_bypp -= (width * height);
		priv->write_xoffset += width;
		priv->write_yoffset += height;

		if (priv->write_xoffset >= priv->mode.virt.x) {
			priv->write_xoffset = 0;
		}	/* if */
		if (priv->write_yoffset >= priv->mode.virt.y) {
			priv->write_yoffset = 0;
			priv->write_xoffset = 0;
			opio->opproto->is_eof = 1;
		}	/* if */

		LIB_ASSERT(priv->write_xoffset < priv->mode.virt.x);
		LIB_ASSERT(priv->write_yoffset < priv->mode.virt.y);

		if (size_bypp > 0) {
			LIB_ASSERT(size_bypp < priv->mode.virt.x);
			width = priv->mode.virt.x - priv->write_xoffset;

			if (size_bypp < width) width = size_bypp;

			ggiPutHLine(priv->vis,
				priv->write_xoffset, priv->write_yoffset,
				width, buf);
			size_bypp -= width;
			LIB_ASSERT(size_bypp == 0);

			priv->write_xoffset += width;
			if (priv->write_xoffset >= priv->mode.virt.x) {
				priv->write_xoffset = 0;
				priv->write_yoffset++;
			}	/* if */
			if (priv->write_yoffset >= priv->mode.virt.y) {
				priv->write_yoffset = 0;
				priv->write_xoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->write_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->write_yoffset < priv->mode.virt.y);
		}	/* if */

		LIB_ASSERT(size_bypp == 0);
		break;

	case OPMODE_HLINE:
		width = priv->mode.virt.x;
		height = priv->mode.virt.y;

		if (priv->write_xoffset > 0) {
			/* complete line */
			width = priv->mode.virt.x - priv->write_xoffset;

			if (size_bypp < width) width = size_bypp;

			ggiPutHLine(priv->vis,
				priv->write_xoffset, priv->write_yoffset,
				width, buf);
			buf += width * GT_ByPP(priv->mode.graphtype);
			size_bypp -= width;
			priv->write_xoffset += width;

			if (priv->write_xoffset >= priv->mode.virt.x) {
				priv->write_xoffset = 0;
				priv->write_yoffset++;
			}	/* if */
			if (priv->write_yoffset >= priv->mode.virt.y) {
				priv->write_xoffset = 0;
				priv->write_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->write_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->write_yoffset < priv->mode.virt.y);
		}	/* if */


		width = priv->mode.virt.x;
		height = size_bypp / width;
		if (size_bypp % width != 0) height--;
		while (height--) {
			ggiPutHLine(priv->vis,
				priv->write_xoffset, priv->write_yoffset,
				width, buf);					

			buf += width * GT_ByPP(priv->mode.graphtype);
			size_bypp -= width;
			priv->write_xoffset += width;

			if (priv->write_xoffset >= priv->mode.virt.x) {
				priv->write_xoffset = 0;
				priv->write_yoffset++;
			}	/* if */

			if (priv->write_yoffset >= priv->mode.virt.y) {
				priv->write_xoffset = 0;
				priv->write_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->write_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->write_yoffset < priv->mode.virt.y);
		}	/* while */


		if (size_bypp > 0) {
			LIB_ASSERT(size_bypp < priv->mode.virt.x);
			width = priv->mode.virt.x - priv->write_xoffset;

			if (size_bypp < width) width = size_bypp;

			ggiPutHLine(priv->vis,
				priv->write_xoffset, priv->write_yoffset,
				width, buf);
			size_bypp -= width;
			LIB_ASSERT(size_bypp == 0);

			priv->write_xoffset += width;
			if (priv->write_xoffset >= priv->mode.virt.x) {
				priv->write_xoffset = 0;
				priv->write_yoffset++;
			}	/* if */
			if (priv->write_yoffset >= priv->mode.virt.y) {
				priv->write_xoffset = 0;
				priv->write_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->write_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->write_yoffset < priv->mode.virt.y);
		}	/* if */

		LIB_ASSERT(size_bypp == 0);
		break;

	case OPMODE_VLINE:
		width = priv->mode.virt.x;
		height = priv->mode.virt.y;

		if (priv->write_yoffset > 0) {
			/* complete line */
			height = priv->mode.virt.y - priv->write_yoffset;

			if (size_bypp < height) height = size_bypp;

			ggiPutVLine(priv->vis,
				priv->write_xoffset, priv->write_yoffset,
				height, buf);
			buf += height * GT_ByPP(priv->mode.graphtype);
			size_bypp -= height;
			priv->write_yoffset += height;

			if (priv->write_yoffset >= priv->mode.virt.y) {
				priv->write_xoffset++;
				priv->write_yoffset = 0;
			}	/* if */
			if (priv->write_xoffset >= priv->mode.virt.x) {
				priv->write_xoffset = 0;
				priv->write_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->write_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->write_yoffset < priv->mode.virt.y);
		}	/* if */


		height = priv->mode.virt.y;
		width = size_bypp / height;
		if (size_bypp % height != 0) width--;
		while (width--) {
			ggiPutVLine(priv->vis,
				priv->write_xoffset, priv->write_yoffset,
				height, buf);					
			buf += height * GT_ByPP(priv->mode.graphtype);
			size_bypp -= height;
			priv->write_yoffset += height;
			if (priv->write_yoffset >= priv->mode.virt.y) {
				priv->write_xoffset++;
				priv->write_yoffset = 0;
			}	/* if */
			if (priv->write_xoffset >= priv->mode.virt.x) {
				priv->write_xoffset = 0;
				priv->write_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->write_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->write_yoffset < priv->mode.virt.y);
		}	/* while */


		if (size_bypp > 0) {
			LIB_ASSERT(size_bypp < priv->mode.virt.y);
			height = priv->mode.virt.y - priv->write_yoffset;

			if (size_bypp < height) height = size_bypp;

			ggiPutVLine(priv->vis,
				priv->write_xoffset, priv->write_yoffset,
				height, buf);
			size_bypp -= height;
			LIB_ASSERT(size_bypp == 0);

			priv->write_yoffset += height;
			if (priv->write_yoffset >= priv->mode.virt.y) {
				priv->write_xoffset++;
				priv->write_yoffset = 0;
			}	/* if */
			if (priv->write_xoffset >= priv->mode.virt.x) {
				priv->write_xoffset = 0;
				priv->write_yoffset = 0;
				opio->opproto->is_eof = 1;
			}	/* if */

			LIB_ASSERT(priv->write_xoffset < priv->mode.virt.x);
			LIB_ASSERT(priv->write_yoffset < priv->mode.virt.y);
		}	/* if */

		LIB_ASSERT(size_bypp == 0);
		break;

	}	/* switch */

	return rc;
}	/* GPF_proto_write */


static int GPF_proto_feof(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio)
{
	GPFDPRINT_TARGET("%s:%s:%i: is_eof (%i)\n",
			DEBUG_INFO, opio->opproto->is_eof);

	return opio->opproto->is_eof;
}	/* GPF_proto_feof */




int GPF_LIBGGI_doio(gpf_handle_t handle,
		struct gpf_handle_opio_t *opio,
		const char *args, va_list ap)
{
	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	opio->opproto->open = GPF_proto_open;
	opio->opproto->close = GPF_proto_close;

	opio->opproto->read = GPF_proto_read;
	opio->opproto->write = GPF_proto_write;

	opio->opproto->feof = GPF_proto_feof;

	return GGI_OK;
}	/* GPF_LIBGGI_doio */
