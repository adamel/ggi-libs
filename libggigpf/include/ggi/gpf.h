/*
******************************************************************************

   LibGPF API header file

   Copyright (C) 2000 Christoph Egger	[Christoph_Egger@t-online.de]
   Copyright (C) 2000 Andreas Beck	[becka@ggi-project.org]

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


#if 0


/* Startup/Shutdown:
 */

int gpfInit(void);
int gpfExit(void);
int gpfPanic(const char *format,...);

/* Opening and Closing picture sources
 */

typedef struct gpf_handle_t {
	FILE *f;
} gpf_handle_t;


gpf_handle_t gpfOpen(const char *URL, const char *driverandoptions, ...);

/* This really is:
    gpf_handle_t gpfOpen(const char *URL, const char *driverandoptions,
             void *URLoptions,void *driveroptions);
    The void * allows to give arbitrarily complex stuff to both the
    URL decoding and loading driver and the fileformat driver. */

/* These are wrappers to conveniently access some common cases */
gpf_handle_t gpfOpenTcpStream(const char *socket,
			const char *driverandoptions, ...);
gph_handle_t gpfOpenCallback(void *cb, const char *driverandoptions, ...);

/* Open a file of a given type (NULL in driverandoptions for autoselect).
 */


gpfClose (gpf_handle_t handle);

/* Close a given stream, flush buffers and free ressources.
 */

int gpfSelectImage(gpf_handle_t handle,int imagenumber);

/* for multiimage Formats
*/

#define GPF_MAXNUMBITS	128

typedef struct gpf_pixelformat_t {
	char channel;	/* r,g,b,a, y,u,v, C,M,Y,K... */
	char bitnumber;	/* bit # of channel */
};

typedef struct {
	int width,height;

	/* We can probably borrow from DirectBuffer here */
	gpf_pixelformat_t pixelformat[GPF_MAXNUMBITS];
} gpf_imageinfo_t;

int gpfGetImageInfo(gpf_handle_t handle,gpf_imageinfo_t *info);

/* get the most important image data */


/* high-level stuff */

typedef void (*gpfIndicatorCallback)(int current, int total);

typedef int (*gpfReadCallback)(int x,int y, int width,int height, void *data, int pixelwidth);
typedef int (*gpfWriteCallback)(int x,int y, int width,int height, void *data, int pixelwidth);

gpfRead(gpf_handle_t handle,gpfReadCallback cbR, gpfIndicatorCallback cbI);

/* Try to read the selected image. the callback will be used like you
 * would use write() and PutBox(); I.e. you call it with the rectangle you
 * have data for and it returns the number of pixels it processed. This
 * gives a small complication, if it doesn't accept whole lines, but that
 * can be taken care of by a single glue function that handles the case by
 * trying to first send the rest of incomplete lines.
 *
 * The reader-libs should use reasonably sized buffers, like one line for
 * simple format, or 8 lines for JPG. Don't know yet what to do about
 * interlaced or progressive formats.
 *
 * If the cbI callback function is not NULL, it will be called 100 times
 * during the reading, allowing you to display a progress indicator.
 */

gpfWrite(gpf_handle_t handle, gpfWriteCallback cbW, gpfIndicatorCallback cbI);

/* Similar to gpfRead.
 */

#endif


#endif	/* _GPF_H */
