/*
 ******************************************************************************

 LIBGPF: pipe functions

 Copyright (C) 2001-2003 Christoph Egger	[Christoph_Egger@t-online.de]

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


#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "config.h"
#include <ggi/internal/gpf.h>
#include <ggi/internal/gpf_pipe.h>
#include <ggi/internal/gpf_internal.h>
#include <ggi/internal/gpf_debug.h>


/*******************************
 * Pipline Item Helpers
 */

static int _gpfCompareRGBA(const struct gpf_pixelformat_t *pf_src,
			const struct gpf_pixelformat_t *pf_sink)
{
	LIB_ASSERT(pf_src != NULL, "pf_src == NULL\n");
	LIB_ASSERT(pf_sink != NULL, "pf_sink == NULL\n");


	DPRINT_PIPEMGR("compare two RGBA pixelformats now:\n");

	if (pf_src->depth != pf_sink->depth) {
		DPRINT_PIPEMGR(" bitdepth doesn't fit: %i != %i\n",
				pf_src->depth, pf_sink->depth);
		return 0;
	}	/* if */

	if (pf_src->size != pf_sink->size) {
		DPRINT_PIPEMGR(" size per pixel doesn't fit: %i != %i\n",
				pf_src->size, pf_sink->size);
		return 0;
	}	/* if */

	if ((LIBGPF_PF_RGBA(pf_src).red_mask !=
		LIBGPF_PF_RGBA(pf_sink).red_mask)
	|| (LIBGPF_PF_RGBA(pf_src).green_mask !=
		LIBGPF_PF_RGBA(pf_sink).green_mask)
	|| (LIBGPF_PF_RGBA(pf_src).blue_mask !=
		LIBGPF_PF_RGBA(pf_sink).blue_mask))
	{
		DPRINT_PIPEMGR(" rgb bitmask doesn't fit\n");
		return 0;
	}	/* if */

	if ((LIBGPF_PF_RGBA(pf_src).alpha_mask != 0)
	   && (LIBGPF_PF_RGBA(pf_sink).alpha_mask != 0))
	{
		if (LIBGPF_PF_RGBA(pf_src).alpha_mask
		   != LIBGPF_PF_RGBA(pf_sink).alpha_mask)
		{
			DPRINT_PIPEMGR(" alpha bitmask doesn't fit\n");
			return 0;
		}	/* if */
	}	/* if */


	DPRINT_PIPEMGR(" pf_src and pf_sink fits together\n");
	return 1;
}	/* _gpfCompareRGBA */



static int _gpfCompareHSV(const struct gpf_pixelformat_t *pf_src,
			const struct gpf_pixelformat_t *pf_sink)
{
	LIB_ASSERT(pf_src != NULL, "pf_src == NULL\n");
	LIB_ASSERT(pf_sink != NULL, "pf_sink == NULL\n");

	DPRINT_PIPEMGR("compare two HSV pixelformats now:\n");

	fprintf(stderr, "fixme: implement _gpfCompareHSV()\n");

	return 0;
}	/* _gpfCompareHSV */


static int _gpfCompareYUV(const struct gpf_pixelformat_t *pf_src,
			const struct gpf_pixelformat_t *pf_sink)
{
	LIB_ASSERT(pf_src != NULL, "pf_src == NULL\n");
	LIB_ASSERT(pf_sink != NULL, "pf_sink == NULL\n");

	DPRINT_PIPEMGR("compare two YUV pixelformats now:\n");

	fprintf(stderr, "fixme: implement _gpfCompareYUV()\n");

	return 0;
}	/* _gpfCompareYUV */



static int _gpfCompareYIQ(const struct gpf_pixelformat_t *pf_src,
			const struct gpf_pixelformat_t *pf_sink)
{
	LIB_ASSERT(pf_src != NULL, "pf_src == NULL\n");
	LIB_ASSERT(pf_sink != NULL, "pf_sink == NULL\n");

	DPRINT_PIPEMGR("compare two YIQ pixelformats now:\n");

	fprintf(stderr, "fixme: implement _gpfCompareYIQ()\n");

	return 0;
}	/* _gpfCompareYIQ */



static int _gpfCompareYCBCR(const struct gpf_pixelformat_t *pf_src,
			const struct gpf_pixelformat_t *pf_sink)
{
	LIB_ASSERT(pf_src != NULL, "pf_src == NULL\n");
	LIB_ASSERT(pf_sink != NULL, "pf_sink == NULL\n");

	DPRINT_PIPEMGR("compare two YCBCR pixelformats now:\n");

	fprintf(stderr, "fixme: implement _gpfCompareYCBCR()\n");

	return 0;
}	/* _gpfCompareYCBCR */



static int _gpfCompareEntries(struct gpf_infolist_t *input,
			struct gpf_infolist_t *output)
{
	LIB_ASSERT(input != NULL, "input == NULL\n");
	LIB_ASSERT(output != NULL, "output == NULL\n");

	if (input->pf.cf == GPF_CF_RAW) return 1;
	if (output->pf.cf == GPF_CF_RAW) return 1;

	if (input->pf.cf != output->pf.cf) return 0;

	if ((input->pf.flags & GPF_PIPE_DF_ALLVARIANTS)
	   == GPF_PIPE_DF_ALLVARIANTS)
	{
		DPRINT_PIPEMGR("input (%p) accepts all variants\n",
				input);
		return 1;
	}	/* if */

	if ((output->pf.flags & GPF_PIPE_DF_ALLVARIANTS)
	   == GPF_PIPE_DF_ALLVARIANTS)
	{
		DPRINT_PIPEMGR("output (%p) accepts all variants\n",
				output);
		return 1;
	}	/* if */


	/* Now we can assume, that the colorspaces
	 * are identical.
	 */
	switch (input->pf.cf) {
	case GPF_CF_RGBA:
		return _gpfCompareRGBA(&input->pf, &output->pf);

	case GPF_CF_HSV:
		return _gpfCompareHSV(&input->pf, &output->pf);

	case GPF_CF_YUV:
		return _gpfCompareYUV(&input->pf, &output->pf);

	case GPF_CF_YIQ:
		return _gpfCompareYIQ(&input->pf, &output->pf);

	case GPF_CF_YCbCr:
		return _gpfCompareYCBCR(&input->pf, &output->pf);

	default:
		fprintf(stderr, "%s:%s:%i: fixme: unknown colorspace: %i\n",
			DEBUG_INFO, input->pf.cf);
		return 0;

	}	/* switch */

	return 1;
}	/* _gpfCompareEntries */






/********************************
 * InfoList - Linklist
 */
#if 0	/* Defined, but unused */
int  _gpfInfoListConnectAppend(struct gpf_infolist_t *inflist,
				struct gpf_infolist_link_t *linkto)
{
	struct gpf_infolist_link_t *_index = NULL;

	LIB_ASSERT(inflist != NULL, "inflist == NULL\n");
	LIB_ASSERT(linkto != NULL, "linkto == NULL\n");

	/* go to last element */
	if (inflist->linkto_head == NULL) {
		inflist->linkto_head = linkto;
		return GGI_OK;
	}	/* if */
	for (_index = inflist->linkto_head;
		_index->next != NULL;
		_index = _index->next);

	_index->next = linkto;

	return GGI_OK;
}	/* _gpfInfoListConnectAppend */
#endif

int _gpfInfoListConnect(struct gpf_infolist_t *input_item,
			struct gpf_infolist_t *output_item)
{
	struct gpf_infolist_link_t *_index = NULL;

