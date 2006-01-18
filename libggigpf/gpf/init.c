/*
   ******************************************************************************

   LIBGPF: initialization   

   Copyright (C) 2000-2002 Christoph Egger	[Christoph_Egger@t-online.de]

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

#include "config.h"
#include <ggi/internal/gpf.h>
#include <ggi/internal/gpf_internal.h>
#include <ggi/internal/gpf_debug.h>

#include <ggi/gg.h> /* We use LibGG to manage config files */
#include <ggi/internal/gg_replace.h>	/* for snprintf() */

/* Exported variables */
uint32_t			_gpfDebug = 0;
void			*_gpf_global_lock = NULL;

/* Global variables */
void *_gpfConfigHandle = NULL;

/* Static variables 
 */
static int _gpfLibIsUp		= 0;
static char _gpfconfstub[512]	= GPFCONFDIR;
static char *_gpfconfdir	= _gpfconfstub + GPFTAGLEN;



/* Static variables */
static struct {
	void		*mutex;		/* Lock when changing.. */
	int		handles;	/* # of handles active */
	gpf_handle_t	handle;		/* Linked list of all handles */
} _gpfHandles;	/* This is for remembering handles. */


/*
 * Returns the directory where global config files are kept
 */

static const char *gpfGetConfDir(void)
{
#if defined(__WIN32__) && !defined(__CYGWIN__)
	/* On Win32 we allow overriding of the compiled in path. */
	const char *envdir = getenv("GGI_CONFDIR");
	if (envdir) return envdir;
#endif
	return _gpfconfdir;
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
		err = GGI_EUNKNOWN;
		goto err1;
	}	/* if */

	if ((_gpf_global_lock = ggLockCreate()) == NULL) {
		fprintf(stderr,"LibGPF: unable to initialize global mutex.\n");
		err = GGI_EUNKNOWN;
		goto err2;
	}	/* if */

	_gpfHandles.handles = 0;
	_gpfHandles.handle = NULL;


	str = getenv("GPF_DEBUGSYNC");
	if (str != NULL) {
		_gpfDebug |= DEBUG_SYNC;
	}	/* if */

	str = getenv("GPF_DEBUG");
	if (str != NULL) {
		_gpfDebug = atoi(str);
		DPRINT_CORE("%s Debugging=%d\n",
			DEBUG_ISSYNC ? "sync" : "async",
			_gpfDebug);
	}	/* if */


	confdir = gpfGetConfDir();
	conffile = malloc(strlen(confdir) + 1 + strlen(GPFCONFFILE)+1);
	if (!conffile) {
		fprintf(stderr, "LibGPF: unable to allocate memory for config filename.\n");
		err = GGI_ENOMEM;
		goto err3;
	}

	snprintf(conffile, strlen(confdir) + strlen(GPFCONFFILE) + 2,
		"%s/%s", confdir, GPFCONFFILE);

	err = ggLoadConfig(conffile, &_gpfConfigHandle);
	if (err == GGI_OK) {
		free(conffile);
		return GGI_OK;
	}	/* if */

	fprintf(stderr,"LibGPF: couldn't open %s.\n", conffile);
	free(conffile);

err3:
	ggLockDestroy(_gpf_global_lock);
err2:
	ggLockDestroy(_gpfHandles.mutex);
err1:
	_gpfLibIsUp--;

	return err;
}	/* gpfInit */


/* Deinitialize the extension
 */
int gpfExit(void)
{
	DPRINT_CORE("gpfExit called\n");
	if (!_gpfLibIsUp) return GGI_ENOTALLOC;

	if (_gpfLibIsUp > 1) {
		/* Exit only at last call */
		_gpfLibIsUp--;
		return _gpfLibIsUp;
	}	/* if */

	DPRINT_CORE("gpfExit: really destroying.\n");
	while (_gpfHandles.handle != NULL) gpfClose(_gpfHandles.handle);

	ggLockDestroy(_gpfHandles.mutex);
	ggLockDestroy(_gpf_global_lock);


	ggFreeConfig(_gpfConfigHandle);
	_gpfConfigHandle = NULL;
	_gpfLibIsUp = 0;

	DPRINT_CORE("gpfExit: done!\n");
	return 0;

}	/* gpfExit */


