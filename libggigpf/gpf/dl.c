/*
   ******************************************************************************

   LIBGPF: dynamic loading

   Copyright (C) 2000 Christoph Egger   [Christoph_Egger@t-online.de]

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
#include <ggi/internal/dl.h>
#include <ggi/internal/module.h>
#include <ggi/gg.h>



/* Open the dynamic libary requested
 */
int _gpfLoadDL(const char *filename, int type, struct _gpf_dlhandle **dlh)
{
	struct _gpf_dlhandle hand;

	GPFDPRINT_LIBS("_gpfLoadDL(\"%s\", 0x%x) called \n", filename, type);


	if (type & GPF_DLTYPE_GLOBAL) {
		hand.handle = ggMLoadModule(_gpfConfigHandle, filename, NULL, GG_MODULE_GLOBAL);
	} else {
		hand.handle = ggMLoadModule(_gpfConfigHandle, filename, NULL, 0);
	}	/* if */

	GPFDPRINT_LIBS("hand.handle=%p\n", hand.handle);
	if (hand.handle == NULL) {
		GPFDPRINT_LIBS("Error loading module %s\n", filename);
		return GGI_ENOFILE;
	}	/* if */


	/* Get pointers */
	hand.open = ggGetSymbolAddress(hand.handle, GPF_DLOPEN_SYM);
	LIB_ASSERT(hand.open != NULL);
	hand.close = ggGetSymbolAddress(hand.handle, GPF_DLCLOSE_SYM);
	LIB_ASSERT(hand.close != NULL);

	if (hand.open == NULL || hand.close == NULL) {
		ggFreeModule(hand.handle);
		return GGI_ENOFUNC;
	}	/* if */


	GPFDPRINT_LIBS("hand.open = %p\n", hand.open);
	GPFDPRINT_LIBS("hand.close = %p\n", hand.close);


	*dlh = malloc(sizeof(**dlh));
	if (*dlh == NULL) {
		ggFreeModule(hand.handle);
		return GGI_ENOMEM;
	}
	memcpy(*dlh, &hand, sizeof(struct _gpf_dlhandle));

	return 0;
}	/* _gpfLoadDL */


int _gpfCloseDL(struct _gpf_dlhandle *hand)
{
	LIB_ASSERT(hand != NULL);
	LIB_ASSERT(hand->handle != NULL);

	ggFreeModule(hand->handle);
	free(hand);

	return 0;
}	/* _gpfCloseDL */
