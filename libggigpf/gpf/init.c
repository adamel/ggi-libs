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

#include <ggi/internal/gpf.h>
#include <ggi/gg.h> /* We use LibGG to manage config files */
#include "config.h"


void	*_gpfConfigHandle  = NULL;

/* Static variables 
 */
static int 	 _gpfLibIsUp       = 0;
static char      _gpfconfstub[512] = GPFCONFFILE;
static char     *_gpfconffile      = _gpfconfstub+GPFTAGLEN;


/* Initialize the library
 */
int gpfInit(void)
{
	int err;

	_gpfLibIsUp++;
	if (_gpfLibIsUp > 1) return 0; /* Initialize only at first call. */

	err = ggLoadConfig(_gpfconffile, &_gpfConfigHandle);
	if (err != GGI_OK) {
		fprintf(stderr,"LibGPF: couldn't open %s\n", _gpfconffile);
		_gpfLibIsUp--;
		return err;
	}	/* if */

	return 0;
}	/* gpfInit */


/* Deinitialize the extension
 */
int gpfExit(void)
{
	if (!_gpfLibIsUp) return -1;

	if (_gpfLibIsUp > 1) {
		/* Exit only at last call */
		_gpfLibIsUp--;
		return 0;
	}	/* if */
	
	ggFreeConfig(_gpfConfigHandle);
	_gpfLibIsUp = 0;

	return 0;
}	/* gpfExit */


/* This should be included by exactly _one_ file in each library. */
#include <ggi/internal/ggilibinit.h>