void gpfPanic(const char *format,...)
{
	va_list ap;

	DPRINT_CORE("gpfPanic called\n");

	va_start(ap,format);
	vfprintf(stderr,format,ap);
	fflush(stderr);
	va_end(ap);

	while (gpfExit() > 0);	/* kill all instances ! */
	exit(1);
}	/* gpfPanic */


/* Opens a handle.
 */
static int vgpfOpenInput(gpf_handle_t *handle, int *idx, const char *input,
			const char *argf, va_list ap)
{
	gpf_handle_t hnd;
	int rc = GGI_OK;
	int inited = 0;


	if (!_gpfLibIsUp) return -1;

	DPRINT_CORE("vgpfOpenInput(%p, \"%s\", %s) called\n",
			handle, input, argf);

	if (handle[0] == NULL) {
		if ((handle[0] = _gpfNewHandle()) == NULL) {
			rc = GGI_ENOMEM;
			goto err0;
		}	/* if */

		inited = 1;
	}	/* if */

	hnd = handle[0];

	if (hnd->opio_input != NULL) {
		/* input already opened */
		rc = GGI_EBUSY;
		goto err0;
	}	/* if */


	/* input
	 */

	if (input == NULL) {
		DPRINT_CORE("use auto-target to autodetect "
				"the input-target\n");
		input = "auto";
	}	/* if */

	/* Try the target.. */
	rc = _gpfOpenTarget(hnd, idx, input, argf, ap, GPF_DLTYPE_INPUT);
	if (rc != GGI_OK) {
		DPRINT_CORE("%s:%s:%i: _gpfOpenTarget failed opening "
				" the input target (error code: %i)\n",
				DEBUG_INFO, rc);
		goto err1;
	}	/* if */

	DPRINT_CORE("input-target is %s at address (%p)\n",
			input, hnd->opio_input);

	if (inited && (!hnd->mutex_valid)) {
		DPRINT_CORE("setting up mutexes\n");

		ggLock(_gpfHandles.mutex);
		hnd->next = _gpfHandles.handle;
		_gpfHandles.handle = hnd;
		_gpfHandles.handles++;
		ggUnlock(_gpfHandles.mutex);

		hnd->mutex_valid = 1;
		DPRINT_CORE("setting up mutexes done\n");
	}	/* if */


	DPRINT_CORE("vgpfOpenInput returns successful (handle: %p)\n",
			hnd);

	LIB_ASSERT(rc == GGI_OK, "vgpfOpenInput() failed\n");
	return GGI_OK;

err1:
	if (hnd->mutex_valid) {
		ggLock(_gpfHandles.mutex);
		_gpfHandles.handles--;
		_gpfHandles.handle = hnd->next;
		ggUnlock(_gpfHandles.mutex);
		DPRINT_CORE("mutexes destroyed\n");
	}	/* if */

	_gpfDestroyHandle(hnd);
err0:

	DPRINT_CORE("vgpfOpenInput: return with failure (error: %i)\n",
			rc);
	return rc;
}	/* vgpfOpenInput */


int gpfOpenInput(gpf_handle_t *handle, int *idx, const char *input,
		const char *argf, ...)
{
	int rc;
	va_list ap;

	if (handle == NULL) {
		/* we require that two targets are already
		 * opened by gpfOpen()
		 */
		return GGI_ENOMATCH;
	}	/* if */

	va_start(ap, argf);
	rc = vgpfOpenInput(handle, idx, input, argf, ap);
	va_end(ap);

	return rc;
}	/* gpfOpenInput */


