/*
 ******************************************************************************

 LIBGPF: file protocol initialisation

 Copyright (C) 2001 Christoph Egger     [Christoph_Egger@t-online.de]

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

#include "file_gpf.h"
#include <ggi/internal/gpf_internal.h>

#include <string.h>


static const gg_option optlist[] =
{
	{ "location", "" },
	{ "flags", "0" },
};

#define OPT_LOCATION	0
#define OPT_FLAGS	1

#define NUM_OPTS        (sizeof(optlist)/sizeof(gg_option))


static int GPFinit(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		const char *args, va_list ap)
{
	gg_option options[NUM_OPTS];
	char str[GPF_MAXPARAM_LEN];


	GPFDPRINT_PROTO("%s:%s:%i: entered\n", DEBUG_INFO);
	fprintf(stderr, "%s:%s:%i: args (%s)\n", DEBUG_INFO, args);

	if (!args || !args[0]) {
		fprintf(stderr, "display-file: Missing filename.\n");
		return GGI_EARGREQ;
	}	/* if */

	memcpy(options, optlist, sizeof(options));
	args = ggParseOptions(args, options, NUM_OPTS);
	if (args == NULL) {
		fprintf(stderr, "proto-file: error in arguments.\n");
		return GGI_EARGINVAL;
	}	/* if */

	fprintf(stderr, "%s:%s:%i: options[OPT_LOCATION].result (%s)\n",
		DEBUG_INFO, options[OPT_LOCATION].result);

	GPFDPRINT_PROTO("%s:%s:%i: proto-file has args.\n",
		DEBUG_INFO);

	if (options[OPT_LOCATION].result) {
		GPFDPRINT_PROTO("proto-file: location=\"%s\"\n",
				options[OPT_LOCATION].result);

		_gpfParseArgs(options[OPT_LOCATION].result, &ap, &str);

		strncpy(FILE_PRIV(opio)->location, str, strlen(str) + 1);
	}	/* if */

	if (options[OPT_FLAGS].result) {
		GPFDPRINT_PROTO("proto-file: flags=\"%X\"\n",
				atoi(options[OPT_FLAGS].result));

		_gpfParseArgs(options[OPT_FLAGS].result, &ap, &str);

		FILE_PRIV(opio)->flags = atoi(str);
	}	/* if */

	fprintf(stderr, "%s:%s:%i: location (%s), flags (%X)\n",
		DEBUG_INFO, FILE_PRIV(opio)->location, FILE_PRIV(opio)->flags);

	GPFDPRINT_PROTO("%s:%s:%i: leaving\n", DEBUG_INFO);

	return GGI_OK;
}	/* GPFinit */



static int GPFopen(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		   struct gpf_dlhandle *dlh, const char *args,
		   va_list ap, uint32 *dlret)
{
	int rc;
	struct filegpf_priv *priv;


	GPFDPRINT_LIBS("GPFopen(%p, %p, %s, %p, %p) called for file sublib\n",
		hnd, dlh, args ? args : "(NULL)", ap, dlret);

	LIBGPF_PROTO_PRIVATE(opio) = malloc(sizeof(struct filegpf_priv));
	if (LIBGPF_PROTO_PRIVATE(opio) == NULL) return GGI_ENOMEM;

	priv = FILE_PRIV(opio);

	memset(priv->location, 0, GPF_MAXPARAM_LEN);
	priv->flags = 0;


	rc = GPFinit(hnd, opio, args, ap);

	if (rc == GGI_OK) {
		opio->opproto->open = GPF_FILE_open;
		opio->opproto->close = GPF_FILE_close;

		opio->opproto->read = GPF_FILE_read;
		opio->opproto->write = GPF_FILE_write;
	}	/* if */

	*dlret = (GPF_DL_OPPROTO);
	return rc;
}	/* GPFopen */


static int GPFclose(gpf_handle_t hnd, struct gpf_handle_opio_t *opio,
		    struct gpf_dlhandle *dlh)
{
	GPFDPRINT_LIBS("GPFclose(%p, %p, %p) called for file sublib\n",
			hnd, opio, dlh);


	free(LIBGPF_PROTO_PRIVATE(opio));

	LIBGPF_PROTO_PRIVATE(opio) = NULL;

	return 0;
}	/* GPFclose */


int GPFdl_file(int func, void **funcptr)
{
	switch (func) {
	case GGIFUNC_open:
		*funcptr = GPFopen;
		return 0;
	case GGIFUNC_exit:
		*funcptr = NULL;
		return 0;
	case GGIFUNC_close:
		*funcptr = GPFclose;
		return 0;
	default:
		*funcptr = NULL;
	}	/* switch */

	return GGI_ENOTFOUND;
}	/* GPFdl_file */


/* This should be included by exactly _one_ file in each sublib. */
#include <ggi/internal/ggidlinit.h>
