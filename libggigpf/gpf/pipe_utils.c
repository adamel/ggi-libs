/*
 ******************************************************************************

 LIBGPF: pipe functions

 Copyright (C) 2001 Christoph Egger   [Christoph_Egger@t-online.de]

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

#include <ggi/internal/gpf.h>
#include <ggi/internal/gpf_pipe.h>
#include <ggi/internal/gpf_internal.h>
#include <ggi/internal/gpf_debug.h>

#include <stdlib.h>
#include <string.h>


/********************************
 * Pipeline Items
 */

struct gpf_pipeline_item_t *_gpfCreatePipelineItem(void)
{
	struct gpf_pipeline_item_t *pipe = NULL;

	pipe = calloc(1, sizeof(struct gpf_pipeline_item_t));

	return pipe;
}	/* _gpfCreatePipelineItem */


int _gpfDestroyPipelineItem(struct gpf_pipeline_item_t **pipeitem)
{
	int rc;

	return GGI_OK;
}	/* _gpfDestroyPipelineItem */


int _gpfAppendPipelineItem(struct gpf_pipeline_t *pipeline,
			struct gpf_pipeline_item_t *pipeitem)
{
	struct gpf_pipeline_item_t *index = NULL;

	LIB_ASSERT(pipeline != NULL);
	LIB_ASSERT(pipeitem != NULL);


	for_each_pipeline_item_c(pipeline, index->next != NULL, index);
	LIB_ASSERT(index != NULL);
	LIB_ASSERT(index->next == NULL);

	index->next = pipeitem;
	LIB_ASSERT(pipeitem->next == NULL);

	return GGI_OK;
}	/* _gpfAppendPipelineItem */


int _gpfInsertPipelineItem(struct gpf_pipeline_item_t *item,
			struct gpf_pipeline_item_t *pipe)
{
	LIB_ASSERT(item != NULL);
	LIB_ASSERT(pipe != NULL);
	LIB_ASSERT(pipe->next == NULL);


	pipe->next = item->next;
	item->next = pipe;

	return GGI_OK;
}	/* _gpfInsertPipelineItem */



struct gpf_pipeline_item_t *_gpfFindSuitablePipelineItem(struct gpf_pipeline_t *pipeline)
{
#warning Implement
}	/* _gpfFindSuitablePipelineItem */





static int _gpfCompareRGBA(const struct gpf_pixelformat_t *pf_src,
			const struct gpf_pixelformat_t *pf_sink)
{
	LIB_ASSERT(pf_src != NULL);
	LIB_ASSERT(pf_sink != NULL);


	if ((LIBGPF_PF_RGBA(pf_src).red_mask !=
		LIBGPF_PF_RGBA(pf_sink).red_mask)
	|| (LIBGPF_PF_RGBA(pf_src).green_mask !=
		LIBGPF_PF_RGBA(pf_sink).green_mask)
	|| (LIBGPF_PF_RGBA(pf_src).blue_mask !=
		LIBGPF_PF_RGBA(pf_sink).blue_mask))
	{
		return 0;
	}	/* if */

	if ((LIBGPF_PF_RGBA(pf_src).alpha_mask != 0)
	&& (LIBGPF_PF_RGBA(pf_sink).alpha_mask != 0))
	{
		if (LIBGPF_PF_RGBA(pf_src).alpha_mask
		  != LIBGPF_PF_RGBA(pf_sink).alpha_mask)
		{
			return 0;
		}	/* if */
	}	/* if */

	return 1;
}	/* _gpfCompareRGBA */



static int _gpfCompareYUV(const struct gpf_pixelformat_t *pf_src,
			const struct gpf_pixelformat_t *pf_sink)
{
	LIB_ASSERT(pf_src != NULL);
	LIB_ASSERT(pf_sink != NULL);

#warning TODO

	return 0;
}	/* _gpfCompareYUV */



static int _gpfCompareYIQ(const struct gpf_pixelformat_t *pf_src,
			const struct gpf_pixelformat_t *pf_sink)
{
	LIB_ASSERT(pf_src != NULL);
	LIB_ASSERT(pf_sink != NULL);

#warning TODO

	return 0;
}	/* _gpfCompareYIQ */



static int _gpfCompareYCBCR(const struct gpf_pixelformat_t *pf_src,
			const struct gpf_pixelformat_t *pf_sink)
{
	LIB_ASSERT(pf_src != NULL);
	LIB_ASSERT(pf_sink != NULL);

#warning TODO

	return 0;
}	/* _gpfCompareYCBCR */



