/*
******************************************************************************

   LibGPF API header file

   Copyright (C) 2000      Andreas Beck		[becka@ggi-project.org]
   Copyright (C) 2000-2001 Christoph Egger	[Christoph_Egger@t-online.de]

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


#ifndef _GPF_H
#define _GPF_H


#include <stdio.h>
#include <stdlib.h>



/* Startup/Shutdown:
 */

int gpfInit(void);
int gpfExit(void);
void gpfPanic(const char *format,...);


/* Structure
 */

#ifdef HAVE_STRUCT_GPF
typedef struct gpf_handle *gpf_handle_t;
#else
struct gpf_handle { };

typedef struct gpf_handle *gpf_handle_t;
#endif


enum gpf_flags {
	GPF_REQUEST_MASK	= 0xFFFFFFFF,
	GPF_RESPONSE_MASK	= 0xFFFFFFFF,

	/* start/continue playing starting with current frame
	 * (default)
	 */
	GPF_CONTINUE		= 0x00000000,

	/* start/continue playing starting with first frame */
	GPF_FIRST_FRAME		= 0x00000001,

	/* may skip some data */
	GPF_MAY_SKIP		= 0x00000002,

	/* need realtime capabilities */
	GPF_REALTIME		= 0x00000004,

	/* need an exactly constant rate */
	GPF_FIXED_RATE		= 0x00000008,

	/* transfer rate given in KByte/s
	 * (default)
	 */
	GPF_RATE_KBYTE		= 0x00000010,

	/* transfer rate given in KBit/s
	 */
	GPF_RATE_KBIT		= 0x00000020,
};




enum gpf_colorformat_t {
	GPF_CF_RAW	= 0,	/* raw format */
	GPF_CF_RGBA	= 1,	/* rgba/bgra format */
	GPF_CF_YUV	= 2,	/* yuv (4:4:4, 4:2:2, 4:2:1) format */
	GPF_CF_YIQ	= 3,	/* yiq format */
	GPF_CF_YCbCr	= 4,	/* ycbcr (= Kodak PhotoCD) format */
};


typedef struct {
	enum gpf_colorformat_t cf;

	union {
		ggi_color rgba;
		/* TODO: Add types for YUV, YIQ and YCbCr */
	} type;
} gpf_color;


struct gpf_rgba_format_t {

	/*
	 * Simple and common things first :
	 *
	 * Usage of the mask/shift pairs:
	 * If new_value is the _sizeof(ggi_pixel)*8bit_ value of the thing
	 * you want to set, you do
	 *
	 * *pointer &= ~???_mask;	// Mask out old bits
	 * *pointer |= (new_value>>shift) & ???_mask;
	 *
	 * The reason to use 32 bit and "downshifting" is alignment
	 * and extensibility. You can easily adjust to other datasizes
	 * with a simple addition ...
	 */

	/* Simple colors:
	 */
	ggi_pixel	red_mask;	/* Bitmask of red bits */
	int		red_shift;	/* Shift  for red bits */

	ggi_pixel	green_mask;	/* Bitmask of green bits */
	int		green_shift;	/* Shift  for green bits */

	ggi_pixel	blue_mask;	/* Bitmask of blue bits */
	int		blue_shift;	/* Shift  for blue bits */

	ggi_pixel	alpha_mask;	/* Bitmask of alphachannel bits */
	int		alpha_shift;	/* Shift  for alpha bits */
};


struct gpf_yuv_format_t {
	unsigned char	y_mask[8];	/* 8 byte bitmask of y bits */
	int		y_shift;	/* Shift for y bits */

	ggi_pixel	u_mask;		/* 4 byte bitmask of u bits */
	int		u_shift;	/* Shift for u bits */

	ggi_pixel	v_mask;		/* 4 byte bitmask of v bits */
	int		v_shift;	/* Shift for v bits */
};


struct gpf_yiq_format_t {
	unsigned char	y_mask[8];	/* 8 byte bitmask of y bits */
	int		y_shift;	/* Shift for y bits */

	ggi_pixel	i_mask;		/* 4 byte bitmask of i bits */
	int		i_shift;	/* Shift for i bits */

	ggi_pixel	q_mask;		/* 4 byte bitmask of q bits */
	int		q_shift;	/* Shift for q bits */
};


struct gpf_ycbcr_format_t {
	unsigned char	y_mask[8];	/* 8 byte bitmask of y bits */
	int		y_shift;	/* Shift for y bits */

	ggi_pixel	cb_mask;	/* 4 byte bitmask of Cb bits */
	int		cb_shift;	/* Shift for Cb bits */

	ggi_pixel	cr_mask;	/* 4 byte bitmask of Cr bits */
	int		cr_shift;	/* Shift for Cr bits */
};



