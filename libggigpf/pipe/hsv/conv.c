/*
 ******************************************************************************

 LIBGPF: hsv conversion functions

 Copyright (C) 2003 Vincent Cruz	[vcruz@free.fr]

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

#include "hsv_gpf.h"

static ssize_t _gpfHSV_conv(struct gpf_pipeline_t *pipeline,
			    struct gpf_pipeline_item_t *pipeitem,
			    ssize_t buf_size)
{
  	struct hsvgpf_priv *priv;
	size_t conv_bytes;
	size_t readbytes;
	size_t writebytes;
	ssize_t rc;
	
	priv = HSV_PRIV(pipeitem);

	LIB_ASSERT(pipeitem->buf_conv_size == sizeof(ggi_color),
		"pipeitem->buf_conv_size != sizeof(ggi_color)\n");

	pipeitem->readbytes = pipeitem->writebytes = 0;
	conv_bytes = buf_size;
	while (conv_bytes > 0) {
		readbytes = pipeline->read(pipeitem,
					   PF_ByPP(priv->pf_input.size),
					   (size_t)buf_size);
		if (readbytes == 0) break;	/* ready ? */

		if (readbytes < PF_ByPP(priv->pf_input.size)) {
		  DPRINT_TRANSFER("pipe-hsv: (after reading) read position at %lu, "
				     "write position at %lu, cache %lu byte(s)\n",
				     PIPE_READBUFPOS(pipeitem), PIPE_WRITEBUFPOS(pipeitem), conv_bytes);
		  PIPE_READCACHEDATA(pipeitem, conv_bytes);
			goto exit;
		}	/* if */
		LIB_ASSERT(readbytes == PF_ByPP(priv->pf_input.size),
			"readbytes != PF_ByPP(priv->pf_input.size\n");

		pipeitem->readbytes += readbytes;

		priv->dounmap(priv, pipeitem->buf_conv,
			      PF_ByPP(priv->pf_input.size),
			      pipeitem->buf_conv_size);

		priv->domap(priv, pipeitem->buf_conv,
			    pipeitem->buf_conv_size,
			    PF_ByPP(priv->pf_output.size));

		writebytes = pipeline->write(pipeitem,
					     PF_ByPP(priv->pf_output.size),
					     PIPE_WRITEBUFSIZE(pipeitem));
	
		if (writebytes < PF_ByPP(priv->pf_output.size)) {
		  DPRINT_TRANSFER("pipe-hsv: (after reading) read position at %i, "
				     "write position at %i, cache %i byte(s)\n",
				     PIPE_READBUFPOS(pipeitem), PIPE_WRITEBUFPOS(pipeitem), conv_bytes);
		  PIPE_READCACHEDATA(pipeitem, conv_bytes);
		  goto exit;
		}	/* if */
		
		LIB_ASSERT(writebytes == PF_ByPP(priv->pf_output.size),
			"writebytes != PF_ByPP(priv->pf_output.size\n");
		
		pipeitem->writebytes += readbytes;
		conv_bytes -= readbytes;
	}	/* while */
	
	PIPE_READCACHESIZE(pipeitem) = 0;
	DPRINT_TRANSFER("pipe-hsv: (after reading) read position at %i, "
			   "write position at %i, 0 bytes cached\n",
			   PIPE_READBUFPOS(pipeitem), PIPE_WRITEBUFPOS(pipeitem));
	
exit:
	DPRINT_TRANSFER("pipe-hsv: %i bytes transfered\n",
			   pipeitem->writebytes);

	rc = pipeitem->writebytes;
	return rc;
}	/* _gpfHSV_conv */	



static int GPF_color_hsv_mapcolor (struct hsvgpf_priv *hsv, char *buf_map,
			    size_t input_size, size_t output_size) 
{
	LIB_ASSERT(input_size  == sizeof(ggi_float[3]),
		"input_size != sizeof(ggi_float[3])\n");
	LIB_ASSERT(output_size == sizeof(ggi_float[3]),
		"output_size != sizeof(ggi_float[3])\n");

	DPRINT_CONV("%s:%s:%i: input_size: %i, output_size: %i\n",
		DEBUG_INFO, input_size, output_size);

	/* nothing to do here as the values are already in the right
	 * format
	 */

	return GGI_OK;
}	/* GPF_color_hsv_mapcolor */


