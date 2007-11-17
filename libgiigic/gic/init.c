/* $Id: init.c,v 1.46 2007/11/10 15:56:40 cegger Exp $
******************************************************************************

   libgiigic - Init/Exit functions

   Copyright (C) 1999 Andreas Beck	[becka@ggi-project.org]
   Copyright (C) 2005-2007 Christoph Egger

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

#include "config.h"
#include <stdlib.h>
#include <string.h>

#include <ggi/gg.h>
#include <ggi/gii.h>

#include <ggi/internal/gic.h>
#include <ggi/internal/gic_debug.h>

#include <ggi/internal/gg_replace.h>	/* for snprintf() */


/* The libgiigic API */
static ggfunc_api_op_init giigic_init;
static ggfunc_api_op_exit giigic_exit;
static ggfunc_api_op_attach giigic_attach;
static ggfunc_api_op_detach giigic_detach;
/* static ggfunc_api_op_getenv giigic_getenv; */
static ggfunc_api_op_plug giigic_plug;
static ggfunc_api_op_unplug giigic_unplug;

static struct gg_api_ops giigic_ops = {
	giigic_init,
	giigic_exit,
	giigic_attach,
	giigic_detach,
	NULL, /* giigic_getenv, */
	giigic_plug,
	giigic_unplug
};


static struct gg_api giigic = GG_API_INIT("giigic", 1, 0, &giigic_ops);

struct gg_api *libgiigic = &giigic;

/* Static variables */

#ifdef HAVE_CONFFILE
static char gicconfstub[512] = GICCONFDIR;
static char *gicconfdir = gicconfstub + GICTAGLEN;
#else
extern const char const *_giigicbuiltinconf[];
#endif

//static struct gg_observer *observer;


#ifdef PIC
/* Dynamic version */
#define CONF_OFFSET (0)
#define CONF_SIZE (strlen(confdir) + 1 + strlen(GICCONFFILE) + 1)
#define CONF_FORMAT "%s/%s"
#else /* PIC */
/* Static version, with a config stub to disable dynamic modules */
#define CONF_STUB ".set ignore-dynamic-modules\n.require "
#define CONF_OFFSET (40)
#define CONF_SIZE (CONF_OFFSET + strlen(CONF_STUB) + \
		  strlen(confdir) + 1 + strlen(GICCONFFILE) + 2)
#define CONF_FORMAT CONF_STUB "%s/%s\n"
#endif /* PIC */


/* 
 * Returns the directory where global config files are kept
 */

const char *gicGetConfDir(void)
{
#ifdef HAVE_CONFFILE
#if defined(__WIN32__) && !defined(__CYGWIN__)
	/* On Win32 we allow overriding of the compiled in path. */
	const char *envdir = getenv("GGI_CONFDIR");
	if (envdir)
		return envdir;
#endif
	return gicconfdir;
#else
	return NULL;
#endif
}

static int
giigic_attach(struct gg_api *api, struct gg_stem *stem)
{
	int rc;
	struct gic_handle *gic;

	DPRINT_CORE("giigic_attach(%p, %p) called\n", api, stem);

	LIB_ASSERT(GIC_PRIV(stem) == NULL, "duplicate giigic attach");
	gic = (struct gic_handle *)calloc(1, sizeof(struct gic_handle));
	if (!gic) {
		rc = GGI_ENOMEM;
		goto err0;
	}

	rc = giiAttach(stem);
	if (rc < 0) {
		goto err1;
	}

	RECOGNIZER_DRIVER_INIT(gic);
	GIC_PRIV(stem) = gic;

	return GGI_OK;

err1:
	free(gic);
err0:
	return rc;
}

static void
giigic_detach(struct gg_api *api, struct gg_stem *stem)
{
	struct gic_handle *gic;

	DPRINT_CORE("_giigic_detach(%p, %p) called\n", api, stem);

	gic = GIC_PRIV(stem);
	LIB_ASSERT(gic != NULL, "giigic detach w/o giigic attach");

	gicClose(stem);
	free(gic);

	giiDetach(stem);
}


static int
giigic_unplug(struct gg_api *api, struct gg_plugin *plugin)
{
	DPRINT_CORE("giigic_unplug(%p)\n", plugin);

	return GGI_OK;
}

static int
giigic_plug(struct gg_api *api, struct gg_module *_module,
		struct gg_stem *stem,
		const char *argstr,
		void *argptr,
		struct gg_instance **res)
{
	return GGI_OK;
}


void _giigicInitBuiltins(void);
void _giigicExitBuiltins(void);


/*
 * Initialize the structures for the library
 */

int gicInit(void)
{
	return ggInitAPI(libgiigic);
}

