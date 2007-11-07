/* $Id: action.c,v 1.7 2007/10/12 00:01:08 cegger Exp $
******************************************************************************

   LibGIC - Actions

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

#include <string.h>

#include <ggi/internal/gic.h>


const char *gicActionGetName(struct gg_stem *stem, struct gic_action *ac)
{
	return ac->name;
}

void *gicActionGetData(struct gg_stem *stem, struct gic_action *ac)
{
	return ac->privdata;
}


int gicActionWrite(struct gg_stem *stem,
	struct gic_actionlist *aclist, FILE *where)
{
	fprintf(where, "gic:        Action \"%s\"\n",
		gicActionGetName(stem, &aclist->action));
	fprintf(where, "gic:        Action END\n");
	return 0;
}

int gicActionMapActions(struct gg_stem *stem, struct gic_actionlist * myact,
			struct gic_action actions[])
{
	for (; gicActionGetName(stem, actions); actions++) {
		if (gicActionGetName(stem, actions) == gicActionGetName(stem, &myact->action) ||
		    strcmp(gicActionGetName(stem, actions), gicActionGetName(stem, &myact->action)) == 0) {
			myact->action.func_action = actions->func_action;
			myact->action.privdata = actions->privdata;
			return 0;
		}
	}
	return GGI_ENOMATCH;
}

