/*
 ******************************************************************************

 LIBGPF: internal functions

 Copyright (C) 2001 Christoph Egger   [Christoph_Egger@t-online.de]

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
#include <ggi/internal/gpf_internal.h>
#include <ggi/internal/gpf_debug.h>
#include <stdlib.h>


/*
******************************************************************************
 Memory allocation
******************************************************************************
*/

void _gpf_mem_error(void) {
	ggiPanic("LibGPF is out of memory!\n");
}	/* _gpf_mem_error */


void *_gpf_malloc(size_t siz)
{
	void *mem = calloc(1, siz);

	if (mem == NULL) {
		_gpf_mem_error();
	}	/* if */

	return mem;
}	/* _gpf_malloc */


void *_gpf_calloc(size_t siz)
{
	void *mem = calloc(1, siz);

	if (mem == NULL) {
		_gpf_mem_error();
	}	/* if */

	return mem;
}	/* _gpf_calloc */


void *_gpf_realloc(void *ptr, size_t siz)
{
	void *mem = realloc(ptr, siz);

	if (mem == NULL) {
		_gpf_mem_error();
	}	/* if */

	return mem;
}	/* _gpf_realloc */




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
        }       /* for */
}       /* mangle_variable */



void *_gpfGetLastArg(char *fmt, ...)
{
	char *str;
	void *arg = NULL;
	va_list ap;

	va_start(ap, fmt);

	for (str = fmt; *str; str++) {
		if (*str != '%') continue;
		str++;
		if (!(*str)) continue;

		switch (*str) {
		case 'p':	/* pointer */
			arg = va_arg(ap, void *);
		default:
			continue;			
		}	/* switch */
	}	/* for */

	/* Go to next arg */
	arg = va_arg(ap, void *);
	va_end(ap);

	return arg;
}	/* _gpfGetLastArg */


