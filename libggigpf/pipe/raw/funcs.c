/*
 ******************************************************************************

 LIBGPF: raw io pipe functions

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

#include "raw_gpf.h"


int GPF_RAW_startstream(gpf_handle_t handle)
{
	struct rawgpf_priv *priv;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RAW_PRIV(handle);

#if 0
	handle->started = 1;
#endif

	return GGI_OK;
}	/* GPF_RAW_startstream */


int GPF_RAW_stopstream(gpf_handle_t handle)
{
	struct rawgpf_priv *priv;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RAW_PRIV(handle);

#if 0
	handle->started = 0;
#endif

	return GGI_OK;
}	/* GPF_RAW_stopstream */


int GPF_RAW_donextstreamdatablock(gpf_handle_t handle,
                                gpfIndicatorCallback cbI)
{
	struct rawgpf_priv *priv;

	GPFDPRINT_PIPE("%s:%s:%i: called\n", DEBUG_INFO);
	priv = RAW_PRIV(handle);

	if (gpfIsStopped(handle)) return GGI_OK;

#if 0
	if (opio->type & GPF_DLTYPE_INPUT) {
		return opio->opproto->read(handle, opio, priv->buf, priv->bufsize);
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		return opio->opproto->write(handle, opio, priv->buf, priv->bufsize);
	}	/* if */
#endif

	return GGI_OK;
}	/* GPF_RAW_donextstreamdatablock */