static int vgpfOpenOutput(gpf_handle_t *handle, int *idx, const char *output,
			 const char *argf, va_list ap)
{
	gpf_handle_t hnd;
	int rc = GGI_OK;
	int inited = 0;

	if (!_gpfLibIsUp) return -1;

	DPRINT_CORE("vgpfOpenInput(%p, \"%s\", %s) called\n",
			handle, output, argf);

	if (handle[0] == NULL) {
		if ((handle[0] = _gpfNewHandle()) == NULL) {
			rc = GGI_ENOMEM;
			goto err0;
		}	/* if */

		inited = 1;
	}	/* if */

	hnd = handle[0];

	if (hnd->opio_output != NULL) {
		/* output already opened */
		rc = GGI_EBUSY;
		goto err0;
	}	/* if */


	/* output
	 */

	if (output == NULL) {
		DPRINT_CORE("use auto-target to autodetect "
				"the output-target\n");
		output = "auto";
	}	/* if */

	/* Try the target.. */
	rc = _gpfOpenTarget(hnd, idx, output, argf, ap, GPF_DLTYPE_OUTPUT);
	if (rc != GGI_OK) {
		DPRINT_CORE("%s:%s:%i: _gpfOpenTarget failed opening "
				" the output target (error code: %i)\n",
				DEBUG_INFO, rc);
		goto err1;
	}	/* if */

	DPRINT_CORE("output-target is %s at address (%p)\n",
			output, hnd->opio_output);

	if (inited && (!hnd->mutex_valid)) {
		DPRINT_CORE("setting up mutexes\n");

		ggLock(_gpfHandles.mutex);
		hnd->next = _gpfHandles.handle;
		_gpfHandles.handle = hnd;
		_gpfHandles.handles++;
		ggUnlock(_gpfHandles.mutex);

		hnd->mutex_valid = 1;
		DPRINT_CORE("setting up mutexes done\n");
	}	/* if */


	DPRINT_CORE("vgpfOpenOutput returns successful (handle: %p)\n",
			hnd);
	LIB_ASSERT(rc == GGI_OK, "vgpfOpenOutput() failed\n");
	return GGI_OK;

err1:
	if (hnd->mutex_valid) {
		ggLock(_gpfHandles.mutex);
		_gpfHandles.handles--;
		_gpfHandles.handle = hnd->next;
		ggUnlock(_gpfHandles.mutex);
		DPRINT_CORE("mutexes destroyed\n");
	}	/* if */

	_gpfDestroyHandle(hnd);
err0:
	DPRINT_CORE("vgpfOpenOutput: return with failure (error: %i)\n",
			rc);
	return rc;
}	/* vgpfOpenOutput */


int gpfOpenOutput(gpf_handle_t *handle, int *idx, const char *output,
		const char *argf, ...)
{
	int rc;
	va_list ap;

	if (handle == NULL) {
		/* we require that two targets are already
		 * opened by gpfOpen()
		 */
		return GGI_ENOMATCH;
	}	/* if */

	va_start(ap, argf);
	rc = vgpfOpenOutput(handle, idx, output, argf, ap);
	va_end(ap);

	return rc;
}	/* gpfOpenOutput */





gpf_handle_t gpfOpen(const char *input, const char *inputargf,
		const char *output, const char *outputargf, ...)
{
	va_list ap;
	gpf_handle_t hnd = NULL;
	int rc;

	int idx1, idx2;
	int pipeline_idx;


	DPRINT_CORE("gpfOpen(%s, %s, %s, %s) called\n",
			input, inputargf, output, outputargf);

	va_start(ap, outputargf);

	rc = vgpfOpenInput(&hnd, &idx1, input, inputargf, ap);
	if (rc != GGI_OK) {
		goto err0;
	}	/* if */

	LIB_ASSERT(idx1 == 0, "idx1 must be zero\n");

	_gpfGetLastArg(inputargf, &ap);

	rc = vgpfOpenOutput(&hnd, &idx2, output, outputargf, ap);
	if (rc != GGI_OK) {
		goto err1;
	}	/* if */

	LIB_ASSERT(idx2 == 0, "idx2 must be zero\n");

	va_end(ap);

	pipeline_idx = _gpfHandlePipelineCreate(hnd);
	if (pipeline_idx < 0) {
		/* not enough memory */
		goto err2;
	}	/* if */

	_gpfHandlePipelineBind(hnd, idx1, idx2, pipeline_idx);

	DPRINT_CORE("gpfOpen: returning %p\n", hnd);

	return hnd;

err2:
	rc = _gpfCloseTarget(hnd, idx2, GPF_DLTYPE_OUTPUT);
	LIB_ASSERT(rc == GGI_OK, "_gpfCloseTarget(OUTPUT) failed in error code\n");
err1:
	rc = _gpfCloseTarget(hnd, idx1, GPF_DLTYPE_INPUT);
	LIB_ASSERT(rc == GGI_OK, "_gpfCloseTarget(INPUT) failed in error code\n");
err0:
	DPRINT_CORE("gpfOpen: failure\n");
	return NULL;
}	/* gpfOpen */





