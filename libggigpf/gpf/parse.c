/*
 ******************************************************************************

 LIBGPF: parse functions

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
#include <string.h>
#include <stdarg.h>


int _gpfParseArgs(const char *args, void **argptr, ...)
{
	va_list ap;
	char *fmt;
	void *ptr;
	char *str, *argptr_s;

	va_start(ap, argptr);

	for (fmt = (char *)args; *fmt; fmt++) {
		if (fmt[0] != '%') continue;
		if (!fmt[1]) continue;

		switch (fmt[1]) {
		case '%': continue;
		case 'p':	/* pointer */
			ptr = va_arg(ap, void *);
			memcpy(ptr, argptr[0], sizeof(void *));
			argptr[0] += sizeof(void *);
			continue;

		case 's':	/* string */
			str = va_arg(ap, char *);
			argptr_s = (char *)argptr[0];
			do {
				*str = *argptr_s;
				argptr_s++;
				str++;
			} while (*str);

			argptr_s++;
			argptr[0] = (void *)argptr_s;
			continue;
		}	/* switch */
	}	/* for */

	va_end(ap);

	return GGI_OK;
}	/* _gpfParseArgs */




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




int _gpfParseProtocol(const char *argf, void *argptr,
		char *protocol, char *proto_argf, void **proto_argptr)
{
	char *str;

	LIB_ASSERT(protocol != NULL);
	LIB_ASSERT(proto_argf != NULL);
	LIB_ASSERT(proto_argptr != NULL);


	GPFDPRINT_CORE("%s:%s:%i: Parse Protocol (argf: %s)\n",
			DEBUG_INFO, argf);


	do {
		if (argf != NULL) {
			str = strchr(argf, ':');
		}	/* if */

		if (argf == NULL || str == NULL) {
			/* default protocol */
			strcpy(protocol, "target");
			break;
		} 	/* if */

		if (str[0] == '/') {
			/* protocol identified */
			memcpy(protocol, argf, str - argf - 1);
			str[0] = '\0';
			str++;		

			GPFDPRINT_CORE("%s:%s:%i: Protocol (%s, %s)\n",
				DEBUG_INFO, protocol[0], argf);
		}	/* if */

	} while (0);

	if (argf != NULL) {
		memcpy(proto_argf, argf, strlen(argf) + 1);
	}	/* if */

	proto_argptr[0] = (argptr != NULL) ? argptr : NULL;

	return GGI_OK;
}	/* _gpfParseProtocol */