	if (input_item->linkto_head == NULL) {
		input_item->linkto_head = calloc(1,
				sizeof(struct gpf_infolist_link_t));
		if (!input_item) return GGI_ENOMEM;

		/* connect first item */
		input_item->linkto_head->linkto = output_item;
		return GGI_OK;
	}	/* if */

	/* goto last element */
	for (_index = input_item->linkto_head;
				_index->next != NULL;
				_index = _index->next);

	_index->next = calloc(1, sizeof(struct gpf_infolist_link_t));
	if (!_index->next) {
		fprintf(stderr, "out of memory\n");
		return GGI_ENOMEM;
	}	/* if */

	/* connect here */
	_index->linkto = output_item;

	return GGI_OK;
}	/* _gpfInfoListConnect */


int _gpfInfoListUnconnect(struct gpf_infolist_t *item)
{
	struct gpf_infolist_link_t *_index = NULL;
	struct gpf_infolist_link_t *tmp = NULL;

	_index = item->linkto_head;
	while (_index != NULL) {
		tmp = _index->next;
		free(_index);
		_index = tmp;
	}	/* while */

	item->linkto_head = NULL;

	return GGI_OK;
}	/* _gpfInfoListUnconnect */




/********************************
 * InfoList
 */

struct gpf_infolist_t *_gpfInfoListCreate(void)
{
	struct gpf_infolist_t *item = NULL;

	item = calloc(1, sizeof(struct gpf_infolist_t));

	return item;
}	/* _gpfInfoListCreate */


int _gpfInfoListDestroy(struct gpf_infolist_t **head)
{
	struct gpf_infolist_t *_index = NULL;
	struct gpf_infolist_t *tmp = NULL;

	LIB_ASSERT(head != NULL, "head == NULL\n");

	_index = head[0];
	while (_index != NULL) {
		tmp = _index->next;

		if (_index->linkto_head != NULL) {
			_gpfInfoListUnconnect(_index);
		}	/* if */

		free(_index);
		_index = tmp;
	}	/* while */

	head[0] = NULL;

	return GGI_OK;
}	/* _gpfInfoListDestroy */


int _gpfInfoListAppend(struct gpf_infolist_t *head,
			struct gpf_infolist_t *item)
{
	struct gpf_infolist_t *_index = NULL;

	LIB_ASSERT(item != NULL, "item == NULL\n");
	LIB_ASSERT(head != NULL, "head == NULL\n");

	_gpfInfoListGotoLastOne(head, _index);
	LIB_ASSERT(_index != NULL, "_index == NULL\n");
	LIB_ASSERT(_index->next == NULL, "_index->next == NULL\n");

	_index->next = item;

	return GGI_OK;
}	/* _gpfInfoListAppend */


static int _gpfInfoListSetMarkPos(struct gpf_pipeline_item_t *pipeitem,
			struct gpf_infolist_t *infolist,
			int sortof, int nr)
{
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(infolist != NULL, "infolist == NULL\n");
	LIB_ASSERT(nr == 0 || nr == 1, "nr < 0 or > 1\n");
	LIB_ASSERT(sortof == 0 || sortof == 1, "sortof < 0 or > 1\n");

	pipeitem->mark[sortof][nr] = infolist;

	if (_gpfPipelineItemIsTarget(pipeitem)) {
		LIB_ASSERT(infolist->runtime > 0, "runtime <= 0\n");
		LIB_ASSERT(infolist->memory_usage > 0, "memory_usage <= 0\n");

		pipeitem->runtime = infolist->runtime;
		pipeitem->memory_usage = infolist->memory_usage;
		goto exit;
	}	/* if */

	if (sortof == PIPELINEITEM_FITS && nr == INFOLIST_OUTPUT) {
		LIB_ASSERT(infolist->runtime > 0, "runtime <= 0\n");
		LIB_ASSERT(infolist->memory_usage > 0, "memory_usage <= 0\n");

		pipeitem->runtime = infolist->runtime;
		pipeitem->memory_usage = infolist->memory_usage;
	}	/* if */

exit:
	return GGI_OK;
}	/* _gpfInfoListSetMarkPos */


static struct gpf_infolist_t *_gpfInfoListGetMarkPos(
				struct gpf_pipeline_item_t *pipeitem,
				int sortof, int nr)
{
	struct gpf_infolist_t *infolist;

	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(nr == 0 || nr == 1, "nr < 0 or > 1\n");
	LIB_ASSERT(sortof == 0 || sortof == 1, "sortof < 0 or > 1\n");

	infolist = pipeitem->mark[sortof][nr];

	return infolist;
}	/* _gpfInfoListGetMarkPos */


static int _gpfInfoListClearMarkPos(struct gpf_pipeline_item_t *pipeitem,
				int sortof, int nr)
{
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(nr == 0 || nr == 1, "nr < 0 or > 1\n");
	LIB_ASSERT(sortof == 0 || sortof == 1, "sortof < 0 or > 1\n");

	pipeitem->mark[sortof][nr] = NULL;

	if (sortof == PIPELINEITEM_FITS && nr == INFOLIST_OUTPUT) {
		pipeitem->runtime = 0.0f;
		pipeitem->memory_usage = 0.0f;
	}	/* if */

	return GGI_OK;
}	/* _gpfInfoListClearMarkPos */








/********************************
 * Pipeline Item Helpers
 */

static ssize_t _gpfPipelineItemRead(struct gpf_pipeline_item_t *pipeitem,
				size_t size, size_t maxsize)
{
	char *bufc;

	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(pipeitem->buf_conv != NULL, "buf_conv == NULL\n");
	LIB_ASSERT(pipeitem->buf_conv_size > 0, "buf_conv_size == 0\n");
	LIB_ASSERT(PIPE_READBUF(pipeitem) != NULL, "PIPE_READBUF() == NULL\n");
	LIB_ASSERT(size <= pipeitem->buf_conv_size, "size > buf_conv_size\n");

	bufc = (char *)PIPE_READBUF(pipeitem);
	bufc += PIPE_READBUFPOS(pipeitem);

	if (maxsize > PIPE_READBUFSIZE(pipeitem)) {
		maxsize = PIPE_READBUFSIZE(pipeitem);
	}	/* if */

	if ((PIPE_READBUFPOS(pipeitem) + size) > maxsize) {
		if (PIPE_READBUFPOS(pipeitem) >= maxsize) {
			return 0;
		}	/* if */

		size = maxsize - PIPE_READBUFPOS(pipeitem);
		LIB_ASSERT(size >= 0, "size == 0\n");
		if (size == 0) {
			/* EOS case */
			return 0;
		}	/* if */

		PIPE_READBUFPOS(pipeitem) += size;
		memcpy(pipeitem->buf_conv, bufc, size);
		return size;
	}	/* if */

	PIPE_READBUFPOS(pipeitem) += size;
	memcpy(pipeitem->buf_conv, bufc, size);

	return size;
}	/* _gpfPipelineItemRead */


