/*
   ******************************************************************************

   LIBGPF: initialization   

   Copyright (C) 2000-2001 Christoph Egger	[Christoph_Egger@t-online.de]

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


#include <stdio.h>
#include <string.h>
#include <stdarg.h>

#include <ggi/internal/gpf.h>
#include <ggi/internal/gpf_debug.h>
#include <ggi/gg.h> /* We use LibGG to manage config files */
#include "config.h"


/* Exported variables */
EXPORTVAR uint32	_gpfDebugState = 0;
EXPORTVAR int		_gpfDebugSync = 0;
EXPORTVAR void		*_gpf_global_lock = NULL;

/* Global variables */
void *_gpfConfigHandle = NULL;

/* Static variables 
 */
static int _gpfLibIsUp = 0;
static char _gpfconfstub[512] = GPFCONFFILE;
static char *_gpfconffile = _gpfconfstub+GPFTAGLEN;

static char gpfconfstub[512] = GPFCONFDIR;
static char *gpfconfdir	= _gpfconfstub + GPFTAGLEN;



/* Static variables */
static struct {
	void		*mutex;		/* Lock when changing.. */
	int		handles;	/* # of handles active */
	gpf_handle_t	handle;		/* Linked list of all handles */
} _gpfHandles;	/* This is for remembering handles. */


/*
 * Returns the directory where global config files are kept
 */

const char *gpfGetConfDir(void)
{
#ifdef __WIN32__
	/* On Win32 we allow overriding of the compiled in path. */
	const char *envdir = getenv("GPF_CONFDIR");
	if (envdir) return envdir;
#endif
	return gpfconfdir;
}	/* gpfGetConfDir */



/* Initialize the library
 */
int gpfInit(void)
{
	int err = 0;
	const char *str, *confdir;
	char *conffile;


	_gpfLibIsUp++;
	if (_gpfLibIsUp > 1) return 0;	/* Initialize only at first call. */

	if ((_gpfHandles.mutex = ggLockCreate()) == NULL) {
		fprintf(stderr, "LibGPF: unable to initialize core mutex.\n");
		return GGI_EUNKNOWN;
	}	/* if */

	if ((_gpf_global_lock = ggLockCreate()) == NULL) {
		fprintf(stderr,"LibGPF: unable to initialize global mutex.\n");
		ggLockDestroy(_gpfHandles.mutex);
		return GGI_EUNKNOWN;
	}	/* if */

	_gpfHandles.handles = 0;
	_gpfHandles.handle = NULL;


	str = getenv("GPF_DEBUG");
	if (str != NULL) {
		_gpfDebugState = atoi(str);
		GPFDPRINT_CORE("Debugging=%d\n", _gpfDebugState);
	}	/* if */

	str = getenv("GPF_DEBUGSYNC");
	if (str != NULL) {
		_gpfDebugSync = 1;
	}	/* if */


	confdir = gpfGetConfDir();
	conffile = malloc(strlen(confdir) + 1 + strlen(GPFCONFFILE)+1);
	if (!conffile) {
		fprintf(stderr, "LibGPF: unable to allocate memory for config filename.\n");
	} else {
		sprintf(conffile, "%s/%s", confdir, GPFCONFFILE);
		err = ggLoadConfig(conffile, &_gpfConfigHandle);
		if (err == GGI_OK) {
			free(conffile);
			return GGI_OK;
		}	/* if */

		fprintf(stderr,"LibGPF: couldn't open %s.\n", conffile);
		free(conffile);
	}	/* if */

	ggLockDestroy(_gpfHandles.mutex);
	ggLockDestroy(_gpf_global_lock);
	_gpfLibIsUp--;

	return err;
}	/* gpfInit */


/* Deinitialize the extension
 */
