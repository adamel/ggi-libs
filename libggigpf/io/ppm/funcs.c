/*
 ******************************************************************************

 LIBGPF: ppm io target functions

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

#include "ppm_gpf.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>


int GPF_PPM_open(gpf_handle_t handle, struct gpf_handle_opio_t *opio)
{
	int flags = 0;
	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	if (opio->type & GPF_DLTYPE_INPUT) {
		flags = O_SYNC | O_RDONLY;
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		flags = O_SYNC | O_CREAT | O_TRUNC | O_WRONLY /* O_RDWR */;
	}	/* if */

	LIB_ASSERT(flags != 0);

	return opio->opproto->open(handle, opio, flags);

#warning read picture size and fill in the priv structure
}	/* GPF_PPM_open */


int GPF_PPM_close(gpf_handle_t handle, struct gpf_handle_opio_t *opio)
{
	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

	return opio->opproto->close(handle, opio);
}	/* GPF_PPM_close */




int GPF_PPM_selectimage(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio, int num_image)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);


	if (opio->type & GPF_DLTYPE_INPUT) {
		if (num_image != 1) return GGI_ENODEVICE;

		return GGI_OK;
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		if (num_image != 1) return GGI_ENODEVICE;

		return GGI_OK;
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_PPM_selectimage */


int GPF_PPM_getselectedimage(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio, int *num_image)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);


	if (opio->type & GPF_DLTYPE_INPUT) {
		*num_image = 1;
		return (*num_image > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		*num_image = 1;
		return (*num_image > 0) ? GGI_OK : GGI_ENODEVICE;
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_PPM_getselectedimage */


int GPF_PPM_getnumimages(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio, int *num_images)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);

	return 1;
}	/* GPF_PPM_getnumimages */




int GPF_PPM_startstream(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);

	handle->started = 1;

	return GGI_OK;
}	/* GPF_PPM_startstream */


int GPF_PPM_stopstream(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);

	handle->started = 0;

	return GGI_OK;
}	/* GPF_PPM_stopstream */




int GPF_PPM_donextstreamdatablock(gpf_handle_t handle,
			struct gpf_handle_opio_t *opio)
{
	struct ppmgpf_priv *priv;

	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);
	priv = PPM_PRIV(opio);


	if (gpfIsStopped(handle)) return GGI_OK;

	if (opio->type & GPF_DLTYPE_INPUT) {
		return opio->opproto->read(handle, opio,
					priv->buf, priv->bufsize);
#warning evaluate buf-data
	}	/* if */

	if (opio->type & GPF_DLTYPE_OUTPUT) {
		return opio->opproto->write(handle, opio,
					priv->buf, priv->bufsize);

#warning evaluate buf-data
	}	/* if */

	return GGI_ENODEVICE;
}	/* GPF_PPM_donextstreamdatablock */