static ssize_t _gpfPipelineItemWrite(struct gpf_pipeline_item_t *pipeitem,
				size_t size, size_t maxsize)
{
	char *bufc;

	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(pipeitem->buf_conv != NULL, "buf_conv == NULL\n");
	LIB_ASSERT(pipeitem->buf_conv_size > 0, "buf_conv_size == 0\n");
	LIB_ASSERT(PIPE_WRITEBUF(pipeitem) != NULL, "PIPE_WRITEBUF() == NULL\n");
	LIB_ASSERT(size <= pipeitem->buf_conv_size, "size > buf_conv_size\n");

	bufc = (char *)PIPE_WRITEBUF(pipeitem);
	bufc += PIPE_WRITEBUFPOS(pipeitem);

	if (maxsize > PIPE_WRITEBUFSIZE(pipeitem)) {
		maxsize = PIPE_WRITEBUFSIZE(pipeitem);
	}	/* if */

	if ((PIPE_WRITEBUFPOS(pipeitem) + size) > maxsize) {
		if (PIPE_WRITEBUFPOS(pipeitem) >= maxsize) {
			return 0;
		}	/* if */

		size = maxsize - PIPE_WRITEBUFPOS(pipeitem);
		LIB_ASSERT(size >= 0, "size < 0\n");
		if (size == 0) return 0;

		PIPE_WRITEBUFPOS(pipeitem) += size;
		memcpy(bufc, pipeitem->buf_conv, size);
		return size;
	}	/* if */

	PIPE_WRITEBUFPOS(pipeitem) += size;
	memcpy(bufc, pipeitem->buf_conv, size);

	return size;
}	/* _gpfPipelineItemWrite */






/********************************
 * Pipeline Items
 */

struct gpf_pipeline_item_t *_gpfPipelineItemCreate(void)
{
	struct gpf_pipeline_item_t *pipeitem = NULL;

	pipeitem = calloc(1, sizeof(struct gpf_pipeline_item_t));

	return pipeitem;
}	/* _gpfPipelineItemCreate */


int _gpfPipelineItemDestroy(struct gpf_pipeline_item_t **pipeitem)
{
	int rc = GGI_OK;

	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(pipeitem[0] != NULL, "pipeitem[0] == NULL\n");

	if (_gpfPipelineItemIsTarget(pipeitem[0])) {

		free(pipeitem[0]);
		pipeitem[0] = NULL;
		return GGI_OK;
	}	/* if */


	/* this item belongs to no target
	 */
	rc = _gpfInfoListDestroy(&(pipeitem[0]->input_head));
	if (rc != GGI_OK) {
		/* an error occured */
		goto exit;
	}	/* if */
	rc = _gpfInfoListDestroy(&(pipeitem[0]->output_head));
	if (rc != GGI_OK) {
		/* an error occured */
		goto exit;
	}	/* if */

	rc = _gpfClosePipe(pipeitem);
	LIB_ASSERT(rc == GGI_OK, "_gpfClosePipe() failed\n");
	LIB_ASSERT(pipeitem[0] == NULL, "pipitem[0] != NULL\n");

exit:
	return rc;
}	/* _gpfPipelineItemDestroy */


int _gpfPipelineItemIsTarget(struct gpf_pipeline_item_t *pipeitem)
{
	LIB_ASSERT(pipeitem != NULL, "pipitem == NULL\n");

	return pipeitem->istarget;
}	/* _gpfPipelineItemIsTarget */



int _gpfPipelineItemAppend(struct gpf_pipeline_t *pipeline,
			struct gpf_pipeline_item_t *pipeitem)
{
	struct gpf_pipeline_item_t *_index = NULL;

	LIB_ASSERT(pipeline != NULL, "pipeline == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(pipeitem->next == NULL, "pipitem->next != NULL\n");

	if (pipeline->item_head == NULL) {

		/* this is the first item in this list
		 */
		pipeline->item_head = pipeitem;
		LIB_ASSERT(pipeitem->prev == NULL, "pipeitem->prev != NULL\n");

		return GGI_OK;
	}	/* if */

	_gpfPipelineItemGotoLastOne(pipeline, _index);
	LIB_ASSERT(_index != NULL, "_index == NULL\n");
	LIB_ASSERT(_index->next == NULL, "_index->next != NULL\n");

	_index->next = pipeitem;
	pipeitem->prev = _index;

	return GGI_OK;
}	/* _gpfPipelineItemAppend */


int _gpfPipelineItemInsert(struct gpf_pipeline_item_t *item,
			struct gpf_pipeline_item_t *pipe2)
{
	LIB_ASSERT(item != NULL, "item == NULL\n");
	LIB_ASSERT(pipe2 != NULL, "pipe2 == NULL\n");
	LIB_ASSERT(pipe2->next == NULL, "pipe2->next != NULL\n");
	LIB_ASSERT(pipe2->prev == NULL, "pipe2->prev != NULL\n");

	pipe2->next = item->next;
	item->next = pipe2;

	pipe2->prev = item;
	if (pipe2->next != NULL) {
		pipe2->next->prev = pipe2;
	}	/* if */

	return GGI_OK;
}	/* _gpfPipelineItemInsert */


int _gpfPipelineItemRemove(struct gpf_pipeline_item_t *item,
			struct gpf_pipeline_item_t *pipe2)
{
	LIB_ASSERT(item != NULL, "item == NULL\n");
	LIB_ASSERT(item->next == pipe2, "item->next != pipe2\n");
	LIB_ASSERT(pipe2 != NULL, "pipe2 == NULL\n");

	item->next = pipe2->next;
	if (item->next != NULL) {
		item->next->prev = item;
	}	/* if */

	pipe2->next = NULL;
	pipe2->prev = NULL;

	return GGI_OK;
}	/* _gpfPipelineItemRemove */



int _gpfPipelineItemIsEqual(struct gpf_pipeline_item_t *pipe1,
			struct gpf_pipeline_item_t *pipe2)
{
	int equal;
	struct gpf_infolist_t *pipe1_idx = NULL;
	struct gpf_infolist_t *pipe2_idx = NULL;

	LIB_ASSERT(pipe1 != NULL, "pipe1 == NULL\n");
	LIB_ASSERT(pipe2 != NULL, "pipe2 == NULL\n");

	if (pipe1 == pipe2) {
		fprintf(stderr, "%s:%s:%i: pointer equals\n",
			DEBUG_INFO);
		return 1;
	}	/* if */

	/* Compare input */
	if ((pipe1->input_head != NULL) && (pipe2->input_head != NULL)) {
		for (pipe1_idx = pipe1->input_head,
			pipe2_idx = pipe2->input_head;
			pipe1_idx != NULL && pipe2_idx != NULL;
			pipe1_idx = pipe1_idx->next,
			pipe2_idx = pipe2_idx->next)
		{
			equal = _gpfCompareEntries(pipe1_idx, pipe2_idx);
			if (!equal) {
				DPRINT_PIPEMGR("%s:%s:%i: input don't equals\n",
						DEBUG_INFO);
				return 0;
			}	/* if */

		}	/* for */
	}	/* if */

	/* Compare output */
	if ((pipe1->output_head != NULL) && (pipe2->output_head != NULL)) {
		for (pipe1_idx = pipe1->output_head,
			pipe2_idx = pipe2->output_head;
			pipe1_idx != NULL && pipe2_idx != NULL;
			pipe1_idx = pipe1_idx->next,
			pipe2_idx = pipe2_idx->next)
		{
			equal = _gpfCompareEntries(pipe1_idx, pipe2_idx);
			if (!equal) {
				DPRINT_PIPEMGR("%s:%s:%i: output don't equals\n",
						DEBUG_INFO);
				return 0;
			}	/* if */

		}	/* for */
	}	/* if */

