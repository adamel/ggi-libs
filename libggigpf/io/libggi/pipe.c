/*
 ******************************************************************************

 LIBGPF: libggi io pipeline communication functions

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


#if 0
void *GPF_LIBGGI_pipe_bufquery(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			size_t *size, int *flags)
{
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	LIB_ASSERT(priv->buf == NULL);
	LIB_ASSERT(priv->bufsize == 0);


	/* We can use any kind of buffer. So we
	 * wanna have an external buffer, so
	 * that the input target has a chance to
	 * optimize data-transfer.
	 */
	flags[0] = (GPF_PIPE_BUFADDR_EXTERN |
			GPF_PIPE_BUFSIZE_MAYSMALLER |
			GPF_PIPE_BUFSIZE_MAYBIGGER);

	/* But we tell them, which size we wanna have for
	 * optimal speed.
	 */
	size[0] = priv->mode.virt.x *
		  priv->mode.virt.y *
		  GT_ByPP(priv->mode.graphtype);

	return NULL;
}	/* GPF_LIBGGI_pipe_bufquery */


int GPF_LIBGGI_pipe_bufcheck(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			const void *buf, size_t size,
			int *flags)
{
	int rc = GGI_OK;
	struct libggigpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);

	/* We accept any buffer-alignment,
	 * so we only check the size.
	 */
	if (size <= 0) {
		/* obviously too less memory, so fail
		 */
		rc = GGI_ENOTALLOC;
		flags[0] = GPF_PIPE_BUFSIZE_TOOSMALL;
	}	/* if */

	return rc;
}	/* GPF_LIBGGI_pipe_bufcheck */



int GPF_LIBGGI_pipe_colorquery(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			struct gpf_pixelformat_t *pf,
			const struct gpf_pixelformat_t *pf_input,
			const struct gpf_pixelformat_t *pf_output)
{
	struct libggigpf_priv *priv;
	const ggi_pixelformat *ggi_pf = NULL;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = LIBGGI_PRIV(opio);


	if (!(pf[0].flags & GPF_PIPE_DF_GIVEMEINFORMATION)) {
		return GGI_OK;
	}	/* if */


	ggi_pf = ggiGetPixelFormat(priv->vis);

	memset(pf, 0, sizeof(struct gpf_pixelformat_t));
	pf[0].cf = GPF_CF_LIBGGI;
	pf[0].size = GT_SIZE(priv->mode.graphtype);
	pf[0].depth = GT_DEPTH(priv->mode.graphtype);
	pf[0].type.rgba.red_mask = ggi_pf[0].red_mask;
	pf[0].type.rgba.red_shift = ggi_pf[0].red_shift;
	pf[0].type.rgba.green_mask = ggi_pf[0].green_mask;
	pf[0].type.rgba.green_shift = ggi_pf[0].green_shift;
	pf[0].type.rgba.blue_mask = ggi_pf[0].blue_mask;
	pf[0].type.rgba.blue_shift = ggi_pf[0].blue_shift;
	pf[0].type.rgba.alpha_mask = ggi_pf[0].alpha_mask;
	pf[0].type.rgba.alpha_shift = ggi_pf[0].alpha_shift;



	switch (priv->colorquery_count) {
	case 0:
		/* native RGB format
		 */

		if (GT_SCHEME(priv->mode.graphtype) == GT_GREYSCALE) {
			pf[0].flags = GPF_PIPE_DF_GREYSCALE;
		}	/* if */

		switch (GT_SIZE(priv->mode.graphtype)) {
		case 1:
		case 2:
		case 4:
		case 8:
		case 16:
		case 24:
			pf[0].type.rgba.alpha_mask = 0;
			pf[0].type.rgba.alpha_shift = 0;
			break;

		default:
			break;
		}	/* switch */


		memcpy(&priv->pf, pf,
			sizeof(struct gpf_pixelformat_t));
		priv->colorquery_count++;
		break;

	case 1:
		/* RGB: r16g16b16a16
		 */

		pf[0].flags = 0;

		pf[0].size = sizeof(ggi_color);
		pf[0].depth = sizeof(ggi_color);

		pf[0].type.rgba.red_mask = 0xFFFF;
		pf[0].type.rgba.red_shift = 0;
		pf[0].type.rgba.green_mask = 0xFFFF;
		pf[0].type.rgba.green_shift = 0;
		pf[0].type.rgba.blue_mask = 0xFFFF;
		pf[0].type.rgba.blue_shift = 0;
		pf[0].type.rgba.alpha_mask = 0xFFFF;
		pf[0].type.rgba.alpha_shift = 0;

		memcpy(&priv->pf, pf,
			sizeof(struct gpf_pixelformat_t));
		priv->colorquery_count++;
		break;

	case 2:
		/* RAW format with extra information:
		 * native RGB format
		 */

		if (GT_SCHEME(priv->mode.graphtype) == GT_GREYSCALE) {
			pf[0].flags = GPF_PIPE_DF_GREYSCALE;
		}	/* if */

		switch (GT_SIZE(priv->mode.graphtype)) {
		case 1:
		case 2:
		case 4:
		case 8:
		case 16:
		case 24:
			pf[0].type.rgba.alpha_mask = 0;
			pf[0].type.rgba.alpha_shift = 0;
			break;

		default:
			break;
		}	/* switch */

		pf[0].flags |= GPF_PIPE_DF_RAW;
		memcpy(&priv->pf, pf,
			sizeof(struct gpf_pixelformat_t));
		priv->colorquery_count++;
		break;

	default:
		/* RAW format with extra information:
		 * RGB format: r16g16b16a16
		 */

		pf[0].flags = GPF_PIPE_DF_RAW
			| GPF_PIPE_DF_NOMOREALTERNATIVES;

		pf[0].size = sizeof(ggi_color);
		pf[0].depth = sizeof(ggi_color);

		pf[0].type.rgba.red_mask = 0xFFFF;
		pf[0].type.rgba.red_shift = 0;
		pf[0].type.rgba.green_mask = 0xFFFF;
		pf[0].type.rgba.green_shift = 0;
		pf[0].type.rgba.blue_mask = 0xFFFF;
		pf[0].type.rgba.blue_shift = 0;
		pf[0].type.rgba.alpha_mask = 0xFFFF;
		pf[0].type.rgba.alpha_shift = 0;

		memcpy(&priv->pf, pf,
			sizeof(struct gpf_pixelformat_t));
		break;
	}	/* switch */

	GPFDPRINT_PIPE("%s:%s:%i: (%X) leave\n", DEBUG_INFO,
			pf[0].flags);

	return GGI_OK;
}	/* GPF_LIBGGI_pipe_colorquery */
#endif


