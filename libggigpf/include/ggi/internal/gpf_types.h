/*
 ******************************************************************************

 LIBGPF: library flags and macros

 Copyright (C) 2001 Christoph Egger	[Christoph_Egger@t-online.de]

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

#ifndef _GPF_INTERNAL_TYPES_H
#define _GPF_INTERNAL_TYPES_H


#include <ggi/internal/gpf.h>


/* flags
 */

/* flags to determine a probably working
 * buffer address
 */
enum gpf_pipe_buf_t {

	/* buffer address is ok */
	GPF_PIPE_BUFADDR_OK		= 0x00000000,

	/* wanna have external bufaddress */
	GPF_PIPE_BUFADDR_EXTERN		= 0x00000001,

	/* alignment is not correct */
	GPF_PIPE_BUFADDR_ALIGN		= 0x00000002,

	/* expect 2 byte alignment */
	GPF_PIPE_BUFADDR_ALIGN_2	= 0x00000004,

	/* expect 4 byte alignment */
	GPF_PIPE_BUFADDR_ALIGN_4	= 0x00000008,

	/* expect 8 byte alignment */
	GPF_PIPE_BUFADDR_ALIGN_8	= 0x00000010,

	/* bufsize too small */
	GPF_PIPE_BUFSIZE_TOOSMALL	= 0x00000020,

	/* bufsize too big */
	GPF_PIPE_BUFSIZE_TOOBIG		= 0x00000040,

	/* busize may be smaller */
	GPF_PIPE_BUFSIZE_MAYSMALLER	= 0x00000080,

	/* bufsize may be bigger */
	GPF_PIPE_BUFSIZE_MAYBIGGER	= 0x00000100,
};


/* flags for communication between
 * pipe and targets sublibs
 */
enum gpf_pipe_dataformats_t {


	/* rgba types */
	GPF_PIPE_DF_RGBA_MASK		= 0x00010FFF,
	GPF_PIPE_DF_RGB_332		= 0x00010011,
	GPF_PIPE_DF_RGB_332_GRAY	= 0x00010012,
	GPF_PIPE_DF_RGB_555		= 0x00010013,
	GPF_PIPE_DF_RGB_565		= 0x00010014,
	GPF_PIPE_DF_RGB_888		= 0x00010015,
	GPF_PIPE_DF_RGBA_8888		= 0x00010016,
	GPF_PIPE_DF_RGBA_AAA2		= 0x00010017,
	GPF_PIPE_DF_RGB_FFF		= 0x00010018,
	GPF_PIPE_DF_RGBA_FFFF		= 0x00010019,

	/* bgr types */
	GPF_PIPE_DF_BGRA_MASK		= 0x00020FFF,
	GPF_PIPE_DF_BGR_233		= 0x00020021,
	GPF_PIPE_DF_BGR_233_GRAY	= 0x00020022,
	GPF_PIPE_DF_BGR_555		= 0x00020023,
	GPF_PIPE_DF_BGR_565		= 0x00020024,
	GPF_PIPE_DF_BGR_888		= 0x00020025,
	GPF_PIPE_DF_BGRA_8888		= 0x00020026,
	GPF_PIPE_DF_BGR_FFF		= 0x00020027,
	GPF_PIPE_DF_BGRA_FFFF		= 0x00020028,

	/* yuv types */
	GPF_PIPE_DF_YUV_MASK		= 0x00040FFF,
	GPF_PIPE_DF_YUV_421		= 0x00040041,
	GPF_PIPE_DF_YUV_422		= 0x00040042,
	GPF_PIPE_DF_YUV_444		= 0x00040043,

	/* yuv variants */
	GPF_PIPE_DF_YUV_YUV		= 0x00040140,
	GPF_PIPE_DF_YUV_VYUY		= 0x00040140,
	GPF_PIPE_DF_YUV_UYVY		= 0x00040140,


	/* sound stuff */



	/* additional stuff */

	/* means data contains non-graphic stuff like sound,
	 * which is the case on videos, for example
	 */	
	GPF_PIPE_DF_SOUND_MASK		= 0x0008FFFF,

	/* audio only formats */
	GPF_PIPE_DF_SOUND_WAV		= 0x00080011,
	GPF_PIPE_DF_SOUND_MP3		= 0x00080012,

	/* video only formats */
	GPF_PIPE_DF_SOUND_FLI		= 0x00080021,
	GPF_PIPE_DF_SOUND_FLC		= 0x00080022,

	/* video with sound */
	GPF_PIPE_DF_SOUND_AVI		= 0x00080041,
	GPF_PIPE_DF_SOUND_QUICKTIME	= 0x00080042,
	GPF_PIPE_DF_SOUND_MPEG1		= 0x00080043,
	GPF_PIPE_DF_SOUND_MPEG2		= 0x00080044,
	GPF_PIPE_DF_SOUND_MPEG4		= 0x00080045,


	/* special things */
	GPF_PIPE_DF_PALETTIZED		= 0x00001000,
	GPF_PIPE_DF_GGIVIS		= 0x00002000,
	GPF_PIPE_DF_RAW			= 0x00004000,


	/* pipe communication bits */
	GPF_PIPE_DF_NOTHING		= 0x01000000,
	GPF_PIPE_DF_GIVEMEINFORMATION	= 0x02000000,
	GPF_PIPE_DF_NOMOREALTERNATIVES	= 0x04000000,
	GPF_PIPE_DF_UNKNOWN		= 0x80000000,
};



/* convenient macros
 */


#define GPF_MAXPARAM_LEN       512


/* handle macros */

/* dltype flags */
#define LIBGPF_FLAGS(hnd)		((hnd)->flags)

/* io macros */
#define LIBGPF_IO_PRIVATE(opio)		((opio)->iopriv)
#define LIBGPF_IO_DLHANDLE(opio)	((opio)->dlhandle)

/* proto macros */
#define LIBGPF_PROTO_PRIVATE(opio)	((opio)->opproto->protopriv)
#define LIBGPF_PROTO_DLHANDLE(opio)	((opio)->opproto->dlhandle)

/* pipe macros */
#define LIBGPF_PIPE_PRIVATE(hnd)	((hnd)->pipe->pipepriv)
#define LIBGPF_PIPE_DLHANDLE(hnd)	((hnd)->pipe->dlhandle)


#endif	/* _GPF_INTERNAL_TYPES_H */