	DPRINT_PIPEMGR("%s:%s:%i: items are equal\n",
			DEBUG_INFO);
	return 1;
}	/* _gpfPipelineItemIsEqual */



static double _gpfPipelineItemGetRuntime(struct gpf_pipeline_item_t *pipeitem)
{
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(pipeitem->runtime > 0, "pipeitem->runtime <= 0\n");

	return pipeitem->runtime;
}	/* _gpfPipelineItemGetRuntime */


static size_t _gpfPipelineItemGetMemoryUsage(struct gpf_pipeline_item_t *pipeitem)
{
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(pipeitem->memory_usage > 0, "memory_usage <= 0\n");

	return pipeitem->memory_usage;
}	/* _gpfPipelineItemGetMemoryUsage */





static int _gpfPipelineItemHasAllVariants(struct gpf_pipeline_item_t *pipeitem, int chain)
{
	int flags = 0;

	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	switch (chain) {
	case INFOLIST_INPUT:
		if (PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT) == NULL) {
			return 0;
		}	/* if */

		flags = PIPELINEITEM_MARK(pipeitem, INFOLIST_OUTPUT)->pf.flags;
		break;

	case INFOLIST_OUTPUT:
		if (PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT) == NULL) {
			return 0;
		}	/* if */
		flags = PIPELINEITEM_MARK(pipeitem, INFOLIST_INPUT)->pf.flags;
		break;

	default:
		gpfPanic("%s:%s:%i: Unknown chain: %i\n",
			DEBUG_INFO, chain);
	}	/* switch */

	if (flags & GPF_PIPE_DF_ALLVARIANTS) {
		DPRINT_PIPEMGR("pipe: %p on chain %i has allvariants\n",
				pipeitem, chain);
		return 1;
	}	/* if */

	return 0;
}	/* _gpfPipelineItemHasAllVariants */



static int _gpfPipelineItemMakesSense(struct gpf_pipeline_item_t *source,
				struct gpf_pipeline_item_t *sink)
{
	int tmp1, tmp2;

	tmp1 = _gpfPipelineItemHasAllVariants(source, INFOLIST_OUTPUT);
	tmp2 = _gpfPipelineItemHasAllVariants(sink, INFOLIST_INPUT);

	if (!(tmp1 && tmp2)) return 1;

	if (source->prev != NULL) {
		tmp1 = _gpfPipelineItemHasAllVariants(source->prev,
							INFOLIST_OUTPUT);
		if (!tmp1) return 1;

		/* That equals to a raw transfer through
		 * additional pipe sublib
		 */
		DPRINT_PIPEMGR("%s:%s:%i: this pipe item makes no sense!\n",
				DEBUG_INFO);
		return 0;
	}	/* if */
	if (sink->next != NULL) {
		tmp1 = _gpfPipelineItemHasAllVariants(sink->next,
			INFOLIST_INPUT);
		if (!tmp1) return 1;

		/* That equals to a raw transfer through
		 * additional pipe sublib
		 */
		DPRINT_PIPEMGR("%s:%s:%i: this pipe item makes no sense!\n",
				DEBUG_INFO);
		return 0;
	}	/* if */

	return 1;
}	/* _gpfPipelineItemMakesSense */




static int  _gpfPipelineItemFits(struct gpf_pipeline_item_t *source,
			struct gpf_pipeline_item_t *sink)
{
	int found = 0;

	struct gpf_infolist_t *index_src = NULL;
	struct gpf_infolist_t *index_sink = NULL;

	LIB_ASSERT(source != NULL, "source == NULL\n");
	LIB_ASSERT(sink != NULL, "sink == NULL\n");

	index_src = _gpfInfoListGetMarkPos(source,
				PIPELINEITEM_FITS, INFOLIST_INPUT);
	index_sink = _gpfInfoListGetMarkPos(sink,
				PIPELINEITEM_FITS, INFOLIST_OUTPUT);

	if (index_sink == NULL) {
		index_sink = sink->input_head;
	} else {
		/* continue with next item */
		index_sink = index_sink->next;
	}	/* if */

	if (index_src == NULL) {
		index_src = source->output_head;
	} else {
		/* continue with next item */
		index_src = index_src->next;
		if (index_sink == NULL) index_sink = sink->input_head;
	}	/* if */


	while (index_src != NULL) {
		while (index_sink != NULL) {

			found = _gpfCompareEntries(index_src, index_sink);
			if (found) {
				_gpfInfoListSetMarkPos(source, index_src,
						PIPELINEITEM_FITS,
						INFOLIST_INPUT);
				_gpfInfoListSetMarkPos(sink, index_sink,
						PIPELINEITEM_FITS,
						INFOLIST_OUTPUT);
				DPRINT_PIPEMGR("items fits together\n");

				if (_gpfPipelineItemMakesSense(source, sink)) {
					/* items fits together */
					return 1;
				}	/* if */

				return 0;
			}	/* if */

			index_sink = index_sink->next;
		}	/* while */

		index_sink = sink->input_head;
		index_src = index_src->next;
	}	/* while */

	/* items don't fit */

	LIB_ASSERT(found == 0, "found != 0\n");

	_gpfInfoListClearMarkPos(source,
			PIPELINEITEM_FITS, INFOLIST_INPUT);
	_gpfInfoListClearMarkPos(sink,
			PIPELINEITEM_FITS, INFOLIST_OUTPUT);

	return 0;
}	/* _gpfPipelineItemFits */



enum gpf_pipe_sublib_t {

	GPF_SUBLIB_RGBA		= 0,
	GPF_SUBLIB_YUV		= 1,

	GPF_SUBLIB_MAXNUM	= 2,
	GPF_SUBLIB_UNDEFINED	= GPF_SUBLIB_MAXNUM+1,
};

static char *sublibname[GPF_SUBLIB_MAXNUM] = {

	"rgba",
	"yuv",
};


static int _gpfPipelineItemFindString(char *pipe_string,
			struct gpf_pipeline_item_t *prev,
			struct gpf_pipeline_item_t *next)
{
	struct gpf_infolist_t *prev_idx = NULL;
	struct gpf_infolist_t *next_idx = NULL;

	struct gpf_pixelformat_t *pf_input = NULL;
	struct gpf_pixelformat_t *pf_output = NULL;
	enum gpf_pipe_sublib_t input_sublib, output_sublib;

	LIB_ASSERT(pipe_string != NULL, "pipe_string == NULL\n");
	LIB_ASSERT(prev != NULL, "prev == NULL\n");
	LIB_ASSERT(next != NULL, "next == NULL\n");
	LIB_ASSERT(prev->output_head != NULL, "output_head == NULL\n");
	LIB_ASSERT(next->input_head != NULL, "input_head == NULL\n");


	prev_idx = _gpfInfoListGetMarkPos(prev,
				PIPELINEITEM_FINDSTRING, INFOLIST_INPUT);
	next_idx = _gpfInfoListGetMarkPos(next,
				PIPELINEITEM_FINDSTRING, INFOLIST_OUTPUT);

	if (next_idx == NULL) {
		next_idx = next->input_head;
	} else {
		/* continue with next item */
		next_idx = next_idx->next;
	}	/* if */

	if (prev_idx == NULL) {
		prev_idx = prev->output_head;
	} else {
		/* continue with next item */
		prev_idx = prev_idx->next;
		if (next_idx == NULL) next_idx = next->input_head;
	}	/* if */