static int GPF_color_rgba_mapcolor (struct hsvgpf_priv *hsv, char *buf_map,
			     size_t input_size, size_t output_size) 
{
	ggi_color col;
	ggi_float pix[3];
	ggi_float rc, gc, bc, max, min, delta;

	LIB_ASSERT(input_size  == sizeof(ggi_color),
		"input_size != sizeof(ggi_color)\n");
	LIB_ASSERT(output_size == sizeof(ggi_float[3]),
		"output_size != sizeof(ggi_float[3])\n");
  
	DPRINT_CONV("%s:%s:%i: input_size: %i, output_size: %i\n",
		DEBUG_INFO, input_size, output_size);

	memcpy(&col, buf_map, input_size);

	/* Code taken from 
	 *   libgcp/gcp/color.c
	 *   int gcpHSV2RGBA(ggi_visual_t, const gcp_HSVcolor*, gcp_RGBAcolor*)
	 */

	/* Convert rgba color to hsv */
	rc = (ggi_float)col.r / 65535.0f;
	gc = (ggi_float)col.g / 65535.0f;
	bc = (ggi_float)col.b / 65535.0f;
  
	max    = MAX(rc, MAX(gc, bc));
	min    = MIN(rc, MIN(gc, bc));
	delta  = max - min;
	pix[2] = max;
  
	if (max != 0.0f) {
		pix[1] = delta / max;
	} else {
		pix[1] = 0.0f;
	}	/* if */
  
	if (pix[1] == 0.0f) {
		pix[0] = 0.0f;
	} else {
		if (rc == max) {
			pix[0] = (gc - bc) / delta;
		} else if (gc == max) {
			pix[0] = 2.0f + (bc - rc) / delta;
		} else if (bc == max) {
			pix[0] = 4.0f + (rc - gc) / delta;
		}	/* if */
    
		pix[0] *= 60.0f;
		if (pix[0] < 0) {
			pix[0] += 360.0f;
		}	/* if */
	}	/* if */
  
	pix[0] = (pix[0] / 180.0f * M_PI);
  
	memcpy(buf_map, &pix, output_size);

	DPRINT_CONV("hsv_mapcolor(%p, {r=0x%X, g=0x%X, b=0x%X}) returning {h=%f,s=%f,v=%f}\n",
		hsv, col.r, col.g, col.b, pix[0], pix[1], pix[2]);
  
	return GGI_OK;
}	/* GPF_color_rgba_mapcolor */


static int GPF_color_hsv_unmappixel(struct hsvgpf_priv *hsv, char *buf_map,
			     size_t input_size, size_t output_size) 
{
	LIB_ASSERT(input_size  == sizeof(ggi_float[3]),
		"input_size != sizeof(ggi_float[3])\n");
	LIB_ASSERT(output_size == sizeof(ggi_float[3]),
		"output_size != sizeof(ggi_float[3]\n");
  
	DPRINT_CONV("%s:%s:%i: input_size: %i, output_size: %i\n",
		 DEBUG_INFO, input_size, output_size);
  
	/* nothing to do here as the values are already in the right
	 * format
	 */

	return GGI_OK;
}	/* GPF_color_hsv_unmappixel */


static int GPF_color_rgba_unmappixel(struct hsvgpf_priv *hsv, char *buf_unmap,
			       size_t input_size, size_t output_size) 
{
	ggi_color rgba;
	ggi_float pix[3];
  
	int i;

	ggi_float f, x, y, z;
	ggi_float h, v;
  
	LIB_ASSERT(input_size  == sizeof(ggi_float[3]),
		"input_size != sizeof(ggi_float[3])\n");
	LIB_ASSERT(output_size == sizeof(ggi_color),
		"output_size != sizeof(ggi_color)\n");
  
	DPRINT_CONV("%s:%s:%i: input_size: %lu, output_size: %lu\n",
		DEBUG_INFO, input_size, output_size);
  
	memcpy(&hsv, buf_unmap, input_size);

	h = (pix[0] * 180.0f / M_PI);
	v = pix[2];
  
	v *= 65535.0f;
  
	if (pix[1] == 0.0f) {
		rgba.r = rgba.g = rgba.b = (int)v;
	} else {
		while (h < 0) {
			h += 360.0f;
		}	/* while */

		h = fmod(h, 360.0f) / 60.0f;
		i = (int)h;
		f = h - i;
		x = v * (1.0f - pix[1]);
		y = v * (1.0f - (pix[1] * f));
		z = v * (1.0f - (pix[1] * (1.0f - f)));
    
		switch (i) {
		case 0:
			rgba.r = v;
			rgba.g = z;
			rgba.b = x;
			break;

		case 1:
			rgba.r = y;
			rgba.g = v;
			rgba.b = x;
			break;

		case 2:
			rgba.r = x;
			rgba.g = v;
			rgba.b = z;
			break;
		case 3:
			rgba.r = x;
			rgba.g = y;
			rgba.b = v;
			break;
		case 4:
			rgba.r = z;
			rgba.g = x;
			rgba.b = v;
			break;
		case 5:
			rgba.r = v;
			rgba.g = x;
			rgba.b = y;
			break;
		}	/* switch */
	}	/* if */

	rgba.a = 0xFFFF;

	memcpy(buf_unmap, &rgba, output_size);

	return GGI_OK;
}	/* GPF_color_rgba_unmappixel */


int GPF_HSV_setup(gpf_handle_t handle,
		  struct gpf_handle_pipeline_t *hnd_pipeline,
		  struct gpf_pipeline_item_t *pipeitem,
		  int pipeline_channel)
{
        struct hsvgpf_priv *priv;

	priv = HSV_PRIV(pipeitem);

	DPRINT("pipe-hsv: setup conversion\n");

	if (priv->pf_input.flags & GPF_PIPE_DF_HSV) {
	  priv->dounmap = GPF_color_hsv_unmappixel;
	}
	else {
	  priv->dounmap = GPF_color_rgba_unmappixel;
	} /* if */

	if (priv->pf_output.flags & GPF_PIPE_DF_HSV) {
	  priv->domap = GPF_color_hsv_mapcolor;
	}
	else {
	  priv->domap = GPF_color_rgba_mapcolor;
	} /* if */

	priv->doconversion = _gpfHSV_conv;

	return GGI_OK;
}	/* GPF_hsv_setup */