int gpfCloseInput(gpf_handle_t handle, int idx)
{
	int rc;

	if (!gpfIsStopped(handle)) {
		/* Don't close target, while transfering data */
		rc = GGI_EBUSY;
		goto exit;
	}	/* if */

	rc =_gpfCloseTarget(handle, idx, GPF_DLTYPE_INPUT);
	LIB_ASSERT(rc == GGI_OK, "_gpfCloseTarget(INPUT) failed\n");

	if (!gpfIsOpened(handle, GPF_DLTYPE_OUTPUT)) {
		rc = gpfClose(handle);
		LIB_ASSERT(rc == GGI_OK, "gpfClose() failed\n");
	}	/* if */

exit:
	return rc;
}	/* gpfCloseInput */


int gpfCloseOutput(gpf_handle_t handle, int idx)
{
	int rc;

	if (!gpfIsStopped(handle)) {
		/* Don't close target, while transfering data */
		rc = GGI_EBUSY;
		goto exit;
	}	/* if */

        rc = _gpfCloseTarget(handle, idx, GPF_DLTYPE_OUTPUT);
        LIB_ASSERT(rc == GGI_OK, "_gpfCloseTarget(OUTPUT) failed\n");

	if (!gpfIsOpened(handle, GPF_DLTYPE_INPUT)) {
		rc = gpfClose(handle);
		LIB_ASSERT(rc == GGI_OK, "gpfClose() failed\n");
	}	/* if */

exit:
	return rc;
}	/* gpfCloseOutput */


int gpfIsOpened(gpf_handle_t handle, int type)
{
	LIB_ASSERT(handle != NULL, "handle == NULL");

	if (type & GPF_DLTYPE_INPUT) {
		return (handle->opio_input != NULL) ? 1 : 0;
	}	/* if */
	if (type & GPF_DLTYPE_OUTPUT) {
		return (handle->opio_output != NULL) ? 1 : 0;
	}	/* if */

	return 0;
}	/* gpfIsOpened */




/* gpfClose
 *	Closes the requested handle
 *	Returns 0 on success, < 0 on error
 */
int gpfClose(gpf_handle_t handle)
{
	gpf_handle_t hnd,phnd = NULL;

	DPRINT_CORE("gpfClose(\"%p\") called\n", handle);
	if (!_gpfLibIsUp) return GGI_ENOTALLOC;

	DPRINT_CORE("gpfClose: closing\n");

	for (hnd = _gpfHandles.handle; hnd != NULL; phnd=hnd, hnd=hnd->next) {
		if (hnd == handle) break;
	}	/* for */

	if (hnd == NULL) return GGI_EARGINVAL;

	DPRINT_CORE("lock mutex (%p)\n", _gpfHandles.mutex);
	ggLock(_gpfHandles.mutex);

	if (phnd == NULL) {
		_gpfHandles.handle = hnd->next;
	} else {
		phnd->next = hnd->next;
	}	/* if */

	_gpfHandles.handles--;

	DPRINT_CORE("unlock mutex (%p)\n", _gpfHandles.mutex);
	ggUnlock(_gpfHandles.mutex);


	DPRINT_CORE("destroy handle (%p)\n", hnd);
	_gpfDestroyHandle(hnd);

	DPRINT_CORE("gpfClose: done!\n");

	return 0;
}	/* gpfClose */







/* This should be included by exactly _one_ file in each library. */
#include <ggi/internal/ggilibinit.h>