	while (prev_idx != NULL) {

		pf_output = &prev_idx->pf;
		while (next_idx != NULL) {

			pf_input = &next_idx->pf;

			input_sublib = GPF_SUBLIB_UNDEFINED;
			output_sublib = GPF_SUBLIB_UNDEFINED;

			switch (pf_input[0].cf) {
			case GPF_CF_RGBA:
				input_sublib = GPF_SUBLIB_RGBA;
				break;
			case GPF_CF_YUV:
				input_sublib = GPF_SUBLIB_YUV;
				break;
			default:
				input_sublib = GPF_SUBLIB_UNDEFINED;
				break;
			}	/* switch */


			switch (pf_output[0].cf) {
			case GPF_CF_RGBA:
				output_sublib = GPF_SUBLIB_RGBA;
				break;
			case GPF_CF_YUV:
				output_sublib = GPF_SUBLIB_YUV;
				break;
			default:
				output_sublib = GPF_SUBLIB_UNDEFINED;
				break;
			}	/* switch */

			if ((input_sublib == GPF_SUBLIB_UNDEFINED)
			   || (output_sublib == GPF_SUBLIB_UNDEFINED))
			{
				next_idx = next_idx->next;
				continue;
			}	/* if */


			if (input_sublib == output_sublib) {
				if (_gpfCompareEntries(next_idx, prev_idx)) {
					DPRINT_PIPEMGR("using found pipe "
						"sublib would result in raw "
						"transfer ==> through away\n");

					/* raw transfer through an _additional_ pipe sublib
					 * never makes sense, because:
					 * - it never speeds a transfer up
					 * - it never reduces the needed amount of memory
					 * => search for another alternate
					 */
					next_idx = next_idx->next;
					continue;
				}	/* if */
			}	/* if */


			/* add "pipe-" prefix to string */
#ifdef HAVE_SNPRINTF
			snprintf(pipe_string, GGI_MAX_APILEN, "pipe-%s2%s",
				sublibname[input_sublib],
				sublibname[output_sublib]);
#else
			sprintf(pipe_string, "pipe-%s2%s",
				sublibname[input_sublib],
				sublibname[output_sublib]);
#endif

			_gpfInfoListSetMarkPos(prev, prev_idx,
					PIPELINEITEM_FINDSTRING,
					INFOLIST_INPUT);
			_gpfInfoListSetMarkPos(next, next_idx,
					PIPELINEITEM_FINDSTRING,
					INFOLIST_OUTPUT);


			DPRINT_PIPEMGR("pipe string = %s\n",
					pipe_string);
			return 1;
		}	/* while */
		if (next_idx == NULL) next_idx = next->input_head;
		prev_idx = prev_idx->next;

	}	/* while */

	DPRINT_PIPEMGR("no (more) suitable string found\n");

	_gpfInfoListClearMarkPos(prev,
			PIPELINEITEM_FINDSTRING, INFOLIST_INPUT);
	_gpfInfoListClearMarkPos(next,
			PIPELINEITEM_FINDSTRING, INFOLIST_OUTPUT);

	return 0;
}	/* _gpfPipelineItemFindString */



struct gpf_pipeline_item_t *_gpfPipelineItemClone(
			struct gpf_pipeline_item_t *pipeitem)
{
	int rc;
	struct gpf_pipeline_item_t *pipe_new = NULL;

	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	if (_gpfPipelineItemIsTarget(pipeitem)) {
		pipe_new = _gpfPipelineItemCreate();
		if (!pipe_new) {
			/* no mem */
			goto err0;
		}	/* if */

		memcpy(pipe_new, pipeitem,
			sizeof(struct gpf_pipeline_item_t));
		pipe_new->next = pipe_new->prev = NULL;
	} else {
		pipe_new = _gpfOpenPipe(pipeitem->pipe_string);
		if (!pipe_new) {
			/* no mem */
			goto err0;
		}	/* if */

		LIB_ASSERT(pipeitem->prev != NULL, "pipeitem->prev == NULL\n");
		LIB_ASSERT(pipeitem->next != NULL, "pipeitem->next == NULL\n");
		pipe_new->getformat(pipe_new, pipeitem->prev, INFOLIST_OUTPUT);
		pipe_new->getformat(pipe_new, pipeitem->next, INFOLIST_INPUT);

		rc = pipe_new->getinfolist(pipe_new);
		if (rc != GGI_OK) {
			goto err1;
		}	/* if */
	}	/* if */

	return pipe_new;

err1:
	_gpfPipelineItemDestroy(&pipe_new);
err0:
	LIB_ASSERT(pipe_new == NULL, "pipe_new != NULL\n");
	return NULL;
}	/* _gpfPipelineItemClone */








/********************************
 * Pipeline
 */

struct gpf_pipeline_t *_gpfPipelineCreate(void)
{
	struct gpf_pipeline_t *pipeline = NULL;

	pipeline = calloc(1, sizeof(struct gpf_pipeline_t));

	return pipeline;
}	/* _gpfPipelineCreate */


int _gpfPipelineDestroy(struct gpf_pipeline_t **pipeline_head,
			struct gpf_pipeline_t *except_pipeline)
{
	int rc = GGI_OK;
	struct gpf_pipeline_t *pipeline_idx = NULL;
	struct gpf_pipeline_t *pipeline_tmp = NULL;

	struct gpf_pipeline_item_t *item_idx = NULL;
	struct gpf_pipeline_item_t *item_tmp = NULL;

	LIB_ASSERT(pipeline_head != NULL, "pipeline_head == NULL\n");

	if (pipeline_head[0] == NULL) {
		goto exit;
	}	/* if */

	pipeline_idx = pipeline_head[0];
	while (pipeline_idx != NULL) {

		/* skip the pipeline we don't destroy */
		if (pipeline_idx == except_pipeline) {
			pipeline_idx = pipeline_idx->next;
			continue;
		}	/* if */

		pipeline_tmp = pipeline_idx->next;

		item_idx = pipeline_idx->item_head;
		while (item_idx != NULL) {
			item_tmp = item_idx->next;
			rc = _gpfPipelineItemDestroy(&item_idx);
			LIB_ASSERT(rc == GGI_OK,
				"_gpfPipelineItemDestroy() failed\n");

			item_idx = item_tmp;
		}	/* while */

		free(pipeline_idx);
		pipeline_idx = pipeline_tmp;
	}	/* for */

	pipeline_head[0] = except_pipeline;
	if (except_pipeline != NULL) {
		except_pipeline->next = NULL;
	}	/* if */

exit:
	LIB_ASSERT(rc == GGI_OK, "do not return success on error\n");
	return rc;
}	/* _gpfPipelineDestroy */


static int _gpfPipelineAppend(struct gpf_pipeline_t *pipeline_head,
			struct gpf_pipeline_t *pipeline_append)
{
	struct gpf_pipeline_t *_index = NULL;

	LIB_ASSERT(pipeline_head != NULL, "pipeline_head == NULL\n");
	LIB_ASSERT(pipeline_append != NULL, "pipeline_append == NULL\n");

	/* goto last item/element */
	_gpfPipelineGotoLastOne(pipeline_head, _index);
	LIB_ASSERT(_index != NULL, "_index == NULL\n");
	LIB_ASSERT(_index->next == NULL, "_index->next != NULL\n");

	_index->next = pipeline_append;
	LIB_ASSERT(pipeline_append->next == NULL,
			"pipeline_append->next != NULL\n");

	return GGI_OK;
}	/* _gpfPipelineAppend */


int  _gpfPipelineRemoveItem(struct gpf_pipeline_t *pipeline,
				struct gpf_pipeline_item_t *pipeitem)
{
	int rc = GGI_OK;
	struct gpf_pipeline_item_t *prev_pipe = NULL;

	LIB_ASSERT(pipeline != NULL, "pipeline == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");


	if (pipeline->item_head == pipeitem) {
		pipeline->item_head = pipeitem->next;
		pipeitem->next = NULL;
		return rc;
	}	/* if */

