/*
 ******************************************************************************

 LIBGPF: <sample> protocol header

 Copyright (C) 2002 <Author>	[<you@there.com>]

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
#include <ggi/internal/gpf_debug.h>

#warning Add here the include files you need

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <unistd.h>


/*
 *      "exported" Function prototypes
 */

GPFproto_open		GPF_<sample>_open;
GPFproto_close		GPF_<sample>_close;

GPFproto_read		GPF_<sample>_read;
GPFproto_read_str	GPF_<sample>_read_str;
GPFproto_write		GPF_<sample>_write;
GPFproto_write_str	GPF_<sample>_write_str;

GPFproto_lseek		GPF_<sample>_lseek;
GPFproto_flush		GPF_<sample>_flush;
GPFproto_eos		GPF_<sample>_eos;



/* Structure holding private data.
 */
struct <sample>gpf_priv {
	int fd;

#warning Add protocol specific variables you need here
};

#define <sample>_PRIV(io)		\
		((struct <sample>gpf_priv *)(LIBGPF_PROTO_PRIVATE(io)))
