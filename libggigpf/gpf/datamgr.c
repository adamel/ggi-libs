/*
 ******************************************************************************

 LIBGPF: DataManager (DataProducer and DataConsumer)

 Copyright (C) 2003 Cruz Vincent	[vcruz@etudiant.univ-mlv.fr]
 Copyright (C) 2002-2003 Christoph Egger	[Christoph_Egger@t-online.de]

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

#include <stdlib.h>
#include <string.h>

#include "config.h"
#include <ggi/internal/gpf.h>
#include <ggi/internal/gpf_pipe.h>
#include <ggi/internal/gpf_internal.h>
#include <ggi/internal/gpf_debug.h>
#include <ggi/internal/gpf_helpers.h>
#include <ggi/internal/gpf_datamgr.h>


ssize_t gpfDataMgrPipeSetup(struct gpf_handle_pipeline_t *hnd_pipeline,
				struct gpf_pipeline_item_t *pipeitem,
				size_t frame_size,
				struct timeval* transfered_timestamps,
				enum gpf_pipeline_item_type_t type)
{
	ssize_t transfer_size = 0;

	switch (type) {
	case GPF_PIPE_INPUT:

		/* input target */
		LIB_ASSERT(pipeitem->buf_conv == NULL, "buf_conv != NULL\n");
		LIB_ASSERT(pipeitem->buf_conv_size == 0, "buf_conv_size != 0\n");
		pipeitem->buf_conv = PIPE_READBUF(pipeitem);
		pipeitem->buf_conv_size = PIPE_READBUFSIZE(pipeitem);

		/* convert timeval to bytes to transfer */
		transfer_size = _gpf_gettransfersize(frame_size,
						transfered_timestamps);
		LIMIT_TRANSFERSIZE(pipeitem, (size_t)transfer_size);
		break;

	case GPF_PIPE_OUTPUT:
		/* output target */

		/* convert timeval to bytes to transfer */
		transfer_size = _gpf_gettransfersize(frame_size,
						transfered_timestamps);
		GET_TARGET_TRANSFERSIZE(hnd_pipeline, pipeitem, (size_t)transfer_size);
		LIMIT_TRANSFERSIZE(pipeitem, (size_t)transfer_size);
		REALLOC_BUFCONVSIZE(pipeitem, (size_t)transfer_size);

		DPRINT_TRANSFER("gpfDataMgrPipeSetup (output): try to transfer %i bytes, %i bytes are cached\n",
			transfer_size, PIPE_READCACHESIZE(pipeitem));
		DPRINT_TRANSFER("gpfDataMgrPipeSetup (output): %i bytes in read buffer (minus cached bytes)\n",
			PIPE_WRITEBUFPOS(pipeitem->prev));

		/* XXX: When interframe delay not exceeds, then give control back to application here */
#if 0
		FIXME("%s:%s:%i: When interframe delay not exceeds,"
			" then give control back to application here\n",
			DEBUG_INFO);
#endif

		PIPE_READBUFPOS(pipeitem) = 0;
		break;
	}	/* switch */
  
	return transfer_size;
}	/* gpfDataMgrPipeSetup */


ssize_t gpfDataMgrPipeFinish(struct gpf_handle_pipeline_t *hnd_pipeline,
				struct gpf_pipeline_item_t *pipeitem, 
				ssize_t wrote_bytes,
				enum gpf_pipeline_item_type_t type)
{
	ssize_t ret = 0;
  