	for_each_pipeline_item_c(pipeline,
				prev_pipe->next != pipeitem,
				prev_pipe);
	LIB_ASSERT(prev_pipe != NULL, "prev_pipe == NULL\n");

	rc = _gpfPipelineItemRemove(prev_pipe, pipeitem);
	LIB_ASSERT(rc == GGI_OK, "do not return success on error");

	return rc;
}	/* _gpfPipelineRemoveItem */


int _gpfPipelineIsEqual(struct gpf_pipeline_t *pipeline1,
			struct gpf_pipeline_t *pipeline2)
{
	struct gpf_pipeline_item_t *_index1 = NULL;
	struct gpf_pipeline_item_t *_index2 = NULL;

	LIB_ASSERT(pipeline1 != NULL, "pipeline1 == NULL\n");
	LIB_ASSERT(pipeline2 != NULL, "pipeline2 == NULL\n");

	if (pipeline1 == pipeline2) {
		DPRINT_PIPEMGR("%s:%s:%i: pointer equals\n",
			DEBUG_INFO);
		return 1;
	}	/* if */

	_index1 = pipeline1->item_head;
	_index2 = pipeline2->item_head;

	while ((_index1 != NULL) && (_index2 != NULL)) {

		if (!_gpfPipelineItemIsEqual(_index1, _index2)) {
			DPRINT_PIPEMGR("%s:%s:%i: don't equals\n",
					DEBUG_INFO);
			return 0;
		}	/* if */

		_index1 = _index1->next;
		_index2 = _index2->next;
	}	/* while */

	if ((_index1 == NULL) && (_index2 == NULL)) {
		DPRINT_PIPEMGR("%s:%s:%i: equals\n",
				DEBUG_INFO);
		return 1;
	}	/* if */

	if (_index1 == NULL) {
		DPRINT_PIPEMGR("%s:%s:%i: don't equals\n",
				DEBUG_INFO);
		return 0;
	}	/* if */
	if (_index2 == NULL) {
		DPRINT_PIPEMGR("%s:%s:%i: don't equals\n",
				DEBUG_INFO);
		return 0;
	}	/* if */

	DPRINT_PIPEMGR("%s:%s:%i: equals\n", DEBUG_INFO);
	return 1;
}	/* _gpfPipelineIsEqual */


int _gpfPipelineIsUnique(struct gpf_pipeline_t *pipeline_head,
                        struct gpf_pipeline_t *pipeline)
{
	struct gpf_pipeline_t *_index = NULL;

	LIB_ASSERT(pipeline != NULL, "pipeline == NULL\n");

	if (pipeline_head == NULL) {
		/* It's assumed here, that pipeline
		 * is the first pipeline being created.
		 * So it's always unique.
		 */
		DPRINT_PIPEMGR("first pipeline (%p) is always unique :)\n");
		return 1;
	}	/* if */

	LIB_ASSERT(pipeline_head != NULL, "pipeline_head == NULL\n");

	for_each_pipeline(pipeline_head, _index) {

		if (_index == pipeline) continue;

		/* compare pipelines */
		if (_gpfPipelineIsEqual(pipeline, _index)) {
			DPRINT_PIPEMGR("pipeline (%p) is not unique\n",
					pipeline);
			return 0;
		}	/* if */
	}	/* for */

	DPRINT_PIPEMGR("pipeline (%p) is unique\n", pipeline);
	return 1;
}	/* _gpfPipelineIsUnique */



static double _gpfPipelineComputeRuntime(struct gpf_pipeline_t *pipeline)
{
	double runtime = 0.0;
	struct gpf_pipeline_item_t *_index = NULL;

	for_each_pipeline_item(pipeline, _index) {
		runtime += _gpfPipelineItemGetRuntime(_index);
	}	/* for */

	DPRINT_PIPEMGR("pipeline (%p) has a runtime of %lf\n",
			pipeline, runtime);

	return runtime;
}	/* _gpfPipelineComputeRuntime */


static size_t _gpfPipelineGetMemoryUsage(struct gpf_pipeline_t *pipeline)
{
	size_t memory_usage = 0;
	struct gpf_pipeline_item_t *_index = NULL;

	for_each_pipeline_item(pipeline, _index) {
		memory_usage += _gpfPipelineItemGetMemoryUsage(_index);
	}	/* for */

	DPRINT_PIPEMGR("pipeline (%p) requires %i bytes memory\n",
			pipeline, memory_usage);

	return memory_usage;
}	/* _gpfPipelineGetMemoryUsage */



struct gpf_pipeline_t *_gpfPipelineSelect(struct gpf_pipeline_t *pipeline_head,
					struct gpf_properties_t *props)
{
	struct gpf_pipeline_t *_index = NULL;
	struct gpf_pipeline_t *best_pipeline = NULL;


	double diff_ratio, best_diff_ratio;
	double runtime, best_runtime;
	size_t memory_usage, best_memory_usage;


	LIB_ASSERT(pipeline_head != NULL, "pipeline_head == NULL\n");
	LIB_ASSERT(props != NULL, "props == NULL\n");

	diff_ratio = best_diff_ratio = 0.0;

	/* maximum positive value */
	memory_usage = best_memory_usage = (~0U) >> 1;

	runtime = best_runtime = (double)memory_usage;


	switch (props->flags & GPF_PIPE_MASK) {
	case (GPF_PIPE_OPT4MEMORY | GPF_PIPE_OPT4SPEED):

		DPRINT_PIPEMGR("searching for proper speed<->memory ratio\n");
		if (props->speed_memory_ratio < 1E-5) {
			fprintf(stderr, "%s:%s:%i: no proper speed<->memory"
				"optimization ratio given\n",
				DEBUG_INFO);
			return NULL;
		}	/* if */

		for_each_pipeline(pipeline_head, _index) {

			runtime = _gpfPipelineComputeRuntime(_index);
			memory_usage = _gpfPipelineGetMemoryUsage(_index);
			diff_ratio = runtime / memory_usage;

			diff_ratio = fabs(props->speed_memory_ratio
					- diff_ratio);

			if (diff_ratio < best_diff_ratio) {
				best_diff_ratio = diff_ratio;
				best_pipeline = _index;
			}	/* if */
		}	/* for */
		break;


	case (GPF_PIPE_OPT4MEMORY):

		DPRINT_PIPEMGR("searching for pipeline requiring the less memory\n");
		for_each_pipeline(pipeline_head, _index) {

			runtime = _gpfPipelineComputeRuntime(_index);
			memory_usage = _gpfPipelineGetMemoryUsage(_index);

			if (memory_usage < best_memory_usage) {
				best_memory_usage = memory_usage;
				best_pipeline = _index;
			}	/* if */
		}	/* for */
		break;


	case (GPF_PIPE_OPT4SPEED):

		DPRINT_PIPEMGR("searching for the fastest pipeline\n");
		for_each_pipeline(pipeline_head, _index) {

			runtime = _gpfPipelineComputeRuntime(_index);
			memory_usage = _gpfPipelineGetMemoryUsage(_index);

			if (runtime < best_runtime) {
				best_runtime = runtime;
				best_pipeline = _index;
			}	/* if */
		}	/* for */
		break;

	default:
		/* Unknown flags */
		fprintf(stderr, "%s:%s:%i: Unknown flags: %X (%X)\n",
			DEBUG_INFO, props->flags & GPF_PIPE_MASK,
			props->flags);
		return NULL;
	}	/* switch */


