/*
 ******************************************************************************

 LIBGPF: internal functions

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
#include <ggi/internal/gpf_internal.h>
#include <ggi/internal/gpf_debug.h>

#include <stdlib.h>
#include <string.h>


/*
******************************************************************************
 Default functions for op-structs
******************************************************************************
*/

static int _default_error(void)
{
	GPFDPRINT_CORE("_default_error() called\n");
	return GGI_ENOFUNC;
}	/* _default_error */


/*
******************************************************************************
 Memory allocation
******************************************************************************
*/

void _gpf_mem_error(void) {
	ggiPanic("LibGPF is out of memory!\n");
}	/* _gpf_mem_error */


void *_gpf_malloc(size_t siz)
{
	void *mem = calloc(1, siz);

	if (mem == NULL) {
		_gpf_mem_error();
	}	/* if */

	return mem;
}	/* _gpf_malloc */


void *_gpf_calloc(size_t siz)
{
	void *mem = calloc(1, siz);

	if (mem == NULL) {
		_gpf_mem_error();
	}	/* if */

	return mem;
}	/* _gpf_calloc */


void *_gpf_realloc(void *ptr, size_t siz)
{
	void *mem = realloc(ptr, siz);

	if (mem == NULL) {
		_gpf_mem_error();
	}	/* if */

	return mem;
}	/* _gpf_realloc */


/*
******************************************************************************
	op-structs initialisation
******************************************************************************
*/

static void *_gpf_init_opproto(struct gpf_handle_opproto_t *proto)
{
	proto->head.dlhandle = NULL;
	proto->head.dummy = NULL;

	proto->is_eof = 0;
	proto->ptype = GPF_PROTO_NONE;

	proto->open = (void *)_default_error;
	proto->close = (void *)_default_error;
	proto->read = (void *)_default_error;
	proto->write = (void *)_default_error;
	proto->feof = (void *)_default_error;

	return &(proto->head);
}	/* _gpf_init_opproto */


static void *_gpf_init_opio(struct gpf_handle_opio_t *io)
{
	io->head.dlhandle = NULL;
	io->head.dummy = NULL;

	_gpf_init_opproto(io->opproto);

	io->open = (void *)_default_error;
	io->close = (void *)_default_error;
	io->selectimage = (void *)_default_error;
	io->getselectedimage = (void *)_default_error;
	io->read = (void *)_default_error;
	io->write = (void *)_default_error;

	io->doio = (void *)_default_error;

	io->pipe_query = (void *)_default_error;
	io->pipe_check = (void *)_default_error;


	return &(io->head);
}	/* _gpf_init_opio */


static void *_gpf_init_pipe(struct gpf_handle_pipe_t *pipe)
{
	pipe->head.dlhandle = NULL;
	pipe->head.dummy = NULL;

	pipe->startstream = (void *)_default_error;
	pipe->stopstream = (void *)_default_error;
	pipe->donextstreamdatablock = (void *)_default_error;

	pipe->check = (void *)_default_error;
	pipe->create = (void *)_default_error;

	return &(pipe->head);
}	/* _gpf_init_pipe */


static void _gpf_init_allops(gpf_handle_t hnd, int initall)
{
	if (initall) {
		_gpf_init_opio(hnd->opio_input);
		hnd->opio_input->head.version = GPF_VERSION_HANDLE_OPIO;

		_gpf_init_opio(hnd->opio_output);
		hnd->opio_output->head.version = GPF_VERSION_HANDLE_OPIO;

		_gpf_init_pipe(hnd->pipe);
		hnd->pipe->head.version = GPF_VERSION_HANDLE_PIPE;
	}	/* if */
}	/* _gpf_init_allops */




/*
******************************************************************************
	static functions
******************************************************************************
*/

/* Make sure str contains a valid variable name. Kill everything but
 * [a-zA-Z0-9].
 */