#define INPUT   0
#define OUTPUT  1


static int _LIBGGI_getinfonr(int chain)
{
	switch (chain) {
	case INPUT:
		return 1;

	case OUTPUT:
		return 1;

	}	/* switch */

	return 0;
}	/* _LIBGGI_getinfonr */


/* fills in the information of pixelformats it can handle
 * from the input
 */
static void _LIBGGI_fillinfo_input(struct gpf_infolist_t *item,
				int nr)
{
	switch (nr) {
	case 0:
		memset(&item->pf, 0,
			sizeof(struct gpf_pixelformat_t));
		item->pf.cf = GPF_CF_RGBA;

#warning Check, if this is correct due to cut/copy/paste
		item->pf.flags = GPF_PIPE_DF_RGBA | GPF_PIPE_DF_ALLVARIANTS;
		break;
	default:
		fprintf(stderr, "Unknown nr: %i\n", nr);
		break;
	}	/* switch */

	return;
}	/* _LIBGGI_fillinfo_input */


/* fills in the information of pixelformats it can convert to
 */
static void _LIBGGI_fillinfo_output(struct gpf_infolist_t *item,
				int nr)
{
	switch (nr) {
	case 0:
		memset(&item->pf, 0,
			sizeof(struct gpf_pixelformat_t));
		item->pf.cf = GPF_CF_RGBA;
		item->pf.flags = GPF_PIPE_DF_RGBA | GPF_PIPE_DF_ALLVARIANTS;
		break;
	default:
		fprintf(stderr, "Unknown nr: %i\n", nr);
		break;
	}	/* switch */

	return;
}	/* _LIBGGI_fillinfo_output */




static void _LIBGGI_fillinfo(struct gpf_infolist_t *item,
			int nr, int chain)
{
	switch (chain) {
	case INPUT:
		_LIBGGI_fillinfo_input(item, nr);
		break;

	case OUTPUT:
		_LIBGGI_fillinfo_output(item, nr);
		break;

	}	/* switch */

	return;
}	/* _LIBGGI_fillinfo */



static struct gpf_infolist_t *_LIBGGI_getInfolist(int chain)
{
	int nr, i;
	struct gpf_infolist_t *head = NULL;
	struct gpf_infolist_t *item = NULL;


	nr = _LIBGGI_getinfonr(chain);
	item = _gpfInfoListCreate();
	if (!item) {
		goto err0;
	}	/* if */
	_LIBGGI_fillinfo(item, 0, chain);
	head = item;

	for (i = 1; i < nr; i++) {
		item = _gpfInfoListCreate();
		if (!item) {
			goto err1;
		}	/* if */

		_LIBGGI_fillinfo(item, i, chain);

		_gpfInfoListAppend(head, item);
	}	/* for */


	return head;


err1:
	_gpfInfoListDestroy(&item);
	_gpfInfoListDestroy(&head);
err0:
	return NULL;
}	/* _LIBGGI_getInfolist */


#if 0
/* connect the items from the input and output information list
 * together, that can be converted from/to.
 */
static int _LIBGGI_connectinfolist(struct gpf_infolist_t *input_head,
				struct gpf_infolist_t *output_head)
{
	struct gpf_infolist_t *input_idx = NULL;
	struct gpf_infolist_t *output_idx = NULL;

	for_each_infolist(input_head, input_idx) {
		for_each_infolist(output_head, output_idx) {

			/* Connect all items together */
			_gpfInfoListConnect(input_idx, output_idx);

		}	/* for */
	}	/* for */

	return GGI_OK;
}	/* _LIBGGI_connectinfolist */
#endif



int GPF_LIBGGI_pipe_getinfolist(struct gpf_pipeline_item_t *pipe)
{
	int rc = GGI_OK;

	LIB_ASSERT(pipe != NULL);

	LIB_ASSERT(pipe->input_head == NULL);
	LIB_ASSERT(pipe->output_head == NULL);


	pipe->input_head = _LIBGGI_getInfolist(INPUT);
	if (!pipe->input_head) {
		goto err0;
	}	/* if */

	pipe->output_head = _LIBGGI_getInfolist(OUTPUT);
	if (!pipe->output_head) {
		goto err1;
	}	/* if */

#if 0
	rc = _LIBGGI_connectinfolist(pipe->input_head, pipe->output_head);
	LIB_ASSERT(rc == GGI_OK);
#endif

	return rc;

err1:
	_gpfInfoListDestroy(&pipe->input_head);
err0:
	return rc;
}	/* GPF_LIBGGI_pipe_getinfolist */