static int
giigic_init(struct gg_api *api)
{
	int err = 0;
	const char *str;
#ifdef HAVE_CONFFILE
	const char *confdir;
	char *conffile;
#endif

	str = getenv("GIC_DEBUGSYNC");
	if (str != NULL) {
		_gicDebug |= DEBUG_SYNC;
	}
	
	str = getenv("GIC_DEBUG");
	if (str != NULL) {
		_gicDebug |= atoi(str) & DEBUG_ALL;
		DPRINT_CORE("%s Debugging=%d\n",
			    DEBUG_ISSYNC ? "sync" : "async",
			    _gicDebug);
	}
	
#ifdef HAVE_CONFFILE
	confdir = gicGetConfDir();
	/* two extra bytes needed. One for the slash and one for the
	 * terminator (\0)
	 */
	conffile = malloc(CONF_SIZE);
	if (!conffile) {
		fprintf(stderr,
			"libgiigic: unable to allocate memory for config filename.\n");
		err = GGI_ENOMEM;
		goto err0;
	}
#ifndef PIC
	snprintf(conffile, CONF_OFFSET, "string@%p", conffile + CONF_OFFSET);
#endif
	snprintf(conffile + CONF_OFFSET, CONF_SIZE - CONF_OFFSET,
		CONF_FORMAT, confdir, GICCONFFILE);

	err = ggLoadConfig(conffile, &api->config);
	free(conffile);
	if (err != GGI_OK) {
		fprintf(stderr, "libgiigic: could not load %s\n",
			conffile);
		goto err0;
	}
#else /* HAVE_CONFFILE */
	do {
		char arrayconf[40];
		snprintf(arrayconf, sizeof(arrayconf),
			"array@%p", (const void *)_giigicbuiltinconf);
		err = ggLoadConfig(arrayconf, &api->config);
		if (err != GGI_OK) {
			fprintf(stderr, "libgiigic: fatal error - "
					"could not load builtin config\n");
			goto err1;
		}
	} while (0);
#endif /* HAVE_CONFFILE */

	err = giiInit();
	if (err < 0) {
		goto err_giiinit;
	}
#if 0
	observer = ggObserve(libgii->channel, observe_visuals, NULL);
#endif

	_giigicInitBuiltins();

	return GGI_OK;

err_giiinit:

#ifndef HAVE_CONFFILE
err1:
	ggFreeConfig(api->config);
	api->config = NULL;
#else
err0:
#endif
	return err;
}

int gicExit(void)
{
	return ggExitAPI(libgiigic);
}

/* Deinitialize the extenion
 */
static void
giigic_exit(struct gg_api *api)
{
	_giigicExitBuiltins();

#if 0
	ggDelObserver(observer);
#endif
	giiExit();
	ggFreeConfig(api->config);
	api->config = NULL;

	return;
}

/* Attach the extension
 */
int gicAttach(struct gg_stem *stem)
{
	return ggAttach(libgiigic, stem);
}

/* Detach the extension
 */
int gicDetach(struct gg_stem *stem)
{
	return ggDetach(libgiigic, stem);
}



#define GIC_SYMNAME_MAX		255
#define GIC_SYMNAME_PREFIX	"GICdl_"


int gicOpen(struct gg_stem *stem, const char *recognizers, void *argptr)
{
	struct gic_handle *gic;

	char symname[GIC_SYMNAME_MAX+1];
	const char *nameptr;
	char *extptr;

	struct gg_target_iter target;
	struct gg_location_iter match;


	DPRINT_LIBS("_gicOpen(\"%s\",...) called \n",
		    recognizers ? recognizers : "(null)");

	if (!recognizers)
		recognizers = "default";

	gic = GIC_PRIV(stem);
	LIB_ASSERT(gic != NULL, "gicOpen() before giigic attach");

	target.input = recognizers;
	target.config = giigic.config;
	ggConfigIterTarget(&target);
	GG_ITER_FOREACH(&target) {
		struct gg_scope *handle;
		gicdriverfunc_init *init;
		struct gic_recognizerdriver *driver;

		DPRINT_LIBS("target match says: %s:(%s)\n",
			target.target, target.options);

		handle = NULL;

		match.name = target.target;
		match.config = giigic.config;
		ggConfigIterLocation(&match);
		GG_ITER_FOREACH(&match) {
			DPRINT_LIBS("location match says: %s(%s)\n",
				match.location, match.symbol);

			handle = ggGetScope(match.location);

			DPRINT_LIBS("handle=%p\n", handle);
			if (handle != NULL) break;
		}
		GG_ITER_DONE(&match);

		if (handle == NULL) continue;

		if (match.symbol == NULL) {
			nameptr = (const char *)strrchr(match.location, '/');
			if (!nameptr) {
				nameptr = match.location;
			} else {
				nameptr++;
			}

			snprintf(symname, sizeof(symname), "%s%s",
				GIC_SYMNAME_PREFIX, nameptr);
			extptr = strchr(symname, '.');
			if (extptr) *extptr = '\0';
		} else {
			ggstrlcpy(symname, match.symbol, sizeof(symname));
		}

		DPRINT_LIBS("get symbol '%s'\n", symname);

		init = (gicdriverfunc_init *)ggFromScope(handle, symname);

		DPRINT_LIBS("init=%p\n", init);

		if (init == NULL) {
			ggDelScope(handle);
			continue;
		}

		driver = init();
		DPRINT_LIBS("driver=%p\n", driver);
		if (driver == NULL) {
			ggDelScope(handle);
			continue;
		}

		_gicRecognizerDriverRegister(gic, driver, handle);
	}
	GG_ITER_DONE(&target);

	return GGI_OK;
}


int gicClose(struct gg_stem *stem)
{
	struct gic_handle *hnd;

	hnd = GIC_HANDLE(stem);
	LIB_ASSERT(hnd != NULL, "! invalid gic handle");

	/* XXX TODO Unregister recognizers here */

	return GGI_OK;
}
