/*
 ******************************************************************************

 LIBGPF: DataManager (DataProducer and DataConsumer)

 Copyright (C) 2002 Cruz Vincent	[vcruz@etudiant.univ-mlv.fr]
 Copyright (C) 2002 Christoph Egger	[Christoph_Egger@t-online.de]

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
#include <ggi/internal/gpf_pipe.h>
#include <ggi/internal/gpf_internal.h>
#include <ggi/internal/gpf_debug.h>
#include <ggi/internal/gpf_helpers.h>
#include <ggi/internal/gpf_datamgr.h>

#include <stdlib.h>
#include <string.h>



size_t gpfDataProducerInitializer(struct gpf_handle_pipeline_t *hnd_pipeline,
				struct gpf_pipeline_item_t *pipe,
				size_t frame_size,
				struct timeval* transfered_timestamps,
				enum gpf_pipeline_item_type_t type)
{
	size_t transfer_size = 0;

	switch (type) {
	case GPF_PIPE_INPUT:

		/* input target */
		LIB_ASSERT(pipe->buf_conv == NULL);
		LIB_ASSERT(pipe->buf_conv_size == 0);
		pipe->buf_conv = PIPE_READBUF(pipe);
		pipe->buf_conv_size = PIPE_READBUFSIZE(pipe);

		/* convert timeval to bytes to transfer */
		transfer_size = _gpf_gettransfersize(frame_size,
						transfered_timestamps);
		LIMIT_TRANSFERSIZE;
		break;

	case GPF_PIPE_OUTPUT:
		/* output target */

		/* convert timeval to bytes to transfer */
		transfer_size = _gpf_gettransfersize(frame_size,
						transfered_timestamps);
		GET_TARGET_TRANSFERSIZE;
		LIMIT_TRANSFERSIZE;
		REALLOC_BUFCONVSIZE(transfer_size);

		GPFDPRINT_TRANSFER("gpfProduceData (output): try to transfer %i bytes, %i bytes are cached\n",
			transfer_size, PIPE_READCACHESIZE(pipe));
		GPFDPRINT_TRANSFER("gpfProduceData (output): %i bytes in read buffer (minus cached bytes)\n",
			PIPE_WRITEBUFPOS(pipe->prev));

		FIXME("%s:%s:%i: When interframe delay not exceeded,"
			" then give control back to application here\n",
			DEBUG_INFO);

		PIPE_READBUFPOS(pipe) = 0;
		break;
	}	/* switch */
  
	return transfer_size;
}	/* gpfDataProducerInitializer */


size_t gpfDataProducer(struct gpf_handle_pipeline_t *hnd_pipeline,
				struct gpf_pipeline_item_t *pipe)
{
	return 0;
}	/* gpfDataProducer */




size_t gpfDataConsumerInitializer(struct gpf_handle_pipeline_t *hnd_pipeline,
				struct gpf_pipeline_item_t *pipe, 
				size_t wrote_bytes,
				enum gpf_pipeline_item_type_t type)
{
	size_t ret = 0;
  
	switch (type) {
	case GPF_PIPE_INPUT :
		/* input target */
		ret = pipe->writebytes = wrote_bytes;

		GPFDPRINT_TRANSFER("gpfConsumeData (input): %i bytes finally written, %i bytes to cache\n",
			pipe->writebytes, pipe->readbytes - pipe->writebytes);
    
		if (pipe->readbytes > pipe->writebytes) {
			PIPE_READCACHEDATA(pipe, pipe->readbytes - pipe->writebytes);
		}	/* if */
		PIPE_READBUFPOS(pipe) = 0;
    
		hnd_pipeline->pipe_index = hnd_pipeline->pipe_index->next;
		break;
    
	case GPF_PIPE_OUTPUT:
		/* output target */
		ret = pipe->writebytes;

		GPFDPRINT_TRANSFER("gpfConsumeData (output): %i bytes transfered, %i bytes must be cached\n",
			pipe->writebytes, PIPE_WRITEBUFPOS(pipe->prev) - pipe->writebytes);
    
		if (PIPE_WRITEBUFPOS(pipe->prev) < pipe->writebytes) {
			PIPE_READCACHEDATA(pipe, pipe->writebytes -
					PIPE_WRITEBUFPOS(pipe->prev) +
					PIPE_READCACHESIZE(pipe));
		} else {
			PIPE_READCACHEDATA(pipe,
					PIPE_WRITEBUFPOS(pipe->prev) -
					pipe->writebytes);
		}	/* if */

		if (PIPE_WRITEBUFPOS(pipe->prev) <= pipe->writebytes) {
			hnd_pipeline->pipe_index = hnd_pipeline->pipe_index->prev;
			pipe->readbytes = pipe->writebytes = 0;
		}	/* if */

		GPFDPRINT_TRANSFER("gpfConsumeData (output): %i bytes cached\n",
			PIPE_READCACHESIZE(pipe));
		break;
	}	/* switch */

	return ret;
}	/* gpfDataConsumerInitializer */


size_t gpfDataConsumer(struct gpf_handle_pipeline_t *hnd_pipeline,
				struct gpf_pipeline_item_t *pipe)
{
	return 0;
}	/* gpfDataConsumer */