struct gpf_pixelformat_t {
	int		depth;		/* Number of significant bits */
	int		size;		/* Physical size in bits */

	enum gpf_colorformat_t cf;
	int flags;	/* for internal use - no meaning otherwise */

	union {
		struct gpf_rgba_format_t rgba;
		struct gpf_yuv_format_t yuv;
		struct gpf_yiq_format_t yiq;
		struct gpf_ycbcr_format_t ycbcr;
	} type;
};


struct gpf_fileinfo_t {
	int width,height;
	int frames;
	int palette_size;	/* -1 means no palette */

	/* We can probably borrow from DirectBuffer here */
	struct gpf_pixelformat_t pixelformat;

	/* An image might have additional data (i.e. videos has sound-data).
	 * As the user knows, which (picture/video)-data-format they 
	 * transfer, they know also how to interpret the void *data.
	 */
	void *data;
	size_t datasize;
};





/* Opens a source and a destination target.
 * The syntax is this:
 *	"<input-target>", "<input-target-options>",
 *	"<output-target>", "<output-target-options>"
 * 
 * <target>: The io-target used for input (source) / output (sink)
 * <target-options>: Here you can tell the io-target, what to do.
 *		Note, that this format is target dependent.
 * 
 * 1. Example how to load an avi-video from an webserver through a proxy
 * into a libbuf object, where a gstreamer avi-plugin is used to do this:
 *
 * ggiBuf_t buf = ggiBufCreateBuffer(vis, ...);
 * ...
 * handle = gpfOpen("gstreamer", "-location=www-proxy(%s) -plugin=avi",
 *		"libbuf", "-buf=%p",
 *		"http://www.avi-collection.org/intro.avi", buf);
 *
 * 2. Example how to load a gif-picture from local disk into a GGI visual:
 *
 * vis = ggiOpen("memory");
 * ...
 * handle = gpfOpen("gif",
 *	"-location=file:/usr/local/ftp/pub/picture-collection/GGI_logo.gif",
 *	"libggi", "-vis=%p", vis);
 *
 * 3. Example how to save a jpg-picture from GGI visual
 * to a remote ftpserver.
 *
 * handle = gpfOpen("libggi","-vis=%p",
 *	"jpg", "-location=ftp://ftp.picture-collection.org/pub/image.jpg",
 *	vis);
 */

gpf_handle_t gpfOpen(const char *input, const char *inputargf,
		     const char *output, const char *outputargf, ...);

int gpfOpenInput(gpf_handle_t *handle, const char *input, const char *argf, ...);
int gpfOpenOutput(gpf_handle_t *handle, const char *output, const char *argf, ...);


/* Close a given stream, flush buffers and free ressources.
 */
int gpfClose (gpf_handle_t handle);

int gpfCloseInput(gpf_handle_t handle);
int gpfCloseOutput(gpf_handle_t handle);


#define GPF_DLTYPE_INPUT	0x01
#define GPF_DLTYPE_OUTPUT	0x02

int gpfIsOpened(gpf_handle_t handle, int type);



/* for multiimage Formats (animated gif, interlaced jpeg, video, ...)
 */
int gpfSetCurrFrame(gpf_handle_t handle, int num_frame);
int gpfGetCurrFrae(gpf_handle_t handle, int *num_frame);
int gpfGetNumFrames(gpf_handle_t handle, int *num_frames);


/* transfer rate
 */
int gpfSetTransferRate(gpf_handle_t handle, int rate);
int gpfGetTransferRate(gpf_handle_t handle);


/* get the most important file data
 */
int gpfGetFileInfo(gpf_handle_t handle, struct gpf_fileinfo_t **info);



/* Flag handling. Changing flags have only an effect, when
 * data-transfer is stopped.
 */

#define gpfAddFlags(handle, flags)	\
	gpfSetFlags(handle, gpfGetFlags(handle) | flags);

#define gpfRemoveFlags(handle, flags)	\
	gpfSetFlags(handle, gpfGetFlags(handle) & ~flags);

enum gpf_flags gpfSetFlags(gpf_handle_t handle, enum gpf_flags flags);
enum gpf_flags gpfGetFlags(gpf_handle_t handle);


typedef void (*gpfIndicatorCallback)(int current, int total);


int gpfStartStream(gpf_handle_t handle);
int gpfStopStream(gpf_handle_t handle);

int gpfTransferNextStreamBlock(gpf_handle_t handle, gpfIndicatorCallback cbI);

int gpfIsStopped(gpf_handle_t handle);
int gpfIsEOS(gpf_handle_t handle);


#endif	/* _GPF_H */
