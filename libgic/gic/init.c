/* $Id: init.c,v 1.5 1999/02/22 00:16:14 becka Exp $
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

#include <ggi/internal/gic.h>

/* Global variables */
uint32                _gicDebugState = 0;
int                   _gicDebugSync = 0;
void                 *_gic_global_lock = NULL;

/* Static variables */
static int	 _gicLibIsUp = 0;

int key_init		(gic_handle_t hand);
int relmouse_init	(gic_handle_t hand);
int mousebutton_init	(gic_handle_t hand);
int cheat_init		(gic_handle_t hand);
int valuator_init	(gic_handle_t hand);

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

gic_handle	*gicOpen(const char *drivers,...)
{
	gic_handle *rc;
	
	rc=malloc(sizeof(gic_handle));
	if (rc) {
		rc->input  =NULL;
		rc->reclist=NULL;
		key_init(rc);
		relmouse_init(rc);
		mousebutton_init(rc);
		cheat_init(rc);
		valuator_init(rc);
	}
	return rc;
}

int	gicClose(gic_handle_t hand)
{
	free(hand);
	return 0;
}

int             gicInputRegister(gic_handle_t hand,gii_input_t inp)
{
	hand->input=inp;
	return 0;
}

