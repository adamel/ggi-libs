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
#include <ggi/internal/gpf_pipe.h>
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
typedef ssize_t (GPFproto_read_str)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			void *buf, size_t size);

typedef ssize_t (GPFproto_write)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			void *buf, size_t size);
typedef ssize_t (GPFproto_write_str)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			void *buf, size_t size);


typedef off_t (GPFproto_lseek)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			off_t offset, int whence);
typedef int (GPFproto_flush)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio);
typedef int (GPFproto_eos)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio);


#define GPF_VERSION_HANDLE_OPPROTO	GPF_VERSION_MK(1)
struct gpf_handle_opproto_t {
	struct gpf_op_head head;

	/* only here to hold the dl stuff */
	struct gpf_pipeline_item_t *pipe;

	int is_eos;
	enum gpf_protocol_type ptype;

	GPFproto_open		*open;
	GPFproto_close		*close;
	GPFproto_read		*read;
	GPFproto_read_str	*read_str;
	GPFproto_write		*write;
	GPFproto_write_str	*write_str;

	GPFproto_lseek		*lseek;
	GPFproto_flush		*flush;
	GPFproto_eos		*eos;

	void *protopriv;
};



/* communication with the conversion module */
typedef ssize_t (GPFpipe_TransferNextStreamBlock)(gpf_handle_t handle,
				struct gpf_pipeline_item_t *prev_pipe,
				struct gpf_pipeline_item_t *curr_pipe,
				struct gpf_pipeline_item_t *next_pipe);


typedef int (GPFpipe_getinfolist)(struct gpf_pipeline_item_t *pipe);


#define GPF_VERSION_HANDLE_PIPE		GPF_VERSION_MK(1)
struct gpf_pipeline_item_t {
	struct gpf_op_head head;

	struct gpf_pipeline_item_t	*pipe;

	gpf_dlhandle_l  *dlhandle;

	struct gpf_pipeline_item_t *next;
	struct gpf_infolist_t *input_head;
	struct gpf_infolist_t *output_head;

	/* selected item for fast access */
	struct gpf_infolist_t *input;
	struct gpf_infolist_t *output;

	GPFpipe_getinfolist     *getinfolist;
	GPFpipe_TransferNextStreamBlock   *transfernextstreamblock;

	/* runtime */
	double runtime;

	/* memory usage */
	size_t buf_size;

	/* sublib specific data */
	void *pipepriv;
};



typedef ssize_t (GPFpipe_read)(struct gpf_pipeline_t *pipeline,
				int cache);

typedef ssize_t (GPFpipe_write)(struct gpf_pipeline_t *pipeline,
				int _realloc);


#define GPF_VERSION_HANDLE_PIPELINE	GPF_VERSION_MK(1)
struct gpf_pipeline_t {
	struct gpf_op_head head;

	struct gpf_pipeline_t *next;

	/* head of the list */
	struct gpf_pipeline_item_t *item_head;


	GPFpipe_read		*read;
	GPFpipe_write		*write;

	/* two buffers for transfering the data
	 * through the pipeline
	 */
	void *buf[2];
	size_t buf_size[2];
	size_t read_buf_pos, write_buf_pos;
	int read_buf, write_buf;

	/* one buffer for conversion purpose only
	 * - only used by the sublibs themself
	 */
	void *buf_conv;
	size_t buf_conv_size;


	/* resolution in pixels */
	int width, height;

	/* tranfer state */
	size_t current_transfer;
	size_t total_transfer;
};





typedef int (GPFio_open)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio);
typedef int (GPFio_close)(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio);

typedef int (GPFio_setcurrframe)(gpf_handle_t handle,
				struct gpf_handle_opio_t *opio,
				int num_frame);
typedef int (GPFio_getcurrframe)(gpf_handle_t handle,
				struct gpf_handle_opio_t *opio,
				int *num_frame);
typedef int (GPFio_getnumframes)(gpf_handle_t handle,
				struct gpf_handle_opio_t *opio,
				int *num_frames);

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
			struct gpf_pixelformat_t *pf,
			const struct gpf_pixelformat_t *pf_input,
			const struct gpf_pixelformat_t *pf_output);

typedef int (GPFio_pipe_getinfolist)(struct gpf_pipeline_item_t *pipe);


#define GPF_VERSION_HANDLE_OPIO		GPF_VERSION_MK(1)
struct gpf_handle_opio_t {
	struct gpf_op_head head;

	struct gpf_handle_opproto_t	*opproto;
	struct gpf_pipeline_item_t	*pipe;

	int type;


	/* open/close are called _after_ parsing is done
	 */
	GPFio_open			*open;
	GPFio_close			*close;

	GPFio_setcurrframe		*setcurrframe;
	GPFio_getcurrframe		*getcurrframe;
	GPFio_getnumframes		*getnumframes;

	GPFio_read			*read;
	GPFio_write			*write;


	/* called by the protocol */
	GPFio_doio		*doio;

	/* used to determine pipe sublib that most fits */
	GPFio_pipe_bufquery	*pipe_bufquery;
	GPFio_pipe_bufcheck	*pipe_bufcheck;

	GPFio_pipe_colorquery	*pipe_colorquery;
	GPFio_pipe_getinfolist	*getinfolist;
};



#define GPF_VERSION_HANDLE		GPF_VERSION_MK(1)
struct gpf_handle {
	unsigned int	version;
	int		mutex_valid;	/* != 0, when mutex is successfully created */
	void		*mutex;		/* Lock when changing.. */
	gpf_handle_t	next;		/* Next one in the list... */

	struct gpf_properties_t props;


	struct gpf_fileinfo_t fileinfo;

	/* current frame-number */
	int cur_frame;

	/* true, when started, false, when stopped */
	int started;

	struct gpf_handle_opio_t *opio_input;
	struct gpf_handle_opio_t *opio_output;

	struct gpf_pipeline_t *pipeline;
	struct gpf_pipeline_item_t *pipe_index;
};



#endif	/* _GPF_INT_H */
