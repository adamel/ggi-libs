/*
 ******************************************************************************

 LIBGPF: DataManager (DataProducer and DataConsumer)

 Copyright (C) 2002 Cruz Vincent	[vcruz@etudiant.univ-mlv.fr]
 Copyright (C) 2002 Christoph Egger	[Christoph_Egger@t-online.de]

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




#ifndef _GGI_INTERNAL_GPF_DATAMGR_H
#define _GGI_INTERNAL_GPF_DATAMGR_H

#include <ggi/internal/gpf.h>


enum gpf_pipeline_item_type_t {
	GPF_PIPE_INPUT = 0,
	GPF_PIPE_OUTPUT = 1,
};

/* Sets up the DataManager for the i/o handling in this pipe
 * It returns the size of bytes, that can be transfered
 * (needed for gpfDataMgrProducer and gpfDataMgrConsumer).
 */
ssize_t gpfDataMgrPipeSetup(struct gpf_handle_pipeline_t *hnd_pipeline,
			struct gpf_pipeline_item_t *pipeitem,
			size_t frame_size,
			struct timeval *transfered_timestamps,
			enum gpf_pipeline_item_type_t type);

ssize_t gpfDataMgrPipeFinish(struct gpf_handle_pipeline_t *hnd_pipeline,
			struct gpf_pipeline_item_t *pipeitem,
			ssize_t wrote_bytes,
			enum gpf_pipeline_item_type_t type);


ssize_t gpfDataMgrProducer(struct gpf_handle_pipeline_t *hnd_pipeline,
			struct gpf_pipeline_item_t *pipeitem,
			ssize_t transfer_size, ssize_t transfer_maxsize,
			enum gpf_pipeline_item_type_t type);


ssize_t gpfDataMgrConsumer(struct gpf_handle_pipeline_t *hnd_pipeline,
			struct gpf_pipeline_item_t *pipeitem,
			ssize_t transfer_size, ssize_t transfer_maxsize,
			enum gpf_pipeline_item_type_t type);

#endif /* _GGI_INTERNAL_GPF_DATAMGR_H */