	return best_pipeline;
}	/* _gpfPipelineSelect */



struct gpf_pipeline_item_t *_gpfPipelineFindSuitableItem(
					struct gpf_pipeline_t *pipeline,
					struct gpf_pipeline_item_t *prev,
					struct gpf_pipeline_item_t *next)
{
	struct gpf_pipeline_item_t *pipeitem = NULL;
	char pipe_string[GGI_MAX_APILEN];
	int found;


	LIB_ASSERT(pipeline != NULL, "pipeline == NULL\n");
	LIB_ASSERT(prev != NULL, "prev == NULL\n");
	LIB_ASSERT(next != NULL, "next == NULL\n");

	found = _gpfPipelineItemFindString(pipe_string, prev, next);
	if (!found) {
		/* no matching pipe available */
		goto err0;
	}	/* if */

	DPRINT_PIPEMGR("opening pipe = %s\n", pipe_string);
	pipeitem = _gpfOpenPipe(pipe_string);
	if (!pipeitem) {
		goto err0;
	}	/* if */

	return pipeitem;

err0:
	return NULL;
}	/* _gpfPipelineFindSuitableItem */


struct gpf_pipeline_t *_gpfPipelineClone(struct gpf_pipeline_t *pipeline)
{
	int rc;
	struct gpf_pipeline_t *pipeline_new = NULL;
	struct gpf_pipeline_item_t *_index = NULL;
	struct gpf_pipeline_item_t *pipe_new = NULL;

	LIB_ASSERT(pipeline != NULL, "pipeline == NULL\n");

	pipeline_new = _gpfPipelineCreate();
	if (!pipeline_new) {
		/* no mem */
		goto err0;
	}	/* if */

	for_each_pipeline_item(pipeline, _index) {
		pipe_new = _gpfPipelineItemClone(_index);
		if (!pipe_new) {
			/* no mem */
			goto err1;
		}	/* if */

		rc = _gpfPipelineItemAppend(pipeline_new, pipe_new);
		LIB_ASSERT(rc == GGI_OK, "_gpfPipelineItemAppend() failed\n");
	}	/* for */

	return pipeline_new;

err1:
	_gpfPipelineDestroy(&pipeline_new, NULL);
err0:
	LIB_ASSERT(pipeline_new == NULL, "_gpfPipelineDestroy() failed in error path\n");
	return NULL;
}	/* _gpfPipelineClone */


struct gpf_pipeline_t *_gpfPipelineFind(
				struct gpf_handle_pipeline_t *hnd_pipeline,
				struct gpf_pipeline_t *head)
{
	int rc;
	int found;
	struct gpf_pipeline_t *pipeline = NULL;

	struct gpf_pipeline_item_t *source = NULL;
	struct gpf_pipeline_item_t *sink = NULL;

	struct gpf_pipeline_item_t *item_idx = NULL;
	struct gpf_pipeline_item_t *pipeitem = NULL;


	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");

	if (head == NULL) {
		DPRINT_PIPEMGR("Try to build the first pipeline\n");
		DPRINT_PIPEMGR("First step is to clone the targets\n");

		/* ah - we create the first pipeline at all
		 */
		pipeline = _gpfPipelineCreate();
		if (!pipeline) {
			rc = GGI_ENOMEM;
			goto err0;
		}	/* if */

		/* The input target sends data through the pipeline.
		 * So the input target shows the pipeline, what
		 * it can offer as its "output".
		 */

		rc = hnd_pipeline->opio_input->pipe_getinfolist(
						hnd_pipeline->opio_input);
		LIB_ASSERT(rc == GGI_OK, "pipe_getinfolist(input) failed\n");
		if (rc != GGI_OK) {
			goto err1;
		}	/* if */

		/* The output target revieves data from a pipe.
		 * So the output target shows the pipeline, what
		 * it can handle as its "input".
		 */

		rc = hnd_pipeline->opio_output->pipe_getinfolist(
						hnd_pipeline->opio_output);
		LIB_ASSERT(rc == GGI_OK, "pipe_getinfolist(output) failed\n");
		if (rc != GGI_OK) {
			goto err1;
		}	/* if */

		source = _gpfPipelineItemClone(hnd_pipeline->opio_input->pipeitem);
		if (!source) {
			rc = GGI_ENOMEM;
			goto err2;
		}	/* if */

		sink = _gpfPipelineItemClone(hnd_pipeline->opio_output->pipeitem);
		if (!sink) {
			rc = GGI_ENOMEM;
			goto err3;
		}	/* if */

		LIB_ASSERT(_gpfPipelineItemIsTarget(source) != 0,
			"_gpfPipelineItemIsTarget(source) == 0\n");
		LIB_ASSERT(_gpfPipelineItemIsTarget(sink) != 0,
			"_gpfPipelineItemsIsTarget(sink) == 0\n");

		pipeline->item_head = source;

		rc = _gpfPipelineItemAppend(pipeline, sink);
		LIB_ASSERT(rc == GGI_OK, "_gpfPipelineItemAppend() failed\n");

	} else {
		struct gpf_pipeline_t *_index = NULL;

		DPRINT_PIPEMGR("Clone previous found pipeline\n");

		/* We clone the last created pipeline, so that
		 * we can continue searching for another pipeline
		 * from the last point.
		 */

		_gpfPipelineGotoLastOne(head, _index);
		pipeline = _gpfPipelineClone(_index);
		if (!pipeline) {
			rc = GGI_ENOMEM;
			goto err0;
		}	/* if */

		source = pipeline->item_head;
		_gpfPipelineItemGotoLastOne(pipeline, item_idx);
		sink = item_idx;

	}	/* if */


	found = 0;
	item_idx = pipeline->item_head;
	while (item_idx->next != NULL) {

		DPRINT_PIPEMGR("compare items %p with %p\n",
				item_idx, item_idx->next);
		found = _gpfPipelineItemFits(item_idx, item_idx->next);
		if (found) {
			item_idx = item_idx->next;
			continue;
		}	/* if */

		DPRINT_PIPEMGR("need to find a suitable pipeitem\n");
		pipeitem = _gpfPipelineFindSuitableItem(pipeline,
						item_idx, item_idx->next);
		if (!pipeitem) {
			/* no suitable pipe item found */
			DPRINT_PIPEMGR("no suitable pipeitem found\n");
			break;
		}	/* if */

		rc = _gpfPipelineItemInsert(item_idx, pipeitem);
		LIB_ASSERT(rc == GGI_OK, "_gpfPipelineItemInsert() failed\n");

		LIB_ASSERT(pipeitem->prev != NULL, "pipeitem->prev == NULL\n");
		LIB_ASSERT(pipeitem->next != NULL, "pipeitem->next == NULL\n");

		pipeitem->getformat(pipeitem, pipeitem->prev, INFOLIST_OUTPUT);
		pipeitem->getformat(pipeitem, pipeitem->next, INFOLIST_INPUT);

		/* Ok, here we can assume, that there are no nonsense
		 * combinations.
		 */
		pipeitem->prev->getformat(pipeitem->prev, pipeitem,
					INFOLIST_INPUT);

		pipeitem->getinfolist(pipeitem);

		if (!_gpfPipelineIsUnique(head, pipeline)) {
			_gpfPipelineItemRemove(item_idx, pipeitem);
			DPRINT_PIPEMGR("pipeline (%p) is not unique - retry\n",
					pipeline);

			_gpfPipelineItemDestroy(&pipeitem);

			continue;
		}	/* if */


		LIB_ASSERT(item_idx->next != NULL, "item_idx->next == NULL\n");
		LIB_ASSERT(item_idx->next->next != NULL, "item_idx->next->next == NULL\n");

		_gpfInfoListClearMarkPos(item_idx,
				PIPELINEITEM_FITS, INFOLIST_INPUT);
		_gpfInfoListClearMarkPos(item_idx->next->next,
				PIPELINEITEM_FITS, INFOLIST_OUTPUT);


		/* don't go one step ahead to force a recheck,
		 * that the found sublib actually fits
		 */
	}	/* while */

