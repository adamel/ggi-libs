/* $Id: init.c,v 1.19 2004/09/15 18:32:42 cegger Exp $
 * lazy.h - (c) 1999 Andreas Beck   becka@ggi-project.org
 *
 *   This software is placed in the public domain and can be used freely
 *   for any purpose. It comes without any kind of warranty, either
 *   expressed or implied, including, but not limited to the implied
 *   warranties of merchantability or fitness for a particular purpose.
 *   Use it at your own risk. the author is not responsible for any damage
 *   or consequences raised by use or inability to use this program.
 */

#include <ggi/gic.h>
#include <ggi/gic-defs.h>

#define MAXRECOGNIZERS 32

typedef struct gicActionLazyData {

	gic_state	current;
	gic_state	pulse;
	
	gic_state	array[MAXRECOGNIZERS];
} gicActionLazyData;

GGIGICACTIONAPIFUNC void gicActionLazyAction(
	gic_handle_t hand,gic_actionlist *action,gic_feature *feature,
	gic_state newstate,gic_flag flag,int recnum);
GGIGICACTIONAPIFUNC gic_state gicActionLazyGetstate(gicActionLazyData *data);
GGIGICACTIONAPIFUNC void gicActionLazyReset(gicActionLazyData *data);
