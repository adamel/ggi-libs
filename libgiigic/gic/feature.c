/* $Id: feature.c,v 1.12 2007/10/12 00:01:08 cegger Exp $
******************************************************************************

   LibGIC - Features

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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <ggi/internal/gic.h>
#include <ggi/internal/gic_debug.h>
#include <ggi/gg.h>

struct gic_feature *gicFeatureAllocate(struct gg_stem *stem, const char *name,
				const char *shortname)
{
	struct gic_feature *ret;

	ret = calloc(1, sizeof(struct gic_feature));
	if (ret != NULL) {
		ggstrlcpy(ret->name, name, GIC_NAMELEN);
		ggstrlcpy(ret->shortname, shortname, GIC_SHORTNAMELEN);
		ret->recognizers = NULL;
		ret->actions = NULL;
	}
	return ret;
}

void gicFeatureFree(struct gg_stem *stem, struct gic_feature * feature)
{
	free(feature);
}

int gicFeatureAttachRecognizer(struct gg_stem *stem,
			       struct gic_feature * feature,
			       struct gic_recognizer * reclist)
{
	struct gic_recognizer *listitem;

	reclist->next = NULL;

	if (feature->recognizers == NULL) {
		feature->recognizers = reclist;
		return 0;
	}

	for (listitem = feature->recognizers;
	     listitem->next; listitem = listitem->next) {
	}

	listitem->next = reclist;
	return 0;
}


int gicFeatureAttachRecognizerDriver(struct gg_stem *stem,
				     struct gic_feature * feature,
				     struct gic_recognizerdriver * driver,
				     void *privdata)
{
	struct gic_recognizer *listitem;

	listitem = calloc(1, sizeof(struct gic_recognizer));
	if (listitem == NULL)
		return GGI_ENOMEM;
	listitem->driver = driver;
	listitem->privdata = privdata;
	return gicFeatureAttachRecognizer(stem, feature, listitem);
}

#if 0				/* Defined, but unused */
static int gicFeatureDetachRecognizerdriver(struct gg_stem *stem,
					    struct gic_feature * feature,
					    struct gic_recognizerdriver *driver,
					    void *privdata)
{
	struct gic_recognizer *listitem, **last;

	for (listitem = *(last = &feature->recognizers);
	     listitem != NULL; listitem = *(last = &listitem->next)) {
		if (listitem->driver == driver &&
		    listitem->privdata == privdata) {
			*last = listitem->next;
			free(listitem);
			return 0;
		}
	}
	return GGI_ENOMATCH;
}
#endif

int gicFeatureDetachRecognizer(struct gg_stem *stem,
				struct gic_feature * feature,
				struct gic_recognizer * rec)
{
	struct gic_recognizer *listitem, **last = &feature->recognizers;

	for (listitem = feature->recognizers;
	     listitem != NULL;
	     last = &listitem->next, listitem = listitem->next) {

		if (listitem == rec) {
			*last = listitem->next;
			free(listitem);
			return 0;
		}
	}
	return GGI_ENOMATCH;
}

struct gic_recognizer *gicFeatureGetRecognizer(struct gg_stem *stem,
					struct gic_feature * feature,
					int number)
{
	struct gic_recognizer *listitem;

	for (listitem = feature->recognizers;
	     listitem != NULL; listitem = listitem->next) {
		if (number-- == 0)
			return listitem;
	}
	return NULL;
}

int gicFeatureNumRecognizers(struct gg_stem *stem, struct gic_feature * feature)
{
	int count = 0;
	struct gic_recognizer *listitem;

	for (listitem = feature->recognizers;
	     listitem != NULL; listitem = listitem->next) {
		count++;
	}
	return count;
}

int gicFeatureFindConflict(struct gg_stem *stem, struct gic_feature * feature,
			   struct gic_recognizer * rec,
			   struct gic_recognizer ** start_and_return)
{
	struct gic_recognizer *listitem;
	int rc;
	int have_seen = 0;

	if (*start_and_return == NULL)
		have_seen = 1;	/* Start condition. */

	for (listitem = feature->recognizers;
	     listitem != NULL; listitem = listitem->next) {
		if (have_seen
		    && (rc =
			gicRecognizerFindConflict(stem, rec, listitem))) {
			*start_and_return = listitem;
			return rc;
		}
		if (listitem == *start_and_return)
			have_seen = 1;
	}
	return 0;
}

int gicFeatureAttachAction(struct gg_stem *stem, struct gic_feature * feature,
			   gicfunc_action *action,
			   void *privdata, const char *name)
{
	struct gic_actionlist *listitem;

	listitem = calloc((size_t)(1), sizeof(struct gic_actionlist));
	if (listitem == NULL) {
		return GGI_ENOMEM;
	}

	listitem->next = feature->actions;
	listitem->action = action;
	listitem->privdata = privdata;
	listitem->name = name;
	feature->actions = listitem;

	return 0;
}

int gicFeatureDetachAction(struct gg_stem *stem, struct gic_feature * feature,
			   gicfunc_action *action,
			   void *privdata, const char *name)
{
	struct gic_actionlist *listitem, **last;

	for (listitem = *(last = &feature->actions);
	     listitem != NULL; listitem = *(last = &listitem->next)) {
		if (listitem->action == action
		    && listitem->privdata == privdata
		    && (listitem->name == name || name == NULL
			|| strcmp(listitem->name, name) == 0)) {
			*last = listitem->next;
			free(listitem);
			return 0;
		}
	}
	return GGI_ENOMATCH;
}

