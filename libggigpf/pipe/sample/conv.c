/*
 ******************************************************************************

 LIBGPF: <sample> conversion functions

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

#include "<sample>_gpf.h"



#warning Add your conversion functions here



int GPF_<sample>_setup(gpf_handle_t handle,
		struct gpf_handle_pipeline_t *hnd_pipeline,
		struct gpf_pipeline_item_t *pipe,
		int pipeline_channel)
{
	struct <sample>gpf_priv *priv;

	priv = <sample>_PRIV(pipe);


	GPFDPRINT("pipe-<sample>: setup conversion\n");


#warning Initialize your pipe here

	/* This function is the right place
	 * to determine, which conversion function(s)
	 * should be used in common and/or certain cases
	 */

	/* Return this on success, otherwise an
	 * proper error-code
	 */
	return GGI_OK;
}	/* GPF_<sample>_setup */