static void mangle_variable(char *str)
{
        for (;*str; str++) {
                /**/ if ( ( *str>='A' && *str<='Z' ) ||
                          ( *str>='0' && *str<='9' ) ) continue;
                else if (   *str>='a' && *str<='z' ) *str+='A'-'a';
                else *str='_';
        }       /* for */
}       /* mangle_variable */


static int _gpfEstablishPipe(gpf_handle_t handle)
{
	struct gpf_handle_pipe_t *pipe = NULL;
	int rc = GGI_OK;
	int i;

	GPFDPRINT_CORE("%s:%s:%i: called\n", DEBUG_INFO);

	LIB_ASSERT(handle != NULL);
	LIB_ASSERT(handle->opio_input != NULL);
	LIB_ASSERT(handle->opio_output != NULL);

	pipe = handle->pipe;

	pipe->buf_input = NULL;
	pipe->buf_input_size = 0;
	pipe->input_flags = 0;

	pipe->buf_output = NULL;
	pipe->buf_output_size = 0;
	pipe->output_flags = 0;

	/* Ask output target for a buffer address to write to.
	 */
	pipe->buf_output = handle->opio_output->pipe_query(handle,
				handle->opio_output,
				&pipe->buf_output_size,
				&pipe->output_flags);

	if (pipe->buf_output != NULL) {
		/* we got a buffer address from the
		 * output target
		 *
		 * So we check, if the input target accepts the address.
		 */
		rc = handle->opio_input->pipe_check(handle,
				handle->opio_input,
				&pipe->buf_output,
				pipe->buf_output_size,
				&pipe->input_flags);

		if (rc == GGI_OK) {
			/* Input accepts buffer address
			 * This is the ideomatic way!
			 */

			pipe->buf_input = pipe->buf_output;
			pipe->buf_input_size = pipe->buf_output_size;
			pipe->input_flags = pipe->output_flags;

			goto establish;
		} else {
			goto query_input_target4buffer;
		}	/* if */

	} else {

query_input_target4buffer:

		/* Ask input target for a buffer address to read from.
		 */
		pipe->buf_input = handle->opio_input->pipe_query(handle,
				handle->opio_input,
				&pipe->buf_input_size,
				&pipe->input_flags);

		if (pipe->buf_input != NULL) {
			/* we got a buffer address from the
			 * output target
			 *
			 * So we check, if the output target
			 * accepts the address.
			 */
			rc = handle->opio_output->pipe_check(handle,
					handle->opio_output,
					&pipe->buf_input,
					pipe->buf_input_size,
					&pipe->output_flags);
			if (rc == GGI_OK) {
				/* Input accepts buffer address
				 */

				pipe->buf_output = pipe->buf_input;
				pipe->buf_output_size = pipe->buf_input_size;
				pipe->output_flags = pipe->input_flags;

				goto establish;
			} else {
				goto alloc_output_buffer;
			}	/* if */
		} else {

			/* we make three attempts before failing
			 */
			for (i = 0; i < 3; i++) {
				LIB_ASSERT(pipe->buf_input_size > 0);
				pipe->buf_input = calloc(1,
							pipe->buf_input_size);
				if (!pipe->buf_input) {
					/* not enough memory */
					if (pipe->input_flags &
						 GPF_PIPE_BUFSIZE_MAYSMALLER) {
#warning Downsize buffer more efficiently
						pipe->buf_input_size--;
						continue;
					} else {
						/* fail */
						return GGI_ENOMEM;
					}	/* if */
				}	/* if */

				rc = handle->opio_input->pipe_check(handle,
						handle->opio_input,
						&pipe->buf_input,
						pipe->buf_input_size,
						&pipe->input_flags);

				if (rc == GGI_OK) {
					/* success */
					break;
				}	/* if */

				rc = GGI_ENOMEM;
			}	/* for */

			if (rc != GGI_OK) {
				return rc;
			}	/* if */	

			if (pipe->buf_output != NULL) {
				goto establish;
			}	/* if */

			rc = handle->opio_output->pipe_check(handle,
					handle->opio_output,
					&pipe->buf_input,
					pipe->buf_input_size,
					&pipe->output_flags);

			if (rc == GGI_OK) {
				pipe->buf_output = pipe->buf_input;
				pipe->buf_output_size = pipe->buf_input_size;
				goto establish;
			}	/* if */

alloc_output_buffer:
			/* we make three attempts before failing
			 */
			for (i = 0; i < 3; i++) {
				LIB_ASSERT(pipe->buf_output_size > 0);
				pipe->buf_output = calloc(1,
						pipe->buf_output_size);
				if (!pipe->buf_output) {
					/* not enough memory */
					if (pipe->output_flags &
						 GPF_PIPE_BUFSIZE_MAYSMALLER) {
#warning Downsize buffer more efficiently
						pipe->buf_output_size--;
						continue;
					} else {
						/* fail */
						return GGI_ENOMEM;
					}	/* if */
				}	/* if */

				rc = handle->opio_input->pipe_check(handle,
						handle->opio_output,
						&pipe->buf_output,
						pipe->buf_output_size,
						&pipe->output_flags);

				if (rc == GGI_OK) {
					/* success */
					break;
				}	/* if */

				rc = GGI_ENOMEM;
			}	/* for */

			if (rc != GGI_OK) {
				if (pipe->buf_input) free(pipe->buf_input);
				return rc;
			}	/* if */	

establish:
			/* figure out, which conversion sublib fits
			 */
			rc = handle->pipe->check(handle);
			if (rc != GGI_OK) {
				goto err0;
			}	/* if */

			/* create the pipeline
			 */
			rc = handle->pipe->create(handle);
			if (rc != GGI_OK) {
				goto err0;
			}	/* if */

			/* Now we are ready to start the data-transfer
			 */

			LIB_ASSERT(rc == GGI_OK);
			return GGI_OK;
		}	/* if */
	}	/* if */

	/* should never be called */
	LIB_ASSERT(1 == 0);

	/* fail here */
	return GGI_ENODEVICE;

err0:
	return rc;
}	/* _gpfEstablishPipe */