static int _gpfCompareEntries(struct gpf_infolist_t *incoming,
			struct gpf_infolist_t *outgoing)
{
	LIB_ASSERT(incoming != NULL);
	LIB_ASSERT(outgoing != NULL);

	if (incoming->pf.cf != outgoing->pf.cf) return 0;

	/* Now we can assume, that the colorspaces
	 * are identical.
	 */
	switch (incoming->pf.cf) {
	case GPF_CF_RAW:
		break;

	case GPF_CF_RGBA:
		return _gpfCompareRGBA(&incoming->pf, &outgoing->pf);

	case GPF_CF_YUV:
		return _gpfCompareYUV(&incoming->pf, &outgoing->pf);
		break;

	case GPF_CF_YIQ:
		return _gpfCompareYIQ(&incoming->pf, &outgoing->pf);
		break;

	case GPF_CF_YCbCr:
		return _gpfCompareYCBCR(&incoming->pf, &outgoing->pf);
		break;

	default:
		GPFDPRINT_CORE("%s:%s:%i: unknown colorspace\n",
				DEBUG_INFO);
		return 0;

	}	/* switch */

	return 1;
}	/* _gpfCompareEntries */



static int _gpfSearch4IdenticalEntry(struct gpf_pipeline_item_t *source,
					struct gpf_pipeline_item_t *sink)
{
	int found = 0;

	struct gpf_infolist_t *index_src = NULL;
	struct gpf_infolist_t *index_sink = NULL;

	LIB_ASSERT(source != NULL);
	LIB_ASSERT(sink != NULL);

	for_each_infolist_outgoing(source, index_src) {
		for_each_infolist_incoming(sink, index_sink) {

			found = _gpfCompareEntries(index_src, index_sink);
			if (found) {
#warning Mark valid combination
				return 1;
			}	/* if */
		}	/* for */
	}	/* for */

	LIB_ASSERT(found == 0);

	return 0;
}	/* _gpfSearch4IdenticalEntry */






/********************************
 * Pipeline
 */

struct gpf_pipeline_t *_gpfCreatePipeline(void)
{
	struct gpf_pipeline_t *pipeline = NULL;

	pipeline = calloc(1, sizeof(struct gpf_pipeline_t));

	return pipeline;
}	/* _gpfCreatePipeline */


int _gpfDestroyPipeline(struct gpf_pipeline_t **pipeline_head,
			struct gpf_pipeline_t *except_pipeline)
{
	int rc = GGI_OK;
	struct gpf_pipeline_t *pipeline_idx = NULL;
	struct gpf_pipeline_t *pipeline_tmp = NULL;

	struct gpf_pipeline_item_t *item_idx = NULL;
	struct gpf_pipeline_item_t *item_tmp = NULL;

	LIB_ASSERT(pipeline_head != NULL);

	if (pipeline_head[0] == NULL) {
		goto exit;
	}	/* if */

	pipeline_idx = pipeline_head[0];
	while (pipeline_idx != NULL) {

		/* skip the pipeline we don't destory */
		if (pipeline_idx == except_pipeline) continue;

		pipeline_tmp = pipeline_idx->next;

		for_each_pipeline_item(pipeline_idx, item_idx) {
			item_tmp = item_idx->next;
			rc = _gpfDestroyPipelineItem(&item_idx);
			LIB_ASSERT(rc == GGI_OK);
			free(item_idx);
			item_idx = item_tmp;
		}	/* for */	

		free(pipeline_idx);
		pipeline_idx = pipeline_tmp;
	}	/* for */

	if (except_pipeline == NULL) {
		pipeline_head[0] = NULL;
	} else {
		pipeline_head[0] = except_pipeline;
	}	/* if */

exit:
	LIB_ASSERT(rc == GGI_OK);
	return rc;
}	/* _gpfDestroyPipeline */


int _gpfAppendPipeline(struct gpf_pipeline_t *pipeline_head,
			struct gpf_pipeline_t *pipeline_append)
{
	struct gpf_pipeline_t *index = NULL;

	LIB_ASSERT(pipeline_head != NULL);
	LIB_ASSERT(pipeline_append != NULL);

	/* goto last item/element */
	for_each_pipeline_c(pipeline_head, index->next != NULL, index);
	LIB_ASSERT(index->next == NULL);

	index->next = pipeline_append;
	LIB_ASSERT(pipeline_append->next == NULL);

