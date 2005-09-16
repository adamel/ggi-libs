/*
 ******************************************************************************

 LIBGPF: pipe functions

 Copyright (C) 2003 Vincent Cruz	[vcruz@free.fr]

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

#include "hsv_gpf.h"

static int _HSV_getinfonr(int chain)
{
	switch (chain) {
	case INFOLIST_INPUT:
		return 1;
		
	case INFOLIST_OUTPUT:
		return 1;

	}	/* switch */

	return 0;
}	/* _hsv_getinfonr */


/* fills in the information of pixelformats it can handle
 * from the input
 */
static void _HSV_fillinfo_input(struct gpf_pipeline_item_t *pipeitem,
				struct gpf_infolist_t *item,
				int nr)
{
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(item != NULL, "item == NULL\n");

	/* Initizalize everything with zero */
	memset(&item->pf, 0, sizeof(struct gpf_pixelformat_t));

	/* You may set up common values for all formats here
	 */

	switch (nr) {
	case 0:
		/* Format 1
		 */

		item->pf.cf = GPF_CF_HSV;
		item->pf.flags = GPF_PIPE_DF_HSV | GPF_PIPE_DF_ALLVARIANTS;
	
		LIB_ASSERT(HSV_PRIV(pipeitem)->input_data_size > 0,
			"HSV_PRIV(pipeitem->input_data_size == 0\n");
		item->memory_usage = HSV_PRIV(pipeitem)->input_data_size;
		item->runtime = item->memory_usage * 1.0;
		break;

	default:
		fprintf(stderr, "Unknown nr: %i\n", nr);
		break;
	}	/* switch */

	return;
}	/* _HSV_fillinfo_input */


/* fills in the information of pixelformats it can convert to
 */
static void _HSV_fillinfo_output(struct gpf_pipeline_item_t *pipeitem,
				 struct gpf_infolist_t *item,
				 int nr)
{
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(item != NULL, "item == NULL\n");

	/* Initizalize everything with zero */
	memset(&item->pf, 0, sizeof(struct gpf_pixelformat_t));

	switch (nr) {
	case 0:
		item->pf.cf = GPF_CF_HSV;
		item->pf.flags = GPF_PIPE_DF_HSV | GPF_PIPE_DF_ALLVARIANTS; 

		if (HSV_PRIV(pipeitem)->output_data_size
		  >= HSV_PRIV(pipeitem)->input_data_size)
		{
			item->memory_usage = HSV_PRIV(pipeitem)->output_data_size;
		} else {
			item->memory_usage = HSV_PRIV(pipeitem)->input_data_size;
		}	/* if */

		break;

	default:
		fprintf(stderr, "Unknown nr: %i\n", nr);
		break;
	}	/* switch */

	return;
}	/* _HSV_fillinfo_output */




static void _HSV_fillinfo(struct gpf_pipeline_item_t *pipeitem,
			  struct gpf_infolist_t *item,
			  int nr, int chain)
{
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(item != NULL, "item == NULL\n");

	switch (chain) {
	case INFOLIST_INPUT:
		_HSV_fillinfo_input(pipeitem, item, nr);
		break;

	case INFOLIST_OUTPUT:
		_HSV_fillinfo_output(pipeitem, item, nr);
		break;

	}	/* switch */

	return;
}	/* _HSV_fillinfo */



static struct gpf_infolist_t *_HSV_getInfolist(
					       struct gpf_pipeline_item_t *pipeitem,
					       int chain)
{
	int nr, i;
	struct gpf_infolist_t *head = NULL;
	struct gpf_infolist_t *item = NULL;

	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	nr = _HSV_getinfonr(chain);
	item = _gpfInfoListCreate();
	if (!item) {
		goto err0;
	}	/* if */
	_HSV_fillinfo(pipeitem, item, 0, chain);
	head = item;

	for (i = 1; i < nr; i++) {
		item = _gpfInfoListCreate();
		if (!item) {
			goto err1;
		}	/* if */

		_HSV_fillinfo(pipeitem, item, i, chain);

		_gpfInfoListAppend(head, item);
	}	/* for */


	return head;


err1:
	_gpfInfoListDestroy(&item);
	_gpfInfoListDestroy(&head);
err0:
	return NULL;
}	/* _HSV_getInfolist */



/* connect the items from the input and output information list
 * together, that can be converted from/to.
 */
static int _HSV_connectinfolist(struct gpf_infolist_t *input_head,
				struct gpf_infolist_t *output_head)
{
	struct gpf_infolist_t *input_idx = NULL;
	struct gpf_infolist_t *output_idx = NULL;


	/* This connects all supported formats from the input
	 * with all supported formats going to the output.
	 * That means, that each input-format can be converted
	 * into each output format.
	 * If this is not true to your pipe, change this.
	 */


	for_each_infolist(input_head, input_idx) {
		for_each_infolist(output_head, output_idx) {

			/* Connect all items together */
			_gpfInfoListConnect(input_idx, output_idx);

		}	/* for */
	}	/* for */

	return GGI_OK;
}	/* _HSV_connectinfolist */



int GPF_HSV_getinfolist(struct gpf_pipeline_item_t *pipeitem)
{
	int rc = GGI_OK;

	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	LIB_ASSERT(pipeitem->input_head == NULL,
		"pipeitem->input_head already initialized?\n");
	LIB_ASSERT(pipeitem->output_head == NULL,
		"pipeitem->output_head already initialized?\n");


	pipeitem->input_head = _HSV_getInfolist(pipeitem, INFOLIST_INPUT);
	if (!pipeitem->input_head) {
		goto err0;
	}	/* if */

	pipeitem->output_head = _HSV_getInfolist(pipeitem, INFOLIST_OUTPUT);
	if (!pipeitem->output_head) {
		goto err1;
	}	/* if */

	rc = _HSV_connectinfolist(pipeitem->input_head, pipeitem->output_head);
	LIB_ASSERT(rc == GGI_OK, "rc != GGI_OK\n");

	return rc;

err1:
	_gpfInfoListDestroy(&pipeitem->input_head);
err0:
	return rc;
}	/* GPF_HSV_getinfolist */