static int _gpfDestroyPipe(gpf_handle_t handle)
{
	return GGI_OK;
}	/* _gpfDestroyPipe */




/*
******************************************************************************
	Creation and destruction of handles
******************************************************************************
*/

int _gpfOpenTarget(gpf_handle_t hnd, const char *target,
		const char *argf, va_list ap, int type)
{
	struct gpf_handle_opio_t *io = NULL;
	char protocol[GPF_MAXPARAM_LEN];
	char proto_argf[GPF_MAXPARAM_LEN];
	va_list proto_ap;
	int rc;

	io = calloc(1, sizeof(struct gpf_handle_opio_t));
	if (!io) {
		rc = GGI_ENOMEM;
		goto err0;
	}	/* if */


	GPFDPRINT_CORE("Loading target %s\n", target);

	do {
		char *tmp;


		rc = _gpfParseProtocol(argf, ap,
				protocol, proto_argf, &proto_ap);
		if (rc != GGI_OK) {
			break;
		}	/* if */


		if (strlen(target) == 0) {
			fprintf(stderr, "LIBGPF: Missing target descrptor !\n");
			rc = GGI_ENOMATCH;
			break;
		}	/* if */

		tmp = malloc(strlen(target) + 4);
		if (!tmp) {
			rc = GGI_ENOMEM;
			break;
		}	/* if */

		if (strncmp(target, "io-", 3) != 0) {
			snprintf(tmp, strlen(target) + 4, "io-%s", target);
		} else {
			strncpy(tmp, target, strlen(target));
		}	/* if */

		rc = _gpfOpenDL(hnd, io, tmp, argf, ap, type);
		free(tmp);
		if (rc != GGI_OK) {
			goto err1;
		}	/* if */

	} while (0);

	/* If protocol == NULL || proto_args == NULL, then
	 * _gpfOpenProtocol fails always here
	 */
	rc = _gpfOpenProtocol(hnd, io, protocol, proto_argf, proto_ap);
	if (rc != GGI_OK) {
		rc = GGI_ENOMEM;
		goto err2;
	}	/* if */

	io->type = type;

	if (type & GPF_DLTYPE_INPUT) {
		hnd->opio_input = io;
	}	/* if */
	if (type & GPF_DLTYPE_OUTPUT) {
		hnd->opio_output = io;
	}	/* if */


	LIB_ASSERT(io != NULL);
	LIB_ASSERT(io->opproto != NULL);


	io->open(hnd, io);


	GPFDPRINT_CORE("target %p\n", io);
	return GGI_OK;


err2:
	_gpfCloseDL(hnd, io, type);
err1:
	free(io);
err0:
	return rc;
}	/* _gpfOpenTarget */



