/*
******************************************************************************

   LibGPF API header file

   Copyright (C) 2000-2001 Christoph Egger	[Christoph_Egger@t-online.de]
   Copyright (C) 2000      Andreas Beck		[becka@ggi-project.org]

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

	/* start/continue playing starting with current frame */
	GPF_CONTINUE		= 0x00000000,

	/* start/continue playing starting with first frame */
	GPF_FIRST_IMAGE		= 0x00000001,

	/* need realtime transfer */
	GPF_REALTIME		= 0x00000002,
};




#define GPF_MAX_CHANNEL	128

struct gpf_channellayout_t {
	char bitmeaning;	/* r,g,b,a, y,u,v, C,M,Y,K... */
	char bitnum;		/* number of bit for this channel */
	char layout;		/* Endianness */
	char padding;		/* ... */
};


struct gpf_pixelformat_t {
	int nbchannel;	/* number of used channel */
	struct gpf_channellayout_t layout[GPF_MAX_CHANNEL];
};


struct gpf_fileinfo_t {
	int width,height;
	int frames;
	int palette_size;	/* -1 means no palette */

	/* We can probably borrow from DirectBuffer here */
	struct gpf_pixelformat_t pixelformat;

	/* An image might have additional data (i.e. videos has sound-data).
	 * As the user knows, which (picture/video)-data-format he is
	 * about to handle, he knows also how to interpret the void *data.
	 */
	void *data;
	size_t datasize;
};





/* Opens a source and a destination target.
 * The syntax is this:
 *	<input-target(<sub-target with options>)>:<input-target-options>:
 *	<output-target(<sub-target with options>)>:(<output-target-options>)
 * 
 * <target>: The io-target used for input (source) / output (destination)
 * <sub-target>: Go through another target
 * <target-options>: Here you can tell the io-target, what to do.
 *		Note, that this format is target dependent.
 * 
 * 1. Example how to load an avi-video from an webserver through a proxy
 * into a libbuf object, where a gstreamer avi-plugin is used to do this:
 *
 * ggiBuf_t buf = ggiBufCreateBuffer(vis, ...);
 * ...
 * handle = gpfOpen("gstreamer", "(www-proxy:%s):plugin(avi)",
 *		"libbuf", "%p", "http://www.avi-collection.org/intro.avi", buf);
 *
 * 2. Example how to load a gif-picture from local disk into a GGI visual:
 *
 * vis = ggiOpen("memory");
 * ...
 * handle = gpfOpen("gif",
 *		"file:/usr/local/ftp/pub/picture-collection/GGI_logo.gif",
 *		"libggi", "%p", vis);
 *
 * 3. Example how to save a jpg-picture from GGI visual
 * to a remote ftpserver.
 *
 * handle = gpfOpen("libggi","%p",
 *		"jpg", "ftp://ftp.picture-collection.org/pub/image.jpg",
 *		vis);
 */

gpf_handle_t gpfOpen(char *input, char *inputargf,
		     char *output, char *outputargf, ...);

int gpfOpenInput(gpf_handle_t *handle, char *input, char *argf, ...);
int gpfOpenOutput(gpf_handle_t *handle, char *output, char *argf, ...);


/* Close a given stream, flush buffers and free ressources.
 */
int gpfClose (gpf_handle_t handle);

int gpfCloseInput(gpf_handle_t handle);
int gpfCloseOutput(gpf_handle_t handle);


int gpfIsOpened(gpf_handle_t handle, int type);



/* for multiimage Formats (animated gif, interlaced jpeg, video, ...)
 */
int gpfSelectImage(gpf_handle_t handle, int num_image);
int gpfGetSelectedImage(gpf_handle_t handle, int *num_image);
int gpfGetNumImages(gpf_handle_t handle, int *num_images);


/* get the most important image data
 */
int gpfGetFileInfo(gpf_handle_t handle, struct gpf_fileinfo_t **info);



/* Flag handling. You can only change flags, when data-transfer
 * is not started.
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

int gpfDoNextStreamDataBlock(gpf_handle_t handle, gpfIndicatorCallback cbI);

int gpfIsStopped(gpf_handle_t handle);
int gpfIsEOF(gpf_handle_t handle);


#endif	/* _GPF_H */
