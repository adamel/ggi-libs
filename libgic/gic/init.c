/* $Id: init.c,v 1.4 1999/02/17 00:21:01 marcus Exp $
******************************************************************************

   LibGIC - Init/Exit functions

   Copyright (C) 1999 Andreas Beck	[becka@ggi-project.org]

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

#include <stdlib.h>

#include <ggi/gic.h>
#include <ggi/internal/gic_debug.h>

/* Global variables */
uint32                _gicDebugState = 0;
int                   _gicDebugSync = 0;
void                 *_gic_global_lock = NULL;

/* Static variables */
static int	 _gicLibIsUp = 0;

int key_init(void);
int relmouse_init(void);
int mousebutton_init(void);
int cheat_init(void);
int valuator_init(void);

int gicInit(void)
{
	char *str;
	if (_gicLibIsUp > 0) {
		/* Initialize only at first call. */
		_gicLibIsUp++;
		return 0;
	}

	str = getenv("GIC_DEBUG");
	if (str != NULL) {
		_gicDebugState = atoi(str);
		GICDPRINT_CORE("Debugging=%d\n", _gicDebugState);
	}
	str = getenv("GIC_DEBUGSYNC");
	if (str != NULL) {
		_gicDebugSync = 1;
	}

	key_init();
	relmouse_init();
	mousebutton_init();
	cheat_init();
	valuator_init();

	_gicLibIsUp++;
	return 0;
}

int gicExit(void)
{
	if (!_gicLibIsUp) return GGI_ENOTALLOC;

	_gicLibIsUp--;
	if (_gicLibIsUp > 0) {
		return _gicLibIsUp;
	}

	return 0;
}