int _gpfCloseTarget(gpf_handle_t hnd, int type)
{
	int rc;
	struct gpf_handle_opio_t **target = NULL;
	gpf_dlhandle_l *dlh = NULL;

	if (type & GPF_DLTYPE_INPUT) {
		if (hnd->opio_input == NULL) {
			/* this happens, when opening a target failed */
			return GGI_OK;
		}	/* if */

		dlh = LIBGPF_IO_DLHANDLE(hnd->opio_input);
		target = &(hnd->opio_input);
	}	/* if */
	if (type & GPF_DLTYPE_OUTPUT) {
		if (hnd->opio_output == NULL) {
			/* this happens, when opening a target failed */
			return GGI_OK;
		}	/* if */

		dlh = LIBGPF_IO_DLHANDLE(hnd->opio_output);
		target = &(hnd->opio_output);
	}	/* if */
	if (dlh == NULL) return GGI_EARGINVAL;

	LIB_ASSERT(target[0] != NULL);

	target[0]->close(hnd, target[0]);


	GPFDPRINT_CORE("Close target %p\n", target);

	do {
		rc = _gpfCloseProtocol(hnd, target[0]);
		if (rc != GGI_OK) {
			break;
		}	/* if */

		rc = _gpfCloseDL(hnd, target[0], type);
		if (rc != GGI_OK) {
			break;
		}	/* if */

		free(target[0]);
		target[0] = NULL;
	} while (0);

	return rc;
}	/* _gpfCloseTarget */


int _gpfOpenProtocol(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		const char *protocol, const char *argf, va_list ap)
{
	struct gpf_handle_opproto_t *proto = NULL;
	int rc;

	LIB_ASSERT(hnd != NULL);
	LIB_ASSERT(opio != NULL);

	if (protocol == NULL) {
		rc = GGI_ENOMATCH;
		goto err0;		
	}	/* if */

	LIB_ASSERT(protocol != NULL);

	proto = calloc(1, sizeof(struct gpf_handle_opio_t));
	if (!proto) {
		rc = GGI_ENOMEM;
		goto err0;
	}	/* if */

	opio->opproto = proto;


	GPFDPRINT_CORE("Loading protocols for %s\n", protocol);

	do {
		char *tmp;

		if (strlen(protocol) == 0) {
			fprintf(stderr, "LIBGPF: Missing protocol descriptor !\n");
			rc = GGI_ENOMATCH;
			break;
		}	/* if */

		tmp = malloc(strlen(protocol) + 7);
		if (!tmp) {
			rc = GGI_ENOMEM;
			break;
		}	/* if */

		if (strncmp(protocol, "proto-", 6) != 0) {
			snprintf(tmp, strlen(protocol) + 7,
				"proto-%s", protocol);
		} else {
			strncpy(tmp, protocol, strlen(protocol));
		}	/* if */

		rc = _gpfOpenDL(hnd, opio, tmp,
				argf, ap, GPF_DLTYPE_PROTO);
		free(tmp);
		if (rc != GGI_OK) {
			goto err1;
		}	/* if */

	} while (0);


	GPFDPRINT_CORE("protocol %p\n", opio->opproto);

	LIB_ASSERT(rc == GGI_OK);
	return GGI_OK;

err1:
	free(proto);
	opio->opproto = NULL;
err0:
	return rc;
}	/* _gpfOpenProtocol */


