/*
 ******************************************************************************

 LIBGPF: library helpers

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

#ifndef _GGI_INTERNAL_GPF_HELPERS_H
#define _GGI_INTERNAL_GPF_HELPERS_H


#include <ggi/internal/gpf.h>


void _gpf_mem_error(void);
void *_gpf_malloc(size_t siz);
void *_gpf_calloc(size_t siz);
void *_gpf_realloc(void *ptr, size_t siz);


int _gpf_alloc_readbuf(struct gpf_pipeline_item_t *pipeitem, size_t siz);
int _gpf_realloc_readbuf(struct gpf_pipeline_item_t *pipeitem, size_t siz);
int _gpf_free_readbuf(struct gpf_pipeline_item_t *pipeitem);

int _gpf_alloc_writebuf(struct gpf_pipeline_item_t *pipeitem, size_t siz);
int _gpf_realloc_writebuf(struct gpf_pipeline_item_t *pipeitem, size_t siz);
int _gpf_free_writebuf(struct gpf_pipeline_item_t *pipeitem);




/* timestamp helpers
 */

/* calculates transfersize from frame_size and interframe_delay */
size_t _gpf_gettransfersize(size_t frame_size,
			struct timeval *interframe_delay);
/* makes sure, that ->tv_sec and ->tv_usec are always valid */
int _gpf_ts_inrange(struct timeval *ts);

/* adds ts1 and ts2 and returns the result */
int _gpf_ts_add(struct timeval *result, const struct timeval *ts1,
		const struct timeval *ts2);

/* subtracts t2 from ts1 and returns the result */
int _gpf_ts_sub(struct timeval *result, const struct timeval *ts1,
		const struct timeval *ts2);

int _gpf_ts_maxlimit(struct timeval *result, const struct timeval *ts,
		const struct timeval *limitto);

int _gpf_ts_minlimit(struct timeval *result, const struct timeval *ts,
		const struct timeval *limitto);

int _gpf_ts_limit(struct timeval *result, const struct timeval *ts,
		const struct timeval *minlimit,
		const struct timeval *maxlimit);

int _gpf_ts_seekend_is_known(const struct timeval *seekend);


#endif	/* _GGI_INTERNAL_GPF_HELPERS_H */
