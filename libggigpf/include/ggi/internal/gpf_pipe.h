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


struct gpf_info_list_item_t;


typedef int (GPFlist_select)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			struct gpf_info_list_item_t *li);


struct gpf_info_list_item_t {
	struct gpf_info_list_item_t *next;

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


struct gpf_info_list_t {
	struct gpf_info_list_t *next;

	/* head of the list */
	struct gpf_info_list_item_t *source_head;
	struct gpf_info_list_item_t *sink_head;

	int source_type;
	int sink_type;

	/* runtime (summary) */
	double runtime;

	/* resolution in pixels */
	int width, height;
};



#define for_each_list_item(head, index)		\
		for (index = head; index != NULL; index = index->next)


#define for_each_info_list(head, index)		\
		for (index = head; index != NULL ; index = index->next)



#endif	/* _GPF_INT_PIPE_H */
