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



int _gpfArgsParse(const char *input, const char *inputargf,
                char *target, void *inp_argptr, ...)
{
	va_list ap;
	void *argptr;

	va_start(ap, inp_argptr);
	argptr = va_arg(ap, void *);
	va_end(ap);

}	/* _gpfArgsParse */


void *_gpfGetLastArg(const char *fmt, ...)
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


int *_gpfCloseTarget(void *target)
{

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

}	/* _gpfNewHandle */


int _gpfDestroyHandle(gpf_handle_t hnd)
{


}	/* _gpfDestroyHandle */
