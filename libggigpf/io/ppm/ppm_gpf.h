/*
 ******************************************************************************

 LIBGPF: ppm io target header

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

GPFio_open			GPF_PPM_open;
GPFio_close			GPF_PPM_close;

GPFio_selectimage		GPF_PPM_selectimage;
GPFio_getselectedimage		GPF_PPM_getselectedimage;
GPFio_getnumimages		GPF_PPM_getnumimages;

GPFio_read			GPF_PPM_read;
GPFio_write			GPF_PPM_write;

GPFio_doio			GPF_PPM_doio;

GPFio_pipe_bufquery		GPF_PPM_pipe_bufquery;
GPFio_pipe_bufcheck		GPF_PPM_pipe_bufcheck;

GPFio_pipe_colorquery		GPF_PPM_pipe_colorquery;



enum ppm_opmode_t {
	OPMODE_FRAME =	1,
	OPMODE_HLINE =	2,
	OPMODE_VLINE =	3,
};

enum ppm_format_t {
	PPM_FORMAT_P3 =	1,
	PPM_FORMAT_P6 = 4, 
};



#define MAX_LINELEN     2048
#define COMMENT_CHAR    '#'
#define QUOTE_CHARS     "'\""

#define SKIPWHITE(str)  {while (isspace((int)*(str)) && *(str) != '\0' \
				&& *(str) != COMMENT_CHAR) { (str)++; }}
#define SKIPNONWHITE(str) {while (!isspace((int)*(str)) && *(str) != '\0' \
				&& *(str) != COMMENT_CHAR) { (str)++; }}
#define SKIPTOEND(str)  {while (*(str) != '\0' && *(str) != '\n' \
				&& *(str) != COMMENT_CHAR) { (str)++; }}


/* Structure holding private data.
 */
struct ppmgpf_priv {
	int colorquery_count;

	enum ppm_opmode_t opmode;
	enum ppm_format_t format;

	int width, height, bitdepth, depth;
	int bypp; /* bytes per pixel */
	struct gpf_pixelformat_t pf;

	int read_xoffset, read_yoffset;
	int write_xoffset, write_yoffset;

	void *buf;
	size_t bufsize;
};

#define PPM_PRIV(io)		\
		((struct ppmgpf_priv *)(LIBGPF_IO_PRIVATE(io)))
