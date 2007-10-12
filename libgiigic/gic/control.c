/* $Id: control.c,v 1.10 2007/10/12 00:01:08 cegger Exp $
******************************************************************************

   LibGIC - Controls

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
#include <string.h>

#include <ggi/internal/gic.h>
#include <ggi/gg.h>


struct gic_control *gicControlAllocate(struct gg_stem *stem, const char *name,
				const char *shortname)
{
	struct gic_control *ret;

	ret = calloc(1, sizeof(struct gic_control));
	if (ret != NULL) {
		ggstrlcpy(ret->name, name, GIC_NAMELEN);
		ggstrlcpy(ret->shortname, shortname, GIC_SHORTNAMELEN);
		ret->features = NULL;
	}
	return ret;
}

void gicControlFree(struct gg_stem *stem, struct gic_control * control)
{
	free(control);
}

int gicControlAttachFeature(struct gg_stem *stem, struct gic_control * control,
			    struct gic_feature * feature)
{
	struct gic_featurelist *listitem, *cur;

	cur = calloc(1, sizeof(struct gic_featurelist));
	if (cur == NULL) {
		return GGI_ENOMEM;
	}

	cur->next = NULL;
	cur->feature = feature;

	if (control->features == NULL) {
		control->features = cur;
		return 0;
	}

	for (listitem = control->features;
	     listitem->next; listitem = listitem->next) {
	}

	listitem->next = cur;
	return 0;
}

int gicControlDetachFeature(struct gg_stem *stem, struct gic_control * control,
			    struct gic_feature * feature)
{
	struct gic_featurelist *listitem, **last;

	for (listitem = *(last = &control->features);
	     listitem != NULL; listitem = *(last = &listitem->next)) {
		if (listitem->feature == feature) {
			*last = listitem->next;
			free(listitem);
			return 0;
		}
	}
	return GGI_ENOMATCH;
}

struct gic_feature *gicControlLookupFeature(struct gg_stem *stem,
				     struct gic_control * control,
				     const char *name)
{
	struct gic_featurelist *listitem;

	for (listitem = control->features;
	     listitem != NULL; listitem = listitem->next) {
		if (0 == strcmp(listitem->feature->name, name)) {
			return listitem->feature;
		}
	}
	return NULL;
}

struct gic_feature *gicControlGetFeature(struct gg_stem *stem,
				struct gic_control *control,
				int number)
{
	struct gic_featurelist *listitem;

	for (listitem = control->features;
	     listitem != NULL; listitem = listitem->next) {
		if (number-- == 0)
			return listitem->feature;
	}
	return NULL;
}

int gicControlNumFeatures(struct gg_stem *stem, struct gic_control * control)
{
	int count = 0;
	struct gic_featurelist *listitem;

	for (listitem = control->features;
	     listitem != NULL; listitem = listitem->next) {
		count++;
	}
	return count;
}

int gicControlHandleEvent(struct gg_stem *stem, struct gic_control * control,
			  gii_event * event)
{
	struct gic_featurelist *listitem;
	int rc = 0;

	/* Check all features ... */
	for (listitem = control->features; listitem != NULL;
	     listitem = listitem->next) {
		rc +=
		    gicFeatureHandleEvent(stem, listitem->feature, event);
	}
	return rc;
}

int gicControlWrite(struct gg_stem *stem, struct gic_control *control,
		FILE *where)
{
	struct gic_featurelist *listitem;

	fprintf(where, "gic:    Control \"%s\" \"%s\"\n",
		control->name, control->shortname);
	for (listitem = control->features; listitem != NULL;
	     listitem = listitem->next) {
		gicFeatureWrite(stem, listitem->feature, where);
	}
	fprintf(where, "gic:    Control END\n");

	return 0;
}

struct gic_control *gicControlRead(struct gg_stem *stem, FILE * where)
{
	struct gic_control *control;
	struct gic_feature *feature;
	char buffer[1024], *hlp, *hlp2;

	fgets(buffer, (int)sizeof(buffer), where);
	control = NULL;

	if (0 == strncmp("gic:    Control \"", buffer, (size_t)(17)) &&
	    (hlp = strchr(buffer + 17, '"'))) {
		*hlp = '\0';	/* Terminate string */
		if ((hlp = strchr(hlp + 1, '"')) &&
		    (hlp2 = strchr(hlp + 1, '"'))) {
			*hlp2 = '\0';
			control =
			    gicControlAllocate(stem, buffer + 17, hlp + 1);
		}
		if (NULL == control)
			return NULL;

		/* Attention: The last gicContextRead will fail, as it reads
		 * the gic:Head END. This is intended behaviour. It detects
		 * the end of the contexts.
		 */
		while ((feature = gicFeatureRead(stem, where)))
			gicControlAttachFeature(stem, control, feature);

		return control;
	}
	return NULL;
}

int gicControlMapActions(struct gg_stem *stem, struct gic_control * control,
			 struct gic_actionlist * actions)
{
	struct gic_featurelist *listitem;

	for (listitem = control->features; listitem != NULL;
	     listitem = listitem->next) {
		gicFeatureMapActions(stem, listitem->feature, actions);
	}

	return 0;
}

int gicControlFindConflict(struct gg_stem *stem, struct gic_control * control,
			   struct gic_recognizer * rec,
			   struct gic_recognizer ** start_and_return,
			   struct gic_feature ** optional)
{
	struct gic_featurelist *listitem;
	int rc;

	for (listitem = control->features; listitem != NULL;
	     listitem = listitem->next) {
		if ((rc =
		     gicFeatureFindConflict(stem, listitem->feature, rec,
					    start_and_return))) {
			if (optional)
				*optional = listitem->feature;
			return rc;
		}
	}
	return 0;
}

int gicControlGetName(struct gg_stem *stem, struct gic_control * control,
		      char *string, size_t maxlen)
{
	ggstrlcpy(string, control->name, maxlen);

	return 0;
}
