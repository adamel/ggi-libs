/*
 ******************************************************************************

 LIBGPF: stubs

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

#include <ggi/internal/gpf.h>


/* for multiimage Formats (animated gif, interlaced jpeg, video, ...)
 */
int gpfSelectImage(gpf_handle_t handle, int num_image)
{
	return handle->opio_input->selectimage(handle,
					handle->opio_input,
					num_image);
}	/* gpfSelectImage */


int gpfGetSelectedImage(gpf_handle_t handle, int *num_image)
{
	return handle->opio_input->getselectedimage(handle,
					handle->opio_input,
					num_image);
}	/* gpfGetSelectedImage */


int gpfGetNumImages(gpf_handle_t handle, int *num_images)
{
	return handle->opio_input->getnumimages(handle,
					handle->opio_input,
					num_images);
}	/* gpfGetNumImages */


int gpfStartStream(gpf_handle_t handle)
{
	return handle->opio_input->startstream(handle,
					handle->opio_input);
#if 0
	return handle->pipe->startstream(handle);
#endif
}	/* gpfStartStream */


int gpfStopStream(gpf_handle_t handle)
{
	return handle->opio_input->stopstream(handle,
					handle->opio_input);

#if 0
	return handle->pipe->stopstream(handle);
#endif
}	/* gpfStopStream */


int gpfDoNextStreamDataBlock(gpf_handle_t handle, gpfIndicatorCallback cbI)
{
	return handle->opio_input->donextstreamdatablock(handle,
					handle->opio_input);
#if 0
	return handle->pipe->donextstreamdatablock(handle, cbI);
#endif
}	/* gpfDoNextStreamDataBlock */

