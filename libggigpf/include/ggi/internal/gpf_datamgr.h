#ifndef _GPF_INT_DATAMGR_H
#define _GPF_INT_DATAMGR_H

#include <ggi/internal/gpf.h>

enum gpf_pipeline_type {
  GPF_PIPE_INPUT = 0,
  GPF_PIPE_OUTPUT
};

size_t gpfConsumeData(struct gpf_handle_pipeline_t*,
		      struct gpf_pipeline_item_t *,
		      size_t,
		      int);

size_t gpfProduceData(struct gpf_handle_pipeline_t*,
		      struct gpf_pipeline_item_t*,
		      size_t*,
		      struct timeval*,
		      int);

#endif