	if (!found) goto err1;

	DPRINT_PIPEMGR("  found pipeline = %p\n", pipeline);
	LIB_ASSERT(found != 0, "do not return success on failure\n");
	return pipeline;

err3:
	_gpfPipelineItemDestroy(&sink);
err2:
	_gpfPipelineItemDestroy(&source);
err1:
	_gpfPipelineDestroy(&pipeline, NULL);
err0:
	DPRINT_PIPEMGR("no (more) pipeline found\n");
	LIB_ASSERT(pipeline == NULL, "pipeline != NULL in error code\n");
	return NULL;
}	/* _gpfPipelineFind */



struct gpf_pipeline_t *_gpfPipelineFindOptimal(gpf_handle_t handle,
				struct gpf_handle_pipeline_t *hnd_pipeline)
{
	int rc;
	struct gpf_pipeline_t *head = NULL;
	struct gpf_pipeline_t *pipeline = NULL;


	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");

	head = _gpfPipelineFind(hnd_pipeline, NULL);
	if (head == NULL) {
		DPRINT_PIPEMGR("no pipeline found! Transfer impossible!\n");
		/* very bad: absolutely no pipeline found
		 * => no transfer possible
		 */
		return NULL;
	}	/* if */

	do {
		pipeline = _gpfPipelineFind(hnd_pipeline, head);
		if (pipeline != NULL) {
			LIB_ASSERT(pipeline->next == NULL,
				"_gpfPipelineFind() found no pipeline\n");
			_gpfPipelineAppend(head, pipeline);
		}	/* if */
	} while (pipeline != NULL);


	DPRINT_PIPEMGR("select proper pipeline\n");
	/* Select the right pipeline in dependence of some flags
	 * being set.
	 */
	LIB_ASSERT(head != NULL, "head == NULL\n");
	pipeline = _gpfPipelineSelect(head, &(LIBGPF_PROPS(handle)));
	LIB_ASSERT(pipeline != NULL, "_gpfPipelineSelect() failed\n");

	DPRINT_PIPEMGR("optimal pipeline = %p - this one will be used\n",
			pipeline);
	DPRINT_PIPEMGR("destroy all other pipelines\n");

	/* Destroy all pipelines, except 'pipeline' */
	rc = _gpfPipelineDestroy(&head, pipeline);
	LIB_ASSERT(rc == GGI_OK, "_gpfPipelineDestroy() failed\n");

	/* Hint: If a crash occurs here, then the pipeline was
	 * accidently freed and not set to NULL.
	 * pipeline shouldn't be freed here at all!
	 */
	LIB_ASSERT(pipeline != NULL, "pipeline was freed before use!\n");
	return pipeline;
}	/* _gpfPipelineFindOptimal */



int gpfPipelineSetup(gpf_handle_t handle)
{
	int rc = GGI_OK;
	struct gpf_handle_pipeline_t *hnd_pipeline = NULL;
	struct gpf_pipeline_t *pipeline = NULL;
	struct gpf_pipeline_item_t *_index = NULL;
	int idx;

	LIB_ASSERT(handle != NULL, "handle == NULL\n");
	LIB_ASSERT(handle->pipeline != NULL, "handle->pipeline == NULL\n");

	if ((handle->opio_output == NULL)
	   || (handle->opio_input == NULL))
	{
		rc = GGI_ENOMATCH;
		goto err0;
	}	/* if */

	for_each_handle_pipeline(handle, idx) {

		hnd_pipeline = LIBGPF_PIPELINE(handle, idx);

		if ((hnd_pipeline->opio_output == NULL)
		   || (hnd_pipeline->opio_input == NULL))
		{
			DPRINT_PIPEMGR("pipeline %i incorrectly prepared\n",
					idx);
			rc = GGI_ENOMATCH;
			goto err1;
		}	/* if */

		pipeline = _gpfPipelineFindOptimal(handle, hnd_pipeline);
		if (!pipeline) {
			rc = GGI_ENOMATCH;
			goto err1;
		}	/* if */

		LIB_ASSERT(pipeline != NULL, "pipeline == NULL\n");
		LIB_ASSERT(hnd_pipeline->pipeline == NULL,
				"hnd_pipeline->pipeline == NULL\n");

		pipeline->read = _gpfPipelineItemRead;
		pipeline->write = _gpfPipelineItemWrite;

		hnd_pipeline->pipeline = pipeline;
		hnd_pipeline->pipe_index = hnd_pipeline->pipeline->item_head;

		DPRINT_PIPEMGR("initialize pipeline\n");
		for_each_pipeline_item(pipeline, _index) {
			rc = _index->setup(handle, hnd_pipeline, _index, idx);
			if (rc < 0) {
				goto err2;
			}	/* if */

			_gpfInfoListDestroy(&_index->input_head);
			_gpfInfoListDestroy(&_index->output_head);

			_gpfInfoListClearMarkPos(_index,
				PIPELINEITEM_FITS, INFOLIST_INPUT);
			_gpfInfoListClearMarkPos(_index,
				PIPELINEITEM_FITS, INFOLIST_OUTPUT);
			_gpfInfoListClearMarkPos(_index,
				PIPELINEITEM_FINDSTRING, INFOLIST_INPUT);
			_gpfInfoListClearMarkPos(_index,
				PIPELINEITEM_FINDSTRING, INFOLIST_OUTPUT);
		}	/* for */
	}	/* for */


	LIB_ASSERT(LIBGPF_TS_ISSET(&LIBGPF_TS_TOTAL(handle)),
		"LIBGPF_TS_ISSET() failed\n");

	DPRINT_PIPEMGR("total playtime (in seconds) to transfer: "
			"%.02f\n",
			(float)(LIBGPF_TS_TOTAL(handle).tv_sec +
			(LIBGPF_TS_TOTAL(handle).tv_usec / 1000000)));

	return GGI_OK;

err2:
	_gpfPipelineDestroy(&pipeline, NULL);
err1:
	_gpfPipelineShutdown(handle);
err0:
	return rc;
}	/* gpfPipelineSetup */


int _gpfPipelineShutdown(gpf_handle_t handle)
{
	int rc = GGI_OK;
	int idx;
	struct gpf_handle_pipeline_t *hnd_pipeline = NULL;

	LIB_ASSERT(handle != NULL, "handle == NULL\n");

	for_each_handle_pipeline(handle, idx) {

		LIBGPF_SKIP_CLOSED_PIPELINE(handle, idx);

		hnd_pipeline = LIBGPF_PIPELINE(handle, idx);
		rc = _gpfPipelineDestroy(&(hnd_pipeline->pipeline), NULL);

		LIB_ASSERT(rc == GGI_OK, "_gpfPipelineDestroy() failed\n");
		LIB_ASSERT(handle->pipeline == NULL,
			"handle->pipeline != NULL\n");
	}	/* for */

	DPRINT_PIPEMGR("%s:%s:%i: pipeline management shutdown finished\n",
			DEBUG_INFO);
	return rc;
}	/* _gpfPipelineShutdown */
