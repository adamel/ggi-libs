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

	GPF_PIPE_DF_COLOR_MASK		= 0x0000FFFF,

	/* rgba types */
	GPF_PIPE_DF_RGBA		= 0x00000001,
	GPF_PIPE_DF_YUV			= 0x00000002,
	GPF_PIPE_DF_YIQ			= 0x00000003,
	GPF_PIPE_DF_YCbCr		= 0x00000004,

	/* special things */
	GPF_PIPE_DF_GREYSCALE		= 0x00001000,
	GPF_PIPE_DF_RAW			= 0x00002000,


	/* sound data */

	/* means data contains non-graphic stuff like sound,
	 * which is the case on videos, for example
	 */
	GPF_PIPE_DF_SOUND_MASK		= 0x00FF0000,

	/* audio only formats */
	GPF_PIPE_DF_SOUND_WAV		= 0x00110000,
	GPF_PIPE_DF_SOUND_MP3		= 0x00120000,

	/* video only formats */
	GPF_PIPE_DF_SOUND_FLI		= 0x00210000,
	GPF_PIPE_DF_SOUND_FLC		= 0x00220000,

	/* video with sound */
	GPF_PIPE_DF_SOUND_AVI		= 0x00410000,
	GPF_PIPE_DF_SOUND_QUICKTIME	= 0x00420000,
	GPF_PIPE_DF_SOUND_MPEG1		= 0x00430000,
	GPF_PIPE_DF_SOUND_MPEG2		= 0x00440000,
	GPF_PIPE_DF_SOUND_MPEG4		= 0x00450000,


	/* pipe communication bits */
	GPF_PIPE_DF_COMM_MASK		= 0xFF000000,
	GPF_PIPE_DF_NOTHING		= 0x01000000,
	GPF_PIPE_DF_GIVEMEINFORMATION	= 0x02000000,
	GPF_PIPE_DF_NOMOREALTERNATIVES	= 0x04000000,
	GPF_PIPE_DF_UNKNOWN		= 0x80000000,
};



/* convenient macros
 */


#define GPF_MAXPARAM_LEN       512

#define LIBGPF_PF_TYPE(pf)		((pf)->type)
#define LIBGPF_PF_RGBA(pf)		LIBGPF_PF_TYPE(pf).rgba
#define LIBGPF_PF_YUV(pf)		LIBGPF_PF_TYPE(pf).yuv
#define LIBGPF_PF_YIQ(pf)		LIBGPF_PF_TYPE(pf).yiq
#define LIBGPF_PF_YCBCR(pf)		LIBGPF_PF_TYPE(pf).ycbcr



/* handle macros */

/* properties */
#define LIBGPF_PROPS(hnd)		((hnd)->props)
#define LIBGPF_RATIO(hnd)		(LIBGPF_PROPS(hnd).speed_memory_ratio)
#define LIBGPF_RATE(hnd)		(LIBGPF_PROPS(hnd).transfer_rate)

/* dltype flags */
#define LIBGPF_FLAGS(hnd)		(LIBGPF_PROPS(hnd).flags)

/* pipe macros */
#define LIBGPF_PIPE_PRIVATE(pipe)	((pipe)->pipepriv)
#define LIBGPF_PIPE_DLHANDLE(pipe)	((pipe)->dlhandle)

/* proto macros */
#define LIBGPF_PROTO_PRIVATE(io)	(LIBGPF_PIPE_PRIVATE((io)->opproto->pipe))
#define LIBGPF_PROTO_DLHANDLE(io)	(LIBGPF_PIPE_DLHANDLE((io)->opproto->pipe))

/* io macros */
#define LIBGPF_IO_PRIVATE(io)		(LIBGPF_PIPE_PRIVATE((io)->pipe))
#define LIBGPF_IO_DLHANDLE(io)		(LIBGPF_PIPE_DLHANDLE((io)->pipe))


#endif	/* _GPF_INTERNAL_TYPES_H */
