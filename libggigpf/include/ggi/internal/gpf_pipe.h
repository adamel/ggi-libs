/*
 ******************************************************************************

 LIBGPF: library internals

 Copyright (C) 2001 Christoph Egger	[Christoph_Egger@t-online.de]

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

#ifndef _GPF_INT_PIPE_H
#define _GPF_INT_PIPE_H


#include <ggi/internal/gpf.h>



struct gpf_pipeline_t;
struct gpf_pipeline_item_t;



typedef int (GPFlist_select)(struct gpf_pipeline_item_t *pipe);

struct gpf_infolist_t {
	struct gpf_infolist_t *next;

	GPFlist_select	*select;

	uint32 nr;	/* counting number */

	/* Buffer information, required for this format */
	size_t buf_size;
	int buf_flags;
	int buf_align;

	/* The runtime needed for this algorithm */
	double runtime;

	/* The pixel format */
	struct gpf_pixelformat_t pf;
};



typedef int (GPFpipe_getinfolist)(struct gpf_pipeline_item_t *pipe,
				struct gpf_pipeline_item_t *pipe_prev,
				struct gpf_pipeline_item_t *pipe_succ);

struct gpf_pipeline_item_t {
	struct gpf_pipeline_item_t *next;
	struct gpf_infolist_t *incoming_head;
	struct gpf_infolist_t *outgoing_head;

	GPFpipe_getinfolist	*getinfolist;
};


struct gpf_pipeline_t {
	struct gpf_pipeline_t *next;

	/* head of the list */
	struct gpf_pipeline_item_t *item_head;

	int type;

	/* runtime (summary) */
	double runtime;

	/* memory usage (summary) */
	size_t memory_usage;

	double speed_memory_ratio;

	/* resolution in pixels */
	int width, height;
};



#define for_each_infolist_incoming_c(head, condition, index)	\
		for (index = head->incoming_head; condition; index = index->next)

#define for_each_infolist_incoming(head, index)	\
		for_each_infolist_incoming_c(head, index != NULL, index)


#define for_each_infolist_outgoing_c(head, condition, index)	\
		for (index = head->outgoing_head; condition; index = index->next)

#define for_each_infolist_outgoing(head, index)	\
		for_each_infolist_outgoing_c(head, index != NULL, index)




#define for_each_pipeline_item_c(head, condition, index)		\
		for (index = head->item_head; condition; index = index->next)

#define for_each_pipeline_item(head, index)		\
		for_each_pipeline_item_c(head, index != NULL, index)

#define for_each_pipeline_c(head, condition, index)		\
		for (index = head; condition; index = index->next)

#define for_each_pipeline(head, index)		\
		for_each_pipeline_c(head, index != NULL, index)



/* pipelines */
struct gpf_pipeline_t *_gpfPipelineCreate(void);
int _gpfPipelineDestroy(struct gpf_pipeline_t **pipeline_head,
			struct gpf_pipeline_t *execpt_pipeline);


struct gpf_pipeline_t *_gpfPipelineFind(gpf_handle_t handle,
                                        struct gpf_pipeline_t *head);
struct gpf_pipeline_t *_gpfPipelineFindOptimal(gpf_handle_t handle);

int _gpfPipelineIsEqual(struct gpf_pipeline_t *pipeline1,
			struct gpf_pipeline_t *pipeline2);

int _gpfPipelineIsUnique(struct gpf_pipeline_t *pipeline_head,
			struct gpf_pipeline_t *pipeline);

struct gpf_pipeline_t *_gpfPipelineSelect(struct gpf_pipeline_t *pipeline_head,
					struct gpf_properties_t *props);

struct gpf_pipeline_item_t *_gpfPipelineFindSuitableItem(
					struct gpf_pipeline_t *pipeline,
					struct gpf_pipeline_item_t *prev,
					struct gpf_pipeline_item_t *next);





/* pipe items/elements */
struct gpf_pipeline_item_t *_gpfPipelineItemCreate(void);

int _gpfPipelineItemDestroy(struct gpf_pipeline_item_t **pipeitem);

int _gpfPipelineItemAppend(struct gpf_pipeline_t *pipeline,
                        struct gpf_pipeline_item_t *pipeitem);

int _gpfPipelineItemInsert(struct gpf_pipeline_item_t *item,
                        struct gpf_pipeline_item_t *pipe);

int _gpfPipelineItemIsEqual(struct gpf_pipeline_item_t *pipe1,
			struct gpf_pipeline_item_t *pipe2);



#endif	/* _GPF_INT_PIPE_H */
