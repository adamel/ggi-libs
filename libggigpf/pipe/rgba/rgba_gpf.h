/*
 ******************************************************************************

 LIBGPF: rgba io pipe header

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

GPFpipe_startstream		GPF_RGBA_startstream;
GPFpipe_stopstream		GPF_RGBA_stopstream;
GPFpipe_feof			GPF_RGBA_feof;

GPFpipe_DoNextStreamDataBlock	GPF_RGBA_donextstreamdatablock;


/*
 *	internal function prototypes
 */


typedef int (DoConversion)(gpf_handle_t handle,
			void *buf_input, void *buf_output,
			size_t buf_size);

int _gpfRGBA_conv_init(gpf_handle_t handle);



/* Structures needed by private structure
 */

typedef struct {
	/* total = length(mask) + shift(mask)
	 */
	int red_map;
	int red_unmap;
	int red_mask;
	int red_nbits;
	int green_map;
	int green_unmap;
	int green_mask;
	int green_nbits;
	int blue_map;
	int blue_unmap;
	int blue_mask;
	int blue_nbits;
} color_truepriv;

typedef struct {
	int numcols;
	ggi_color prev_col;
	ggi_pixel prev_val;
} color_palpriv;

typedef struct {
	int shift;
} color_greypriv;


/* Structure holding private data.
 */
struct rgbagpf_priv {
	int colorformat_input;
	int colorformat_output;

	DoConversion	*doconversion;

	union color_priv {
		color_truepriv truecol;
		color_palpriv  pal;
		color_greypriv grey;
	};
};

#define RGBA_PRIV(hnd)		\
		((struct rgbagpf_priv *)(LIBGPF_PIPE_PRIVATE(hnd)))