int _gpfCloseProtocol(gpf_handle_t hnd, struct gpf_handle_opio_t *opio)
{
	int rc = GGI_OK;

	LIB_ASSERT(hnd != NULL);
	LIB_ASSERT(opio != NULL);
	LIB_ASSERT(opio->opproto != NULL);


	GPFDPRINT_CORE("Close protocol %p\n", opio->opproto);

	do {
		rc = _gpfCloseDL(hnd, opio, GPF_DLTYPE_PROTO);
		if (rc != GGI_OK) {
			break;
		}	/* if */

		free(opio->opproto);
		opio->opproto = NULL;
	} while (0);

	return rc;
}	/* _gpfCloseProtocol */


int _gpfOpenPipe(gpf_handle_t hnd)
{
	struct gpf_handle_pipe_t *pipe = NULL;
	int rc;

	LIB_ASSERT(hnd != NULL);

	GPFDPRINT_CORE("open pipe");

	pipe = calloc(1, sizeof(struct gpf_handle_pipe_t));
	if (!pipe) {
		rc = GGI_ENOMEM;
		goto err0;
	}	/* if */


	hnd->pipe = pipe;

	rc = _gpfOpenDL(hnd, NULL, "pipe-auto", NULL, NULL, GPF_DLTYPE_PIPE);
	if (rc != GGI_OK) {
		goto err1;
	}	/* if */

	rc = _gpfEstablishPipe(hnd);
	if (rc != GGI_OK) {
		goto err2;
	}	/* if */


	LIB_ASSERT(hnd->pipe != NULL);
	return GGI_OK;

err2:
	_gpfDestroyPipe(hnd);
err1:
	free(pipe);
	hnd->pipe = NULL;
err0:
	return rc;
}	/* _gpfOpenPipe */


int _gpfClosePipe(gpf_handle_t hnd)
{
	int rc;

	LIB_ASSERT(hnd != NULL);

	do {
		rc = _gpfCloseDL(hnd, NULL, GPF_DLTYPE_PIPE);
		if (rc != GGI_OK) {
			break;
		}	/* if */

		free(hnd->pipe);
		hnd->pipe = NULL;
	} while (0);

	return rc;
}	/* _gpfClosePipe */


gpf_handle_t _gpfNewHandle(void)
{
	gpf_handle_t handle;

	handle = malloc(sizeof(*handle));
	if (handle == NULL) return NULL;

	handle->mutex = ggLockCreate();
	if (handle->mutex == NULL) goto out_freehandle;

	handle->version = GPF_VERSION_HANDLE;

#if 0
	LIBGPF_PIXFMT(handle) = calloc(1, sizeof(struct gpf_pixelformat_t));
	if (LIBGPF_PIXFMT(handle) == NULL) {
		goto out_destroylock;
	}	/* if */
#endif


	handle->opio_input = NULL;
	handle->opio_output = NULL;


	LIBGPF_FLAGS(handle) = 0;

	_gpf_init_allops(handle, 0);


	return handle;

	/* Error occured. */
#if 0
  out_destroylock:
	ggLockDestroy(handle->mutex);
#endif
  out_freehandle:
	free(handle);

	return NULL;
}	/* _gpfNewHandle */


int _gpfDestroyHandle(gpf_handle_t handle)
{
	int rc;

	rc = _gpfCloseTarget(handle, GPF_DLTYPE_INPUT);
	LIB_ASSERT(rc == GGI_OK);
	rc = _gpfCloseTarget(handle, GPF_DLTYPE_OUTPUT);
	LIB_ASSERT(rc == GGI_OK);

	free(handle->opio_input);
	free(handle->opio_output);
#if 0
	free(LIBGPF_PIXFMT(handle));
#endif
	ggLockDestroy(handle->mutex);
	free(handle);

	return GGI_OK;
}	/* _gpfDestroyHandle */
