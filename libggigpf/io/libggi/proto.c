/*
 ******************************************************************************

 LIBGPF: libggi io target functions (read/write)

 Copyright (C) 2001 Christoph Egger     [Christoph_Egger@t-online.de]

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

#include "libggi_gpf.h"


static int GPF_proto_open(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			const char *location, const char *mode)
{
	GPFDPRINT_LIBS("%s:%s:%i: called\n", DEBUG_INFO);

	return GGI_OK;
}	/* GPF_proto_open */


static int GPF_proto_close(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio)
{
	GPFDPRINT_LIBS("%s:%s:%i: called\n", DEBUG_INFO);

	return GGI_OK;
}	/* GPF_proto_close */


static int GPF_proto_read(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			size_t size, size_t nmemb)
{
	GPFDPRINT_LIBS("%s:%s:%i: called\n", DEBUG_INFO);

	return GGI_OK;
}	/* GPF_proto_read */


static int GPF_proto_write(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio,
			size_t size, size_t nmemb)
{
	GPFDPRINT_LIBS("%s:%s:%i: called\n", DEBUG_INFO);

	return GGI_OK;
}	/* GPF_proto_write */





int GPF_LIBGGI_init(gpf_handle_t handle,
		struct gpf_handle_opio_t *opio,
		const char *args, va_list ap)
{
	GPFDPRINT_LIBS("%s:%s:%i: called\n", DEBUG_INFO);

	opio->opproto->open = GPF_proto_open;
	opio->opproto->close = GPF_proto_close;

	opio->opproto->read = GPF_proto_read;
	opio->opproto->write = GPF_proto_write;

	return GGI_OK;
}	/* GPF_LIBGGI_init */
