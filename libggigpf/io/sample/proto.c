/*
 ******************************************************************************

 LIBGPF: <sample> io target functions (read/write)

 Copyright (C) 2002 <Author>	[<you@there.com>]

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

#include "<sample>_gpf.h"


static int GPF_proto_open(struct gpf_handle_opio_t *opio,
			int flags)
{
	int rc = GGI_OK;
	struct <sample>gpf_priv *priv;

	GPFDPRINT_PROTO("%s:%s:%i: called\n", DEBUG_INFO);
	priv = <sample>_PRIV(opio);

#warning Open your physical device/data stream here

	return rc;
}	/* GPF_proto_open */


static int GPF_proto_close(struct gpf_handle_opio_t *opio)
{
	struct <sample>gpf_priv *priv;

	GPFDPRINT_PROTO("%s:%s:%i: called\n", DEBUG_INFO);
	priv = <sample>_PRIV(opio);

#warning Close your physical device/data stream here

	return GGI_OK;
}	/* GPF_proto_close */



static ssize_t GPF_proto_read(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	int rc = GGI_OK;
	struct <sample>gpf_priv *priv;

	GPFDPRINT_PROTO("%s:%s:%i: called\n", DEBUG_INFO);
	priv = <sample>_PRIV(opio);

#warning Read the data from the stream here

	/* This is the right place to perform hw-accelerated
	 * conversion, btw
	 */

	return rc;
}	/* GPF_proto_read */


static ssize_t GPF_proto_read_str(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{

#warning Read a string a fall back to opio->opproto->read

#if 0
	return opio->opproto->read(opio, buf, size);
#endif
}	/* GPF_proto_read_str */



static ssize_t GPF_proto_write(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
	int rc = GGI_OK;
	struct <sample>gpf_priv *priv;

	GPFDPRINT_PROTO("%s:%s:%i: called\n", DEBUG_INFO);
	priv = <sample>_PRIV(opio);

#warning Write the data to the stream here

	/* This is the right place to perform hw-accelerated
	 * conversion, btw
	 */

	return rc;
}	/* GPF_proto_write */


static ssize_t GPF_proto_write_str(struct gpf_handle_opio_t *opio,
			void *buf, size_t size)
{
#warning Read a string a fall back to opio->opproto->write

#if 0
	return opio->opproto->write(opio, buf, size);
#endif
}	/* GPF_proto_write_str */



static off_t GPF_proto_lseek(struct gpf_handle_opio_t *opio,
			off_t offset, int whence)
{
	off_t rc;
	struct <sample>gpf_priv *priv;

	GPFDPRINT_PROTO("%s:%s:%i: called\n", DEBUG_INFO);
	priv = <sample>_PRIV(opio);

	LIBGPF_IO_UNMARK_EOS(io);

#warning Finish..

	switch (opio->type) {
	case GPF_DLTYPE_INPUT:
		switch (whence) {
		case SEEK_SET:
			/* Put in your stuff here
			 */
			break;

		case SEEK_CUR:
			/* Put in your stuff here
			 */
			break;

		case SEEK_END:
			rc = -1;
			break;
		}	/* switch */
		break;

	case GPF_DLTYPE_OUTPUT:
		switch (whence) {
		case SEEK_SET:
			/* Put in your stuff here
			 */
			break;

		case SEEK_CUR:
			/* Put in your stuff here
			 */
			break;

		case SEEK_END:
			rc = -1;
			break;
		}	/* switch */
		break;

	default:
		rc = -1;
		break;
	}	/* switch */

	return rc;
}	/* GPF_proto_lseek */


static int GPF_proto_flush(struct gpf_handle_opio_t *opio)
{
	int rc;
	struct <sample>gpf_priv *priv;

	GPFDPRINT_PROTO("%s:%s:%i: called\n", DEBUG_INFO);
	priv = <sample>_PRIV(opio);

#warning Flush your data here...

	return rc;
}	/* GPF_proto_flush */



static int GPF_proto_eos(struct gpf_handle_opio_t *opio)
{
	GPFDPRINT_TARGET("%s:%s:%i: is_eos (%i)\n",
			DEBUG_INFO, opio->opproto->is_eos);

	return LIBGPF_IO_IS_EOS(opio);
}	/* GPF_proto_eos */




int GPF_<sample>_doio(struct gpf_handle_opio_t *opio,
		const char *args, va_list ap)
{
	GPFDPRINT_TARGET("%s:%s:%i: called\n", DEBUG_INFO);

#warning You can read arguments given to the protocol here

	opio->opproto->open = GPF_proto_open;
	opio->opproto->close = GPF_proto_close;

	opio->opproto->read = GPF_proto_read;
	opio->opproto->read_str = GPF_proto_read_str;
	opio->opproto->write = GPF_proto_write;
	opio->opproto->write_str = GPF_proto_write_str;

	opio->opproto->lseek = GPF_proto_lseek;
	opio->opproto->flush = GPF_proto_flush;
	opio->opproto->eos = GPF_proto_eos;

	return GGI_OK;
}	/* GPF_<sample>_doio */
