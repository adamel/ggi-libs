/*
 ******************************************************************************

 LIBGPF: library internals

 Copyright (C) 2000-2001 Christoph Egger	[Christoph_Egger@t-online.de]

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

#ifndef _GPF_INT_H
#define _GPF_INT_H


#define HAVE_STRUCT_GPF

#include <ggi/internal/internal.h>
#include <ggi/gpf.h>
#include <ggi/internal/gpf_internal.h>

enum gpf_protocol_type {

	/* protocol to reference a target directly */
	GPF_PROTO_TARGET	= 0x00000000,

	/* use one or more of these protocols for data-transfer
	 */
	GPF_PROTO_FILE		= 0x00000001,
	GPF_PROTO_HTTP		= 0x00000002,
	GPF_PROTO_FTP		= 0x00000003,
	GPF_PROTO_TCP		= 0x00000004,
	GPF_PROTO_UDP		= 0x00000005,
};





/* Data types for the API functions
 */

typedef int (GPFopen)(gpf_handle_t handle, const char *args);
typedef int (GPFclose)(gpf_handle_t handle);

typedef int (GPFselectimage)(gpf_handle_t handle, int num_image);
typedef int (GPFgetselectedimage)(gpf_handle_t handle, int *num_image);

typedef int (GPFstartstream)(gpf_handle_t handle);
typedef int (GPFstopstream)(gpf_handle_t handle);

typedef int (GPFDoNextStreamDataBlock)(gpf_handle_t handle);


struct gpf_hooks_t {

	/* open/close are called _after_ parsing is done
	 */
	GPFopen				*open;
	GPFclose			*close;

	GPFselectimage			*selectimage;
	GPFgetselectedimage		*getselectedimage;

	GPFstartstream			*startstream;
	GPFstopstream			*stopstream;

	GPFDoNextStreamDataBlock	*donextstreamdatablock;


	/* sublib specific data */
	void *priv;
};



struct gpf_protocol_t {

	enum gpf_protocol_type ptype;

	/* This allows tunneling of protocols over another one.
	 * Example: TARGET over HTTP
	 * This also allows to use another lower level protocol.
	 * Example: HTTP over TCP/UDP
	 */
	struct gpf_protocol_t *next;

	struct gpf_hooks_t *proto;
	struct gpf_hooks_t *target;
};



struct gpf_handle {
	unsigned int	version;
	void		*mutex;		/* Lock when changing.. */
	gpf_handle_t	next;		/* Next one in the list... */

	enum gpf_flags	flags;		/* Flags */


	struct gpf_fileinfo_t fileinfo;

	/* current frame-number */
	int cur_frame;

	/* true, when started, false, when stopped */
	int started;

	struct gpf_protocol_t *input;
	struct gpf_protocol_t *output;
};



#endif	/* _GPF_INT_H */
