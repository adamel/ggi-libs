/*
 ******************************************************************************

 LIBGPF: libggi io target header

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


struct libggigpf_priv;


/*
 *      "exported" Function prototypes
 */

GPFio_open			GPF_LIBGGI_open;
GPFio_close			GPF_LIBGGI_close;

GPFio_setcurrframe		GPF_LIBGGI_setcurrframe;
GPFio_getcurrframe		GPF_LIBGGI_getcurrframe;
GPFio_getnumframes		GPF_LIBGGI_getnumframes;

GPFio_read			GPF_LIBGGI_read;
GPFio_write			GPF_LIBGGI_write;

GPFio_doio			GPF_LIBGGI_doio;

GPFpipe_setup			GPF_LIBGGI_setup_input;
GPFpipe_setup			GPF_LIBGGI_setup_output;
GPFpipe_TransferNextStreamBlock	GPF_LIBGGI_transfernextstreamblock_input;
GPFpipe_TransferNextStreamBlock	GPF_LIBGGI_transfernextstreamblock_output;
GPFio_pipe_getinfolist		GPF_LIBGGI_pipe_getinfolist;




typedef ssize_t (GPF_DoConv)(struct gpf_handle_opio_t *opio,
			struct gpf_pipeline_t *pipeline,
			struct gpf_pipeline_item_t *pipe);

GPF_DoConv			GPF_LIBGGI_NoConv_input;
GPF_DoConv			GPF_LIBGGI_NoConv_output;

GPF_DoConv			GPF_LIBGGI_DoConv_input;
GPF_DoConv			GPF_LIBGGI_DoConv_output;



typedef int (GPF_map)(struct libggigpf_priv *rgba, char *buf_map,
                        size_t input_size, size_t output_size);
typedef int (GPF_unmappixel)(struct libggigpf_priv *rgba, char *buf_unmap,
                        size_t input_size, size_t output_size);

GPF_map				GPF_color_GREY_mapcolor;
GPF_map				GPF_color_TRUE_mapcolor;

GPF_unmappixel			GPF_color_GREY_unmappixel;
GPF_unmappixel			GPF_color_TRUE_unmappixel_gte16;
GPF_unmappixel			GPF_color_TRUE_unmappixel_gte8;
GPF_unmappixel			GPF_color_TRUE_unmappixel_gte4;
GPF_unmappixel			GPF_color_TRUE_unmappixel_gte2;
GPF_unmappixel			GPF_color_TRUE_unmappixel_gte1;



/* Structures needed by private structure
 */

enum libggi_opmode_t {
	OPMODE_FRAME =	1,
	OPMODE_HLINE =	2,
	OPMODE_VLINE =	3,
};



typedef struct {
        /* total = length(mask) + shift(mask)
         */
        int red_map_output;
        int red_unmap_input;
        int red_mask_input, red_mask_output;
        int red_nbits_input;
        int green_map_output;
        int green_unmap_input;
        int green_mask_input, green_mask_output;
        int green_nbits_input;
        int blue_map_output;
        int blue_unmap_input;
        int blue_mask_input, blue_mask_output;
        int blue_nbits_input;
} color_truepriv;

typedef struct {
        int shift_input;
        int shift_output;
} color_greypriv;





/* Structure holding private data.
 */
struct libggigpf_priv {
	ggi_visual_t vis;
	enum libggi_opmode_t opmode;
	ggi_mode mode;

	struct gpf_pixelformat_t pf;

	uint32 nr;
	GPF_DoConv	*doconv;

	int openvis;
	char target[GPF_MAXPARAM_LEN];

	int read_xoffset, read_yoffset;
	int write_xoffset, write_yoffset;

	void *buf;
	size_t bufsize;


	GPF_map         *domap;
	GPF_unmappixel  *dounmap;

	union {
		color_truepriv truecol;
		color_greypriv grey;
	} colorpriv;
};

#define LIBGGI_PRIV(io)	\
		((struct libggigpf_priv *)(LIBGPF_IO_PRIVATE(io)))

#define COLOR_TRUEPRIV(libggi_priv)       ((color_truepriv*)(&(libggi_priv)->colorpriv.truecol))
#define COLOR_GREYPRIV(libggi_priv)       ((color_greypriv*)(&(libggi_priv)->colorpriv.grey))