int gpfExit(void)
{
	GPFDPRINT_CORE("gpfExit called\n");
	if (!_gpfLibIsUp) return GGI_ENOTALLOC;

	if (_gpfLibIsUp > 1) {
		/* Exit only at last call */
		_gpfLibIsUp--;
		return _gpfLibIsUp;
	}	/* if */

	GPFDPRINT_CORE("gpfExit: really destroying.\n");
	while (_gpfHandles.handle != NULL) gpfClose(_gpfHandles.handle);

	ggLockDestroy(_gpfHandles.mutex);
	ggLockDestroy(_gpf_global_lock);


	ggFreeConfig(_gpfConfigHandle);
	_gpfLibIsUp = 0;

	GPFDPRINT_CORE("gpfExit: done!\n");
	return 0;

}	/* gpfExit */


void gpfPanic(const char *format,...)
{
	va_list ap;

	GPFDPRINT_CORE("gpfPanic called\n");

	va_start(ap,format);
	vfprintf(stderr,format,ap);
	fflush(stderr);
	va_end(ap);

	while (gpfExit() > 0);	/* kill all instances ! */
	exit(1);
}	/* gpfPanic */


/* Make sure str contains a valid variable name. Kill everything but
 * [a-zA-Z0-9].
 */
static void mangle_variable(char *str)
{
	for (;*str; str++) {
		/**/ if ( ( *str>='A' && *str<='Z' ) ||
			  ( *str>='0' && *str<='9' ) ) continue;
		else if (   *str>='a' && *str<='z' ) *str+='A'-'a';
		else *str='_';
	}	/* for */
}	/* mangle_variable */


/* Opens a visual.
 */
