/*
******************************************************************************

   LibGPF lowlevel API header file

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

#ifndef _GPF_LOW_LEVEL_H
#define _GPF_LOW_LEVEL_H

#include <stdlib.h>	/* need "size_t" */
#include <gpf/gpf.h>


int gpfStartReadImage(gpf_handle_t handle);

/* start to read the image. Returns 0 on success, otherwise the
 * returnvalue is < 0.
 */

int gpfReadNextTile(gpf_handle_t handle, void *buf,
			size_t bufsize, gpfReadCallback cbR);

/* read the next tile of the image into "buf". If the cbR callback
 * function is not NULL, it will be called "count" times. The read data is
 * stored in "buf".
 */

int gpfReadStop(gpf_handle_t handle);

/* stop to read and frees the buffers
 */


int gpfStartWriteImage(gpf_handle_t handle)

/* start to write the image. Returns 0 on success, otherwise the
 * returnvalue is < 0.
 */

int gpfWriteNextTile(gpf_handle_t handle, void *buf, size_t bufsize, gpfWriteCallback cbW);

/* write the next tile of the image from "buf". If the cbW callback
 * function is not NULL, it will be called "count" times. The data from
 * "buf" will be written.
 */

int gpfWriteStop(gpf_handle_t handle);

/* stop to write and frees the buffers
 */


#endif	/* _GPF_LOW_LEVEL_H */
