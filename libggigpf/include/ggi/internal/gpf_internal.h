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

#ifndef _GPF_INTERNAL_INTERNAL_H
#define _GPF_INTERNAL_INTERNAL_H


#include <ggi/internal/gpf.h>
#include <stdarg.h>

/* Internal parsing functions
 */

int _gpfParseArgs(const char *args, va_list *argptr, ...);

int _gpfParseProtocol(const char *argf, va_list ap,
		char *protocol, char *proto_argf, va_list *proto_ap);

/* Returns the pointer pointing to the next argument of the last
 * one in fmt.
 */
int _gpfGetLastArg(char *fmt, va_list *ap);




/* Internal open/close functions
 */


int _gpfOpenTarget(gpf_handle_t hnd, const char *target,
		const char *argf, va_list ap, int type);

int _gpfCloseTarget(gpf_handle_t hnd, int type);


int _gpfOpenProtocol(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		const char *protocol, const char *argf, va_list ap);

int _gpfCloseProtocol(gpf_handle_t hnd, struct gpf_handle_opio_t *opio);




/* handle creation/destruction
 */

gpf_handle_t _gpfNewHandle(void);
int _gpfDestroyHandle(gpf_handle_t hnd);



/* helper functions
 */

void _gpf_mem_error(void);
void *_gpf_malloc(size_t siz);
void *_gpf_calloc(size_t siz);
void *_gpf_realloc(void *ptr, size_t siz);



/* convenient macros
 */


#define GPF_MAXPARAM_LEN       512


/* handle macros */
#define LIBGPF_FLAGS(hnd)		((hnd)->flags)

/* io macros */
#define LIBGPF_IO_PRIVATE(opio)		((opio)->iopriv)
#define LIBGPF_IO_DLHANDLE(opio)	((opio)->dlhandle)

/* proto macros */
#define LIBGPF_PROTO_PRIVATE(opio)	((opio)->opproto->protopriv)
#define LIBGPF_PROTO_DLHANDLE(opio)	((opio)->opproto->dlhandle)


#endif	/* _GPF_INTERNAL_INTERNAL_H */
