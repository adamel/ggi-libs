/* $Id: gic-defs.h,v 1.1 2004/05/07 11:49:23 pekberg Exp $
******************************************************************************

   LibGPF API header file
 
   Copyright (C) 2004      Peter Ekberg		[peda@lysator.liu.se]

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

#ifndef _GGI_GPF_DEFS_H
#define _GGI_GPF_DEFS_H

#include <ggi/system.h>


#ifdef BUILDING_LIBGPF
# define GGIGPFAPIFUNC EXPORTFUNC
# define GGIGPFAPIVAR  EXPORTVAR
#else
# define GGIGPFAPIFUNC IMPORTFUNC
# define GGIGPFAPIVAR  IMPORTVAR
#endif

#ifdef BUILDING_LIBGPFACTION
# define GGIGPFACTIONAPIFUNC EXPORTFUNC
# define GGIGPFACTIONAPIVAR  EXPORTVAR
#else
# define GGIGPFACTIONAPIFUNC IMPORTFUNC
# define GGIGPFACTIONAPIVAR  IMPORTVAR
#endif

#endif /* _GGI_GPF_DEFS_H */
