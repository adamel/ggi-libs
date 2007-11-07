/* $Id: context.c,v 1.13 2007/10/12 23:17:02 cegger Exp $
******************************************************************************

   LibGIC - Contexts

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


static struct gic_context *gicContextAllocate(struct gg_stem *stem,
						const char *name)
{
	struct gic_context *ret;

	ret = calloc(1, sizeof(struct gic_context));
	if (ret != NULL) {
		ggstrlcpy(ret->name, name, GIC_NAMELEN);
		CONTEXT_CONTROL_INIT(ret);
	}
	return ret;
}

static void gicContextFree(struct gg_stem *stem,
			struct gic_context *context)
{
	free(context);
}

static int gicContextAttachControl(struct gg_stem *stem,
				struct gic_context *context,
				struct gic_control *control)
{
	struct gic_controllist *cur;

	cur = calloc(1, sizeof(struct gic_controllist));
	if (cur == NULL) {
		return GGI_ENOMEM;
	}

	cur->control = control;
	CONTEXT_CONTROL_INSERT(context, cur);
	return 0;
}

static int gicContextDetachControl(struct gg_stem *stem,
				struct gic_context *context,
				struct gic_control * control)
{
	struct gic_controllist *listitem;

	CONTEXT_CONTROL_FOREACH(context, listitem) {
		if (listitem->control == control) {
			CONTEXT_CONTROL_REMOVE(context, listitem);
			free(listitem);
			return 0;
		}
	}
	return GGI_ENOMATCH;
}

static struct gic_control *gicContextLookupControl(struct gg_stem *stem,
				     struct gic_context *context,
				     const char *name)
{
	struct gic_controllist *listitem;

	CONTEXT_CONTROL_FOREACH(context, listitem) {
		if (0 == strcmp(listitem->control->name, name)) {
			return listitem->control;
		}
	}
	return NULL;
}

struct gic_control *gicContextGetControl(struct gg_stem *stem,
				struct gic_context *context,
				int number)
{
	struct gic_controllist *listitem;

	CONTEXT_CONTROL_FOREACH(context, listitem) {
		if (number-- == 0)
			return listitem->control;
	}
	return NULL;
}

int gicContextNumControls(struct gg_stem *stem, struct gic_context *context)
{
	int count = 0;
	struct gic_controllist *listitem;

	CONTEXT_CONTROL_FOREACH(context, listitem) {
		count++;
	}
	return count;
}

int gicContextHandleEvent(struct gg_stem *stem, struct gic_context *context,
			  gii_event * event)
{
	struct gic_controllist *listitem;
	int rc = 0;

	/* Check all features ... */
	CONTEXT_CONTROL_FOREACH(context, listitem) {
		rc += gicControlHandleEvent(stem, listitem->control, event);
	}
	return rc;
}

int gicContextWrite(struct gg_stem *stem,
		struct gic_context *context, FILE * where)
{
	struct gic_controllist *listitem;
	int rc;

	rc = fprintf(where, "gic:  Context \"%s\"\n", context->name);
	if (rc < 0) return rc;

	CONTEXT_CONTROL_FOREACH(context, listitem) {
		gicControlWrite(stem, listitem->control, where);
	}
	rc = fprintf(where, "gic:  Context END\n");
	if (rc < 0) return rc;

	return 0;
}

struct gic_context *gicContextRead(struct gg_stem *stem, FILE * where)
{
	struct gic_context *context;
	struct gic_control *control;
	char buffer[1024], *hlp;

	fgets(buffer, (int)sizeof(buffer), where);
	if (0 == strncmp("gic:  Context \"", buffer, (size_t)(15)) &&
	    (hlp = strchr(buffer + 15, '"'))) {
		*hlp = '\0';	/* Terminate string */
		context = gicContextAllocate(stem, buffer + 15);
		if (NULL == context)
			return NULL;

		/* Attention: The last gicControlRead will fail, as it reads
		 * the gic:  Context END. This is intended behaviour. It detects
		 * the end of the controls.
		 */
		while ((control = gicControlRead(stem, where)))
			gicContextAttachControl(stem, context, control);

		return context;
	}
	return NULL;
}

int gicContextMapActions(struct gg_stem *stem, struct gic_context *context,
			 struct gic_action actions[])
{
	struct gic_controllist *listitem;

	CONTEXT_CONTROL_FOREACH(context, listitem) {
		gicControlMapActions(stem, listitem->control, actions);
	}

	return 0;
}

static int gicContextFindConflict(struct gg_stem *stem,
				struct gic_context *context,
				struct gic_recognizer *rec,
				struct gic_recognizer **start_and_return,
				struct gic_feature **optional)
{
	int rc;
	struct gic_controllist *listitem;

	CONTEXT_CONTROL_FOREACH(context, listitem) {
		rc = gicControlFindConflict(stem, listitem->control, rec,
					    start_and_return, optional);
		if (rc) {
			return rc;
		}
	}
	return 0;
}

int gicContextGetName(struct gg_stem *stem,
			struct gic_context *context,
			char *string, size_t maxlen)
{
	ggstrlcpy(string, context->name, maxlen);

	return 0;
}