struct gpf_handle_opio_t *_gpfOpenTarget(const char *target,
		const char *inputargf,
                const char *inp_argptr, int type)
{
#if 0

        GPFDPRINT_CORE("Loading target %s\n", input);

        do {
                if (ggParseTarget((char *)driver,target,1024) == NULL) {
                        break;
                }       /* if */

                if (strlen(target) == 0) {
                        fprintf(stderr, "LibGGI: Missing target descriptor !\n"$                        break;
                }       /* if */

                cp = strchr(target, ':');

                if (cp != NULL) {
                        *cp++ = 0;
                }       /* if */
                if (_gpfOpenDL(hnd,target,cp,argptr) != 0) {
                        goto err3;
                }       /* if */

        } while (0);


        GPFDPRINT_CORE("Loading protocols for %s\n", target);
        inp_protolist = NULL;

        sprintf(str,"GPF_PROTO_%s_%d", target, ++globalopencount);
        mangle_variable(str);
        if (!inp_protolist) {
                inp_protolist = getenv(str);
                GPFDPRINT_CORE("Checking %s : %s\n",
                                str,inp_protolist ? inp_protolist : "(nil)");
        }       /* if */

        sprintf(str,"GPF_PROTO_%s", target);
        mangle_variable(str);
        if (!inp_protolist) {
                inp_protolist = getenv(str);
                GPFDPRINT_CORE("Checking %s : %s\n",
                                str,inp_protolist ? inp_protolist : "(nil)");
        }       /* if */

        strcpy(str,"GPF_PROTO");
        if (!inp_protolist) {
                inp_protolist = getenv(str);
                GPFDPRINT_CORE("Checking %s : %s\n",
                                str,inp_protolist ? inp_protolist : "(nil)");
        }       /* if */

        if (inp_protolist) {
                struct gpf_protocol_t *in_proto;

                in_proto = _gpfOpenProtocol(inp_protolist, NULL);

                if (inp == NULL) {
                        fprintf(stderr, "LibGPF: failed to load input: %s\n",
                                inp_protolist);
                } else {
                        hnd->proto = gpfJoinProto(hnd->proto, in_proto);
                }       /* if */
        }       /* if */

        if (hnd->proto == NULL) {
                /* Add dummy input source so we can use sendevent */
                hnd->proto = _gpfOpenProtocol("null", NULL);
                if (hnd->proto == NULL) {
                        /* Something is wrong here - bail out */
                        GPFDPRINT_CORE("Cannot open proto-null\n");
                        gpfClose(hnd);
                        return NULL;
                }       /* if */
        }       /* if */
#endif

}	/* _gpfOpenTarget */


int _gpfCloseTarget(void *target)
{
	struct gpf_handle_opio_t *t;

	LIB_ASSERT(target != NULL);

	t = target;


}	/* _gpfCloseTarget */


struct gpf_handle_opproto_t *_gpfOpenProtocol(const char *protocol,
                                        const char *params)
{

}	/* _gpfOpenProtocol */


int *_gpfCloseProtocol(struct gpf_handle_opproto_t *proto)
{

}	/* _gpfCloseProtocol */


gpf_handle_t _gpfNewHandle(void)
{
#if 0
        ggi_visual *vis;

        vis = malloc(sizeof(*vis));
        if (vis == NULL) return NULL;

        vis->mutex = ggLockCreate();
        if (vis->mutex == NULL) goto out_freevis;

        vis->version = GGI_VERSION_VISUAL;
        vis->numknownext = 0;
        vis->extlist = NULL;

        LIBGGI_MODE(vis) = calloc(1, sizeof(ggi_mode));
        if (LIBGGI_MODE(vis) == NULL) {
                goto out_destroylock;
        }

        LIBGGI_PIXFMT(vis) = calloc(1, sizeof(ggi_pixelformat));
        if (LIBGGI_PIXFMT(vis) == NULL) {
                goto out_freemode;
        }

        LIBGGI_APPLIST(vis) = calloc(1, sizeof(ggi_db_list));
        if (LIBGGI_APPLIST(vis) == NULL) {
                goto out_freepixfmt;
        }

        LIBGGI_PRIVLIST(vis) = calloc(1, sizeof(ggi_db_list));
        if (LIBGGI_PRIVLIST(vis) == NULL) {
                goto out_freeapplist;
        }
        vis->opdraw = _ggi_alloc_op(GGI_OPDRAW_NUMFUNCS);
        if (!vis->opdraw) goto out_freeprivlist;
        vis->opcolor = _ggi_alloc_op(GGI_OPCOLOR_NUMFUNCS);
        if (!vis->opcolor) goto out_freeopdraw;
        vis->opgc = _ggi_alloc_op(GGI_OPGC_NUMFUNCS);
        if (!vis->opgc) goto out_freeopcolor;
        vis->opdisplay = _ggi_alloc_op(GGI_OPDISPLAY_NUMFUNCS);
        if (!vis->opdisplay) goto out_freeopgc;

        LIBGGI_APPLIST(vis)->num = LIBGGI_PRIVLIST(vis)->num = 0;
        LIBGGI_APPLIST(vis)->first_targetbuf
                = LIBGGI_PRIVLIST(vis)->first_targetbuf = -1;
        LIBGGI_APPBUFS(vis) = LIBGGI_PRIVBUFS(vis) = NULL;

        LIBGGI_FLAGS(vis) = 0;
        LIBGGI_FD(vis) = -1;

        LIBGGI_DLHANDLE(vis) = NULL;
        vis->extlib = NULL;

        vis->d_frame_num = vis->r_frame_num = vis->w_frame_num = 0;
        vis->r_frame = vis->w_frame = NULL;
        vis->origin_x = vis->origin_y = 0;
        vis->needidleaccel = vis->accelactive = 0;
        vis->gamma_red = vis->gamma_green = vis->gamma_blue = 1.0;
        vis->palette = NULL;
        vis->input = NULL;

        _ggi_init_allops(vis, 1);

        return vis;

        /* Error occured. */
  out_freeopgc:
        free(vis->opgc);
  out_freeopcolor:
        free(vis->opcolor);
  out_freeopdraw:
        free(vis->opdraw);
  out_freeprivlist:
        free(LIBGGI_PRIVLIST(vis));
  out_freeapplist:
        free(LIBGGI_APPLIST(vis));
  out_freepixfmt:
        free(LIBGGI_PIXFMT(vis));
  out_freemode:
        free(LIBGGI_MODE(vis));
  out_destroylock:
        ggLockDestroy(vis->mutex);
  out_freevis:
        free(vis);

        return NULL;
#endif
}	/* _gpfNewHandle */


int _gpfDestroyHandle(gpf_handle_t hnd)
{
#if 0
        if (vis->input) {
                giiClose(vis->input);
                vis->input=NULL;
        }
        _ggiCloseDL(vis, 1);
        if (vis->palette) free(vis->palette);
        free(vis->opdisplay);
        free(vis->opgc);
        free(vis->opcolor);
        free(vis->opdraw);
        free(LIBGGI_PRIVLIST(vis));
        free(LIBGGI_APPLIST(vis));
        free(LIBGGI_PIXFMT(vis));
        free(LIBGGI_MODE(vis));
        ggLockDestroy(vis->mutex);
        free(vis);
#endif
}	/* _gpfDestroyHandle */
