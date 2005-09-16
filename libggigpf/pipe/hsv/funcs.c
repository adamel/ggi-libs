/*
 ******************************************************************************

 LIBGPF: hsv io pipe functions

 Copyright (C) 2003 Vincent Cruz	[vcruz@free.fr]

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

#include "hsv_gpf.h"


ssize_t GPF_HSV_transfernextstreamblock(gpf_handle_t handle,
					struct gpf_handle_pipeline_t *hnd_pipeline,
					struct gpf_pipeline_item_t *pipeitem,
					struct timeval *transfered_timestamps)
{
	ssize_t transfer_size;
	size_t frame_size;
	struct gpf_pipeline_t *pipeline;
	struct hsvgpf_priv *priv;
	size_t data_size;
	ssize_t write_size;
	ssize_t rc;


	LIB_ASSERT(handle != NULL, "handle == NULL\n");
	LIB_ASSERT(hnd_pipeline != NULL, "hnd_pipeline == NULL\n");
	LIB_ASSERT(pipeitem != NULL, "pipeitem == NULL\n");

	pipeline = hnd_pipeline->pipeline;

 	DPRINT_LIBS("%s:%s:%i: called\n", DEBUG_INFO);
	DPRINT_TRANSFER("pipe-hsv: transfer next chunk\n");
	priv = HSV_PRIV(pipeitem);


	LIB_ASSERT(pipeitem->prev != NULL, "pipeitem->prev == NULL\n");

	/* convert timeval to bytes to transfer */
	frame_size = pipeitem->width * pipeitem->height * PF_ByPP(priv->pf_input.size);
	transfer_size = _gpf_gettransfersize(frame_size, transfered_timestamps);

        GET_PIPE_TRANSFERSIZE(hnd_pipeline, pipeitem, transfer_size);
        LIMIT_TRANSFERSIZE(pipeitem, (size_t)transfer_size);

	pipeitem->width = pipeitem->prev->width;
	pipeitem->height = pipeitem->prev->height;


	/* the amount of memory, that we have to transfer */
	data_size = PIPE_READBUFSIZE(pipeitem);
	LIB_ASSERT(data_size > 0, "data_size == 0\n");

	/* The size to make the conversion possible */
	REALLOC_BUFCONVSIZE(pipeitem, sizeof(ggi_color));

	write_size = pipeitem->width * pipeitem->height * sizeof(ggi_float[3]);

	LIB_ASSERT(PIPE_READBUFSIZE(pipeitem) >= priv->input_data_size,
		"PIPE_READBUFSIZE(pipeitem) < priv->input_data_size\n");

	if ((PF_ByPP(priv->pf_input.size) == PF_ByPP(priv->pf_output.size))
	  || (PF_ByPP(priv->pf_input.size) == sizeof(ggi_color)))
	{
		write_size = transfer_size;
	} else {
		write_size = transfer_size * PF_ByPP(priv->pf_output.size)
					/ PF_ByPP(priv->pf_input.size);
	}	/* if */

	rc = _gpf_realloc_writebuf(pipeitem, (size_t)write_size);
	if (rc != GGI_OK) {
		goto err0;
	}	/* if */

	DPRINT_TRANSFER("pipe-hsv: input/output buf-size (%i, %i), "
			"priv->io_data_size (%lu, %lu), transfer_size (%li)\n",
			PIPE_READBUFSIZE(pipeitem),PIPE_WRITEBUFSIZE(pipeitem),
			priv->input_data_size, priv->output_data_size,
			transfer_size);


	/* Change this to your own declarations in hsv_gpf.h */
	rc = priv->doconversion(pipeline, pipeitem, write_size);

	if (rc < 0) {
		DPRINT("%s:%s:%i: error after conversion - rc: %i\n",
			DEBUG_INFO, rc);
		goto err1;
	}	/* if */

	LIB_ASSERT(pipeitem->writebytes == (unsigned)rc,
		"pipeitem->writebytes != rc\n");
	if (rc > 0) {
		/* Proceed to next pipeitem */
		hnd_pipeline->pipe_index = hnd_pipeline->pipe_index->next;
	}	/* if */
	if (rc == 0) {
		/* Get more data from input */
		hnd_pipeline->pipe_index = hnd_pipeline->pipe_index->prev;
	}	/* if */

	return rc;

err1:
	_gpf_free_writebuf(pipeitem);
err0:
	free(pipeitem->buf_conv);
	pipeitem->buf_conv = NULL;
	pipeitem->buf_conv_size = 0;
	return rc;
}	/* GPF_HSV_transfernextstreamnextblock */



int GPF_HSV_getformat(struct gpf_pipeline_item_t *pipeitem,
		      struct gpf_pipeline_item_t *from_pipe,
		      int chain)
{
	struct hsvgpf_priv *priv;

	priv = HSV_PRIV(pipeitem);


	/* In the pipe.c file, you set up the format descriptions, this
	 * pipe can handle.
	 * Which case you should use depends if/where you use the
	 * GPF_PIPE_DF_ALLVARIANTS flag.
	 */


	/* Case 1: 
	 * 
	 * Use this, when you use the flag for _both_ input and output.
	 * 
	 * If you use the flag for input _or_ output then remove the
	 * unused part. When you only use the flag for input, then you have
	 * to remove the output part and vice versa.
	 */

	switch (chain) {
	case INFOLIST_INPUT:
		DPRINT_LIBS("%s:%s:%i: get the format description for the output\n",
				DEBUG_INFO);

		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT) == NULL,
			"PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT) already initialized?\n");
		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT) != NULL,
			"PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT) == NULL\n");

		memcpy(&priv->pf_output,
			&(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT)->pf),
			sizeof(struct gpf_pixelformat_t));

		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT)->memory_usage > 0,
			"PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT)->memory_usage == 0\n");
		priv->output_data_size =
			PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT)->memory_usage;
		return GGI_OK;

	case INFOLIST_OUTPUT:
		DPRINT_LIBS("%s:%s:%i: get the format description for the input\n",
				DEBUG_INFO);

		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT) != NULL,
			"PIPELINEITEM_STRMARK(from_pipe, INFOLST_INPUT) == NULL\n");
		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT) == NULL,
			"PIPELINEITEM_STRMARK(from_pipe, INFOLIST_OUTPUT) already initialized?\n");

		memcpy(&priv->pf_input,
			&(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT)->pf),
			sizeof(struct gpf_pixelformat_t));

		LIB_ASSERT(PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT)->memory_usage > 0,
			"PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT)->memory_usage == 0\n");
		priv->input_data_size =
			PIPELINEITEM_STRMARK(from_pipe, INFOLIST_INPUT)->memory_usage;
		return GGI_OK;

	}	/* switch */

	return GGI_ENODEVICE;



	/* Case 2:
	 *
	 * Do nothing here, if you don't use the flag at all and
	 * return success (GGI_OK).
	 */

	return GGI_OK;
}	/* GPF_HSV_getformat */