	return GGI_OK;
}	/* _gpfAppendPipeline */



int _gpfPipelineIsUnique(struct gpf_pipeline_t *pipeline_head,
                        struct gpf_pipeline_t *pipeline)
{
#warning Implement
}	/* _gpfPipelineIsUnique */


struct gpf_pipeline_t *_gpfSelectPipeline(struct gpf_pipeline_t *pipeline_head,
                                        int flags)
{
#warning Implement
}	/* _gpfSelectPipeline */




struct gpf_pipeline_t *_gpfFindPipeline(gpf_handle_t handle,
					struct gpf_pipeline_t *head)
{
	int rc;
	int found;
	struct gpf_pipeline_t *pipeline = NULL;
	struct gpf_pipeline_t *index = NULL;

	struct gpf_pipeline_item_t *source = NULL;
	struct gpf_pipeline_item_t *sink = NULL;

	struct gpf_pipeline_item_t *item_idx = NULL;
	struct gpf_pipeline_item_t *pipe = NULL;



	LIB_ASSERT(handle != NULL);

	pipeline = _gpfCreatePipeline();
	if (!pipeline) {
		rc = GGI_ENOMEM;
		goto err0;
	}	/* if */


	source = _gpfCreatePipelineItem();
	if (!source) {
		rc = GGI_ENOMEM;
		goto err1;
	}	/* if */

	sink = _gpfCreatePipelineItem();
	if (!sink) {
		rc = GGI_ENOMEM;
		goto err2;
	}	/* if */

	rc = handle->opio_input->getinfolist(source, NULL, NULL);
	LIB_ASSERT(rc == GGI_OK);
	if (rc != GGI_OK) {
		goto err3;
	}	/* if */

	rc = handle->opio_output->getinfolist(sink, NULL, NULL);
	LIB_ASSERT(rc == GGI_OK);
	if (rc != GGI_OK) {
		goto err3;
	}	/* if */

	pipeline->item_head = source;

	rc = _gpfAppendPipelineItem(pipeline, sink);
	LIB_ASSERT(rc == GGI_OK);


	found = 0;
	do {
		for_each_pipeline_item(pipeline, item_idx) {
			while (item_idx != NULL) {
				if (item_idx->next == NULL) {
					/* no more pipe elements */
					if (!found) {
						goto find_pipe;
					}	/* if */
					break;
				}	/* if */

				found = _gpfSearch4IdenticalEntry(item_idx,
								item_idx->next);
				if (found) continue;

			}	/* while */
		}	/* for */

find_pipe:
		pipe = _gpfFindSuitablePipelineItem(pipeline);
		if (!pipe) {
			/* no suitable pipe item found */
			break;
		}	/* if */

		if (!_gpfPipelineIsUnique(head, pipeline)) {
			goto find_pipe;
		}	/* if */

		pipe->getinfolist(pipe, item_idx, item_idx->next);

		rc = _gpfInsertPipelineItem(item_idx, pipe);
		LIB_ASSERT(rc == GGI_OK);
	} while (pipe != NULL);


	return pipeline;

err3:
	_gpfDestroyPipelineItem(&sink);
err2:
	_gpfDestroyPipelineItem(&source);
err1:
	_gpfDestroyPipeline(&pipeline, NULL);
err0:
	LIB_ASSERT(pipeline == NULL);
	return NULL;
}	/* _gpfFindPipeline */



struct gpf_pipeline_t *_gpfFindOptimalPipeline(gpf_handle_t handle)
{
	int rc;
	struct gpf_pipeline_t *head = NULL;
	struct gpf_pipeline_t *pipeline = NULL;


	LIB_ASSERT(handle != NULL);

	head = _gpfFindPipeline(handle, NULL);

	do {
		pipeline = _gpfFindPipeline(handle, head);
		_gpfAppendPipeline(head, pipeline);
	} while (pipeline != NULL);


	/* Select the right pipeline in dependence of some flags
	 * being set.
	 */
	pipeline = _gpfSelectPipeline(head, handle->flags);


	/* Destroy all pipelines, except 'pipeline' */
	rc = _gpfDestroyPipeline(&head, pipeline);
	LIB_ASSERT(rc == GGI_OK);

	LIB_ASSERT(pipeline != NULL);
	return pipeline;

err1:
	/* Destroy all pipelines */
	rc = _gpfDestroyPipeline(&head, NULL);
	LIB_ASSERT(rc == GGI_OK);
err0:
	return NULL;
}	/* _gpfFindOptimalPipeline */