gpf_handle_t gpfOpen(char *input, char *inputargf, char *output, char *outputargf, ...)
{
	va_list args;
	gpf_handle_t hnd;
	char *inp_protolist, *outp_protolist;
	char *cp, *inp, *outp;
	char str[1024];
	char target[1024];
	int  success = 0;
	void *argptr;
	void *inp_argptr, *outp_argptr;
	static int globalopencount=0;

	if (!_gpfLibIsUp) return NULL;

	GPFDPRINT_CORE("gpfOpen(\"%s\") called\n", driver);


	va_start(args, outputargf);
	argptr = va_arg(args,void *);
	va_end(args);


	if (input == NULL) {
		void *ret;

		/* If GPF_INPUT is set, use it. Fall back to "auto"
		 * otherwise.
		 */

		cp = getenv("GPF_INPUT");
		if (cp != NULL) {
			_gpfEnvParse(cp, target, inputargf, inp_argptr);

			ret = _gpfOpenTarget(target, inputargf, inp_argptr);
			return ret;
		}	/* if */
		input="auto";
	}	/* if */

	{
	void *ret;

	_gpfArgsParse(input, inputargf, argptr, target, inp_argptr,);

	/* Try the target.. */
	ret = _gpfOpenTarget(target, inputargf, inp_argptr);
	if (ret != NULL) {
		return ret;
	}	/* if */
	}




	if (output == NULL) {
		void *ret;

		/* If GPF_INPUT is set, use it. Fall back to "auto"
		 * otherwise.
		 */

		cp = getenv("GPF_OUTPUT");
		if (cp != NULL) {
			_gpfEnvParse(cp, target, outputargf, outp_argptr);

			ret = _gpfOpenTarget(target, outputargf, outp_argptr);
			return ret;
		}	/* if */	
		output="auto";
	}	/* if */

	{
	void *ret;

	_gpfArgsParse(output, outputargf, argptr, target, outp_argptr,);

	/* Try the target.. */
	ret = gpfOpenTarget(target, outputargf, outp_argptr);
	if (ret != NULL) {
		return ret;
	}	/* if */
	}


	if ((hnd = _gpfNewHandle()) == NULL) {
		return NULL;
	}	/* if */

#if 0
	/* move into _gpfOpenTarget() */

	GPFDPRINT_CORE("Loading target %s\n", input);

	do {
		if (ggParseTarget((char *)driver,target,1024) == NULL) {
			break;
		}	/* if */

		if (strlen(target) == 0) {
			fprintf(stderr, "LibGGI: Missing target descriptor !\n");
			break;
		}	/* if */

		cp = strchr(target, ':');

		if (cp != NULL) {
			*cp++ = 0;
		}	/* if */
		if (_gpfOpenDL(hnd,target,cp,argptr) == 0) {
			success = 1;
		}	/* if */

	} while (0);
#endif


	if (success) {
		ggLock(_gpfHandles.mutex);
		hnd->next = _gpfHandles.handle;
		_gpfHandles.handle = hnd;
		_gpfHandles.handles++;
		ggUnlock(_gpfHandles.mutex);
		GPFDPRINT_CORE("gpfOpen: returning %p\n", hnd);
	} else {
		_gpfDestroyHandle(vis);
		GPFDPRINT_CORE("gpfOpen: failure\n");
		return NULL;
	}	/* if */

	GPFDPRINT_CORE("Loading protocols for %s\n", source);

	inp_protolist=NULL;

	sprintf(str,"GPF_PROTO_%s_%d", target, ++globalopencount);
	mangle_variable(str);
	if (!inp_protolist) {
		inp_protolist = getenv(str);
		GPFDPRINT_CORE("Checking %s : %s\n",str,inp_protolist ? inp_protolist : "(nil)");
	}	/* if */

	sprintf(str,"GPF_PROTO_%s", target);
	mangle_variable(str);
	if (!inp_protolist) {
		inp_protolist = getenv(str);
		GPFDPRINT_CORE("Checking %s : %s\n",str,inp_protolist ? inp_protolist : "(nil)");
	}	/* if */

	strcpy(str,"GPF_PROTO");
	if (!inp_protolist) {
		inp_protolist = getenv(str);
		GPFDPRINT_CORE("Checking %s : %s\n",str,inp_protolist ? inp_protolist : "(nil)");
	}	/* if */

	if (inp_protolist) {
		struct gpf_protocol_t *in_proto = gpfOpenProtocol(inp_protolist, NULL);

		if (inp == NULL) {
			fprintf(stderr, "LibGFP: failed to load input: %s\n",
				inp_protolist);
		} else {
			hnd->proto = gpfJoinProto(hnd->proto, in_proto);
		}	/* if */
	}	/* if */

	if (hnd->proto == NULL) {
		/* Add dummy input source so we can use sendevent */
		hnd->proto = gpfOpenProto("null", NULL);
		if (hnd->proto == NULL) {
			/* Something is wrong here - bail out */
			GPFDPRINT_CORE("Cannot open proto-null\n");
			gpfClose(hnd);
			return NULL;
		}	/* if */
	}	/* if */

	return hnd;
}	/* gpfOpen */



/* gpfClose
 *      Closes the requested visual
 *      Returns 0 on success, < 0 on error
 */
int gpfClose(gpf_handle_t handle)
{
	gpf_handle_t hnd,*phnd=NULL;

	GPFDPRINT_CORE("gpfClose(\"%p\") called\n", handle);
	if (!_gpfLibIsUp) return GGI_ENOTALLOC;

	GPFDPRINT_CORE("gpfClose: closing\n");

	for (hnd = _gpfHandles.handle; hnd != NULL; phnd=hnd, hnd=hnd->next) {
		if (hnd == handle) break;
	}	/* for */

	if (hnd == NULL) return GGI_EARGINVAL;

	ggLock(_gpfHandles.mutex);

	if (phnd == NULL) {
		_gpfHandles.handle = hnd->next;
	} else {
		phnd->next = hnd->next;
	}	/* if */

	_gpfHandles.handles--;

	ggUnlock(_gpfHandles.mutex);

	_gpfDestroyHandle(hnd);

	GPFDPRINT_CORE("gpfClose: done!\n");

	return 0;
}	/* gpfClose */







/* This should be included by exactly _one_ file in each library. */
#include <ggi/internal/ggilibinit.h>