	switch (type) {
	case GPF_PIPE_INPUT :
		/* input target */
		ret = pipeitem->writebytes = wrote_bytes;

		DPRINT_TRANSFER("gpfDataMgrPipeFinish (input): %i bytes finally written, %i bytes to cache\n",
			pipeitem->writebytes, pipeitem->readbytes - pipeitem->writebytes);
    
		if (pipeitem->readbytes > pipeitem->writebytes) {
			PIPE_READCACHEDATA(pipeitem, pipeitem->readbytes - pipeitem->writebytes);
		}	/* if */
		PIPE_READBUFPOS(pipeitem) = 0;
    
		hnd_pipeline->pipe_index = hnd_pipeline->pipe_index->next;
		break;
    
	case GPF_PIPE_OUTPUT:
		/* output target */
		ret = pipeitem->writebytes;

		DPRINT_TRANSFER("gpfDataMgrPipeFinish (output): %i bytes transfered, %i bytes must be cached\n",
			pipeitem->writebytes, PIPE_WRITEBUFPOS(pipeitem->prev) - pipeitem->writebytes);
    
		if (PIPE_WRITEBUFPOS(pipeitem->prev) < pipeitem->writebytes) {
			PIPE_READCACHEDATA(pipeitem, pipeitem->writebytes -
					PIPE_WRITEBUFPOS(pipeitem->prev) +
					PIPE_READCACHESIZE(pipeitem));
		} else {
			PIPE_READCACHEDATA(pipeitem,
					PIPE_WRITEBUFPOS(pipeitem->prev) -
					pipeitem->writebytes);
		}	/* if */

		if (PIPE_WRITEBUFPOS(pipeitem->prev) <= pipeitem->writebytes) {
			hnd_pipeline->pipe_index = hnd_pipeline->pipe_index->prev;
			pipeitem->readbytes = pipeitem->writebytes = 0;
		}	/* if */

		DPRINT_TRANSFER("gpfDataMgrPipeFinish (output): %i bytes cached\n",
			PIPE_READCACHESIZE(pipeitem));
		break;
	}	/* switch */

	return ret;
}	/* gpfDataMgrPipeFinish */




ssize_t gpfDataMgrProducer(struct gpf_handle_pipeline_t *hnd_pipeline,
			struct gpf_pipeline_item_t *pipeitem,
			ssize_t transfer_size, ssize_t transfer_maxsize,
			enum gpf_pipeline_item_type_t type)
{
	ssize_t rc = 0;
	struct gpf_handle_opio_t *opio = NULL;
	struct gpf_pipeline_t *pipeline = NULL;

	pipeline = hnd_pipeline->pipeline;

	switch (type) {
	case GPF_PIPE_INPUT: 
		opio = hnd_pipeline->opio_input;
		DPRINT_TRANSFER("gpfDataMgrProducer (input): try to read %i bytes, %i bytes are cached\n",
			transfer_size - PIPE_READCACHESIZE(pipeitem), PIPE_READCACHESIZE(pipeitem));
		rc = opio->read(opio, ((char *)PIPE_READBUF(pipeitem) + PIPE_READCACHESIZE(pipeitem)),
			transfer_size - PIPE_READCACHESIZE(pipeitem));
		break;

	case GPF_PIPE_OUTPUT: 
		rc = pipeline->read(pipeitem, (size_t)transfer_size, (size_t)transfer_maxsize);
		break;

	}	/* switch */
	return rc;
}	/* gpfDataMgrProducer */


ssize_t gpfDataMgrConsumer(struct gpf_handle_pipeline_t *hnd_pipeline,
			struct gpf_pipeline_item_t *pipeitem,
			ssize_t transfer_size, ssize_t transfer_maxsize,
			enum gpf_pipeline_item_type_t type)
{
	ssize_t rc = 0;
	struct gpf_handle_opio_t *opio = NULL;
	struct gpf_pipeline_t *pipeline = NULL;

	pipeline = hnd_pipeline->pipeline;

	switch (type) {
	case GPF_PIPE_INPUT: 
		PIPE_WRITEBUFPOS(pipeitem) = PIPE_WRITECACHESIZE(pipeitem);
		DPRINT_TRANSFER("gpfDataMgrConsumer: %i bytes read, %i bytes are cached, try %i bytes to write\n",
				pipeitem->readbytes, PIPE_READCACHESIZE(pipeitem),
				pipeitem->readbytes + PIPE_READCACHESIZE(pipeitem));
		rc = pipeline->write(pipeitem,
				pipeitem->readbytes + PIPE_READCACHESIZE(pipeitem),
				PIPE_WRITEBUFSIZE(pipeitem));
		break;

	case GPF_PIPE_OUTPUT:
		opio = hnd_pipeline->opio_output;
		rc = opio->write(opio, pipeitem->buf_conv, (size_t)transfer_size);
		break;

	}	/* switch */

	return rc;
}	/* gpfDataMgrConsumer */
