/*
 ******************************************************************************

 LIBGPF: pipe functions

 Copyright (C) 2001-2002 Christoph Egger	[Christoph_Egger@t-online.de]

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

#include "config.h"
#include <ggi/internal/gpf.h>
#include <ggi/internal/gpf_internal.h>
#include <ggi/internal/gpf_debug.h>


/* Currently, the pipe sublib currently don't need any args passed by the
 * pipeline management. But I leave that code as a sort of dummy-code in
 * order to readd it quickly, if it turns out, that it is needed later again.
 */

static va_list _gpfArgs2valist(void *dummy, ...)
{
	va_list ap;

	va_start(ap, dummy);

	return ap;
}	/* _gpfArgs2valist */


struct gpf_pipeline_item_t *_gpfOpenPipe(const char *pipe_string)
{
	struct gpf_pipeline_item_t *pipeitem = NULL;
	va_list ap;

	int rc;

	LIB_ASSERT(pipe_string != NULL, "pipe_string == NULL\n");

	DPRINT_CORE("%s:%s:%i: load pipe\n", DEBUG_INFO);

	pipeitem = _gpfPipelineItemCreate();
	if (!pipeitem) {
		rc = GGI_ENOMEM;
		goto err0;
	}	/* if */

	ap = _gpfArgs2valist(NULL);

	rc = _gpfOpenDL(NULL, pipeitem, pipe_string, "",
			ap, GPF_DLTYPE_LOCAL);
	va_end(ap);
	if (rc != GGI_OK) {
		goto err1;
	}	/* if */

	strncpy(pipeitem->pipe_string, pipe_string, GGI_MAX_APILEN);

	LIB_ASSERT(rc == GGI_OK, "do not return successful on error\n");
	return pipeitem;

err1:
	_gpfPipelineItemDestroy(&pipeitem);
err0:
	return NULL;
}	/* _gpfOpenPipe */


int _gpfClosePipe(struct gpf_pipeline_item_t **pipeitem)
{
	int rc;

	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");
	LIB_ASSERT(pipeitem[0] != NULL, "pipeitem[0] == NULL\n");

	DPRINT_CORE("%s:%s:%i: close pipe\n", DEBUG_INFO);

	do {
		rc = _gpfCloseDL(pipeitem[0]);
		if (rc != GGI_OK) {
			break;
		}	/* if */

		free(pipeitem[0]);
		pipeitem[0] = NULL;
	} while (0);

	return rc;
}	/* _gpfClosePipe */



/* Pipeline Binding functions
 */

int _gpfHandlePipelineBind(gpf_handle_t hnd, int src_idx, int dst_idx,
			int pipeline_idx)
{
	struct gpf_handle_pipeline_t *hnd_pipeline = NULL;


	LIB_ASSERT(hnd != NULL, "hdn == NULL\n");
	LIB_ASSERT(src_idx >= 0 && src_idx < hnd->num_inputs,
		"src/input condition failed\n");
	LIB_ASSERT(dst_idx >= 0 && dst_idx < hnd->num_outputs,
		"dst/output condition failed\n");
	LIB_ASSERT(pipeline_idx >= 0 && pipeline_idx < hnd->num_pipelines,
		"num_pipelines condition failed\n");
	LIB_ASSERT(LIBGPF_INPUT(hnd, src_idx) != NULL,
		"LIBGPF_INPUT() == NULL\n");
	LIB_ASSERT(LIBGPF_OUTPUT(hnd, dst_idx) != NULL,
		"LIBGPF_OUTPUT() == NULL\n");


	hnd_pipeline = LIBGPF_PIPELINE(hnd, pipeline_idx);

	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");

	hnd_pipeline->opio_input = LIBGPF_INPUT(hnd, src_idx);
	hnd_pipeline->opio_output = LIBGPF_OUTPUT(hnd, dst_idx);

	return GGI_OK;
}	/* _gpfHandlePipelineBind */


int _gpfHandlePipelineUnbind(gpf_handle_t hnd, int pipeline_idx)
{
	struct gpf_handle_pipeline_t *hnd_pipeline = NULL;


	LIB_ASSERT(hnd != NULL, "hnd == NULL\n");
	LIB_ASSERT(pipeline_idx >= 0 && pipeline_idx < hnd->num_pipelines,
		"num_pipeline condition failed\n");

	hnd_pipeline = LIBGPF_PIPELINE(hnd, pipeline_idx);

	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");

	hnd_pipeline->opio_input = NULL;
	hnd_pipeline->opio_output = NULL;

	return GGI_OK;
}	/* _gpfHandlePipelineUnbind */



int _gpfHandlePipelineCreate(gpf_handle_t hnd)
{
	int idx;
	struct gpf_handle_pipeline_t *tmp = NULL;


	LIB_ASSERT(hnd != NULL, "hnd == NULL\n");

	tmp = realloc(hnd->pipeline,
			(hnd->num_pipelines+1) *
			sizeof(struct gpf_handle_pipeline_t));

	if (tmp == NULL) {
		/* not enough memory */
		idx = GGI_ENOMEM;
	}	/* if */

	hnd->pipeline = tmp;
	idx = hnd->num_pipelines;
	hnd->num_pipelines++;

	LIBGPF_PIPELINE(hnd, idx)->opio_input = NULL;
	LIBGPF_PIPELINE(hnd, idx)->opio_output = NULL;

	LIBGPF_PIPELINE(hnd, idx)->pipeline = NULL;
	LIBGPF_PIPELINE(hnd, idx)->pipe_index = NULL;
	LIBGPF_PIPELINE(hnd, idx)->pipe_lasttransfer = NULL;

	return idx;
}	/* _gpfHandlePipelineCreate */


int _gpfHandlePipelineDestroy(gpf_handle_t hnd)
{
	int idx;

	LIB_ASSERT(hnd != NULL, "hnd == NULL\n");

	for_each_handle_pipeline(hnd, idx) {

		_gpfHandlePipelineUnbind(hnd, idx);
	}	/* for */

	free(hnd->pipeline);
	hnd->pipeline = NULL;

	return GGI_OK;
}	/* _gpfHandlePipelineDestroy */
