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


/* Forward declaration */
struct gpf_handle_opio_t;


#define HAVE_STRUCT_GPF

#include <ggi/internal/internal.h>
#include <ggi/gpf.h>
#include <ggi/internal/gpf_types.h>
#include <ggi/internal/gpf_dl.h>


enum gpf_protocol_type {

	/* invalid or unknown protocol */
	GPF_PROTO_NONE		= 0x00000000,

	/* protocol to reference a target directly */
	GPF_PROTO_TARGET	= 0x00000001,

	/* use one or more of these protocols for data-transfer
	 */
	GPF_PROTO_FILE		= 0x00000002,
	GPF_PROTO_HTTP		= 0x00000003,
	GPF_PROTO_FTP		= 0x00000004,
	GPF_PROTO_TCP		= 0x00000005,
	GPF_PROTO_UDP		= 0x00000006,
};


/* Data types for the API functions
 */

typedef int (GPFproto_open)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			int flags);
typedef int (GPFproto_close)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio);

typedef ssize_t (GPFproto_read)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			void *buf, size_t size);
typedef ssize_t (GPFproto_write)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			void *buf, size_t size);

typedef int (GPFproto_feof)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio);


#define GPF_VERSION_HANDLE_OPPROTO	GPF_VERSION_MK(1)
struct gpf_handle_opproto_t {
	struct gpf_op_head head;

	int is_eof;
	enum gpf_protocol_type ptype;
	gpf_dlhandle_l	*dlhandle;

	GPFproto_open	*open;
	GPFproto_close	*close;
	GPFproto_read	*read;
	GPFproto_write	*write;
	GPFproto_feof	*feof;

	void *protopriv;
};



typedef int (GPFio_open)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio);
typedef int (GPFio_close)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio);

typedef int (GPFio_selectimage)(gpf_handle_t handle,
				struct gpf_handle_opio_t *opio,
				int num_image);
typedef int (GPFio_getselectedimage)(gpf_handle_t handle,
				struct gpf_handle_opio_t *opio,
				int *num_image);
typedef int (GPFio_getnumimages)(gpf_handle_t handle,
				struct gpf_handle_opio_t *opio,
				int *num_images);

typedef ssize_t (GPFio_read)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			void *buf, size_t size);
typedef ssize_t (GPFio_write)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			void *buf, size_t size);


/* called by the target protocol */
typedef int (GPFio_doio)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			const char *args, va_list ap);


/* communication with the conversion module */
typedef void *(GPFio_pipe_bufquery)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			size_t *size, int *flags);

typedef int (GPFio_pipe_bufcheck)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			const void *buf, size_t size,
			int *flags);

typedef int (GPFio_pipe_colorquery)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			int *colorflags,
			int input_colorflags,
			int output_colorflags);



#define GPF_VERSION_HANDLE_OPIO		GPF_VERSION_MK(1)
struct gpf_handle_opio_t {
	struct gpf_op_head head;

	struct gpf_handle_opproto_t	*opproto;
	gpf_dlhandle_l	*dlhandle;

	int type;


	/* open/close are called _after_ parsing is done
	 */
	GPFio_open			*open;
	GPFio_close			*close;

	GPFio_selectimage		*selectimage;
	GPFio_getselectedimage		*getselectedimage;
	GPFio_getnumimages		*getnumimages;

	GPFio_read			*read;
	GPFio_write			*write;


	/* called by the protocol */
	GPFio_doio		*doio;

	/* used to determine pipe sublib that most fits */
	GPFio_pipe_bufquery	*pipe_bufquery;
	GPFio_pipe_bufcheck	*pipe_bufcheck;

	GPFio_pipe_colorquery	*pipe_colorquery;


	/* sublib specific data */
	void *iopriv;
};




/* communication with the conversion module */
typedef int (GPFpipe_startstream)(gpf_handle_t handle);
typedef int (GPFpipe_stopstream)(gpf_handle_t handle);
typedef int (GPFpipe_feof)(gpf_handle_t handle);

typedef int (GPFpipe_DoNextStreamDataBlock)(gpf_handle_t handle,
				gpfIndicatorCallback cbI);


#define GPF_VERSION_HANDLE_PIPE		GPF_VERSION_MK(1)
struct gpf_handle_pipe_t {
	struct gpf_op_head head;

	gpf_dlhandle_l	*dlhandle;

	void *buf_input;
	size_t buf_input_size;
	int input_flags;

	void *buf_output;
	size_t buf_output_size;
	int output_flags;


	GPFpipe_startstream		*startstream;
	GPFpipe_stopstream		*stopstream;
	GPFpipe_feof			*feof;

	GPFpipe_DoNextStreamDataBlock	*donextstreamdatablock;

	/* sublib specific data */
	void *pipepriv;
};



#define GPF_VERSION_HANDLE		GPF_VERSION_MK(1)
struct gpf_handle {
	unsigned int	version;
	int		mutex_valid;	/* != 0, when mutex is successfully created */
	void		*mutex;		/* Lock when changing.. */
	gpf_handle_t	next;		/* Next one in the list... */

	enum gpf_flags	flags;		/* Flags */


	struct gpf_fileinfo_t fileinfo;

	/* current frame-number */
	int cur_frame;

	/* true, when started, false, when stopped */
	int started;

	struct gpf_handle_opio_t *opio_input;
	struct gpf_handle_opio_t *opio_output;
	struct gpf_handle_pipe_t *pipe;
};



#endif	/* _GPF_INT_H */
