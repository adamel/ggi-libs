/*
 ******************************************************************************

 LIBGPF: hsv io pipe header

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

#include <ggi/internal/gpf.h>
#include <ggi/internal/gpf_debug.h>
#include <ggi/internal/gpf_helpers.h>

#include <string.h>
#include <math.h>

#define MIN(a,b) (a)<(b)?(a):(b)
#define MAX(a,b) (a)>(b)?(a):(b)

/*
 *      "exported" Function prototypes
 */

GPFpipe_setup			GPF_HSV_setup;
GPFpipe_getformat		GPF_HSV_getformat;
GPFpipe_getinfolist		GPF_HSV_getinfolist;
GPFpipe_TransferNextStreamBlock	GPF_HSV_transfernextstreamblock;


/*
 *	internal function prototypes
 */


struct hsvgpf_priv;

typedef ssize_t (DoConversion)(struct gpf_pipeline_t *pipeline,
			       struct gpf_pipeline_item_t *pipeitem,
			       ssize_t buf_size);

typedef int (GPF_map)(struct hsvgpf_priv *hsv, char *buf_map,
			size_t input_size, size_t output_size);			
typedef int (GPF_unmappixel)(struct hsvgpf_priv *hsv, char *buf_unmap,
			size_t input_size, size_t output_size);

/* Structures needed by private structure 
 * (nothing at the moment)
*/

/* Structure holding private data.
 */
struct hsvgpf_priv {
  size_t input_data_size;
  size_t output_data_size;
  
  struct gpf_pixelformat_t pf_input;
  struct gpf_pixelformat_t pf_output;
  
  GPF_map		*domap;
  GPF_unmappixel	*dounmap;

  DoConversion	*doconversion;
};


#define HSV_PRIV(pipe)		\
		((struct hsvgpf_priv *)(LIBGPF_PIPE_PRIVATE(pipe)))