int gicFeatureActivate(struct gg_stem *stem, struct gic_feature * feature,
		       gic_state newstate, gic_flag flag, int recnum)
{
	struct gic_actionlist *listitem;

	/* Call all actions ... */
	for (listitem = feature->actions; listitem != NULL;
	     listitem = listitem->next) {
		listitem->action(stem, listitem, feature, newstate, flag,
				 recnum);
	}
	return 0;
}

int gicFeatureHandleEvent(struct gg_stem *stem, struct gic_feature * feature,
			  gii_event * event)
{
	struct gic_recognizer *listitem;
	int number;
	int rc = 0;

	/* Call all recognizers. If they want, THEY call FeatureActivate ... */
	for (listitem = feature->recognizers, number = 0;
	     listitem != NULL; listitem = listitem->next, number++) {
		if (listitem->driver->
		    check(stem, listitem, event, feature, number))
			rc++;
	}
	return rc;
}

int gicFeatureWrite(struct gg_stem *stem,
		struct gic_feature *feature, FILE *where)
{
	struct gic_recognizer *listitem;
	struct gic_actionlist *listitem2;

	fprintf(where, "gic:      Feature \"%s\" \"%s\"\n",
		feature->name, feature->shortname);

	for (listitem = feature->recognizers; listitem != NULL;
	     listitem = listitem->next) {
		gicRecognizerWrite(stem, listitem, where);
	}

	for (listitem2 = feature->actions; listitem2 != NULL;
	     listitem2 = listitem2->next) {
		gicActionWrite(stem, listitem2, where);
	}

	fprintf(where, "gic:      Feature END\n");

	return 0;
}

static void default_action(struct gg_stem *stem, struct gic_actionlist * action,
			   struct gic_feature * feature, int newstate,
			   gic_flag flag, int recnum)
{
	DPRINT_CORE
	    ("Warning: default_action called for action %s on feature %s.\n",
	     action->name, feature->name);
}

struct gic_feature *gicFeatureRead(struct gg_stem *stem, FILE * where)
{
	struct gic_feature *feature;
	char buffer[1024], *hlp, *hlp2;

	fgets(buffer, (int)sizeof(buffer), where);
	feature = NULL;

	if (0 == strncmp("gic:      Feature \"", buffer, (size_t)(19)) &&
	    (hlp = strchr(buffer + 19, '"'))) {
		*hlp = '\0';	/* Terminate string */
		if ((hlp = strchr(hlp + 1, '"')) &&
		    (hlp2 = strchr(hlp + 1, '"'))) {
			*hlp2 = '\0';
			feature =
			    gicFeatureAllocate(stem, buffer + 19, hlp + 1);
		}
		if (NULL == feature)
			return NULL;

		/* Attention: The last gicContextRead will fail, as it reads
		 * the gic:Head END. This is intended behaviour. It detects
		 * the end of the contexts.
		 */
		fgets(buffer, (int)sizeof(buffer), where);
		while (0 ==
		       strncmp("gic:        Recognizer \"", buffer, (size_t)(24))
		       && (hlp = strchr(buffer + 24, '"'))) {
			struct gic_recognizer *reclist;
			struct gic_recognizerdriver *rc;
			*hlp = '\0';

			rc = gicRecognizerDriverLookup(stem, buffer + 24);
			reclist = NULL;
			if (rc) {
				reclist = calloc(1, sizeof(struct gic_recognizer));
				if (reclist != NULL) {
					reclist->driver = rc;
					reclist->privdata = NULL;
					gicFeatureAttachRecognizer(stem,
								   feature,
								   reclist);
				}
			} else {
				DPRINT_CORE
				    ("Warning: unknown recognizer %s. Discarded.\n",
				     buffer + 24);
			}

			fgets(buffer, (int)sizeof(buffer), where);
			if (reclist &&
			    0 == strncmp("gic:          \"", buffer, (size_t)(15)) &&
			    (hlp = strchr(buffer + 15, '"'))) {
				*hlp = '\0';	/* Terminate string */
				rc->read_pvtdata(stem, reclist,
						 buffer + 15);
			}

			fgets(buffer, (int)sizeof(buffer), where);	/* Skip Recognizer END */
			fgets(buffer, (int)sizeof(buffer), where);	/* Read next entry */
		}
		while (0 == strncmp("gic:        Action \"", buffer, (size_t)(20)) &&
		       (hlp = strchr(buffer + 20, '"'))) {
			*hlp = '\0';	/* Terminate string */
			gicFeatureAttachAction(stem, feature,
					       default_action, NULL,
					       strdup(buffer + 20));

			fgets(buffer, (int)sizeof(buffer), where);	/* Skip Action END */
			fgets(buffer, (int)sizeof(buffer), where);	/* Read next entry */
		}

		return feature;
	}
	return NULL;
}

int gicFeatureMapActions(struct gg_stem *stem, struct gic_feature * feature,
			 struct gic_actionlist * actions)
{
	struct gic_actionlist *listitem;

	for (listitem = feature->actions; listitem != NULL;
	     listitem = listitem->next) {
		gicActionMapActions(stem, listitem, actions);
	}

	return 0;
}

int gicFeatureGetName(struct gg_stem *stem, struct gic_feature * feature,
		      char *string, size_t maxlen)
{
	ggstrlcpy(string, feature->name, maxlen);

	return 0;
}
