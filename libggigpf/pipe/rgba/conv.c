/*
 ******************************************************************************

 LIBGPF: rgba io pipe functions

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

#include "rgba_gpf.h"


enum conv_func_t {

	RGBA_332 =	1,
	RGBA_332_GRAY =	2,
	RGBA_555 =	3,
	RGBA_565 =	4,
	RGBA_888 =	5,
	RGBA_8888 = 	6,
	RGBA_AAA2 = 	7,
	RGBA_FFF =	8,
	RGBA_FFFF =	9,
};



static int _gpfRGBA_conv_raw(gpf_handle_t handle,
	void *buf_input, void *buf_output,
	size_t buf_size)
{
	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);

	/* used to do raw data transfer, which is possible,
	 * when input and output uses the same colorformat.
	 */

	return GGI_OK;
}	/* _gpfRGBA_conv_raw */







int _gpfRGBA_conv_init(gpf_handle_t handle)
{
	struct rgbagpf_priv *priv;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RGBA_PRIV(handle);


	if (priv->colorformat_input & GPF_PIPE_DF_RGB_332) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGB_332_GRAY) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGB_555) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGB_565) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGB_888) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGBA_8888) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGBA_AAA2) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGB_FFF) {

	} else if (priv->colorformat_input & GPF_PIPE_DF_RGBA_FFFF) {

	}	/* if */
	

	priv->doconversion = _gpfRGBA_conv_raw;

	return GGI_OK;
}	/* _gpfRGBA_conv_init */
