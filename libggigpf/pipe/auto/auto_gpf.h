/*
 ******************************************************************************

 LIBGPF: auto io pipe header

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

#include <ggi/internal/gpf.h>
#include <ggi/internal/gpf_debug.h>

#include <string.h>


/*
 *      "exported" Function prototypes
 */

GPFpipe_startstream		GPF_AUTO_startstream;
GPFpipe_stopstream		GPF_AUTO_stopstream;

GPFpipe_DoNextStreamDataBlock	GPF_AUTO_donextstreamdatablock;

GPFpipe_io_query		GPF_AUTO_io_query;
GPFpipe_io_check		GPF_AUTO_io_check;




/* Structure holding private data.
 */
struct autogpf_priv {
	int dummy;
};

#define AUTO_PRIV(hnd)		\
		((struct autogpf_priv *)(LIBGPF_PIPE_PRIVATE(hnd)))
