/* $Id: gic_aclib_lazy.h,v 1.4 2007/04/09 10:52:31 cegger Exp $
 * lazy.h - (c) 1999 Andreas Beck   becka@ggi-project.org
 *
 *   This software is placed in the public domain and can be used freely
 *   for any purpose. It comes without any kind of warranty, either
 *   expressed or implied, including, but not limited to the implied
 *   warranties of merchantability or fitness for a particular purpose.
 *   Use it at your own risk. the author is not responsible for any damage
 *   or consequences raised by use or inability to use this program.
 */

#ifndef _GGI_GIC_ACLIB_LAZY_H
#define _GGI_GIC_ACLIB_LAZY_H

#include <ggi/gic.h>

#define MAXRECOGNIZERS 32

struct gicAclibLazyData {

	gic_state	current;
	gic_state	pulse;
	
	gic_state	array[MAXRECOGNIZERS];
};

void gicAclibLazyAction(struct gg_stem *stem, struct gic_actionlist *action,
			struct gic_feature *feature, gic_state newstate,
			gic_flag flag, int recnum);
gic_state gicAclibLazyGetstate(struct gicAclibLazyData *data);
void gicAclibLazyReset(struct gicAclibLazyData *data);

#endif /* _GGI_GIC_ACLIB_LAZY_H */
