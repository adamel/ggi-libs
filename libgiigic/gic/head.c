/* $Id: head.c,v 1.7 2007/04/09 10:52:30 cegger Exp $
******************************************************************************

   LibGIC - Heads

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
#include <ggi/gg.h>


struct gic_head *gicHeadAllocate(struct gg_stem *stem, const char *name)
{
	struct gic_head *ret;

	ret = calloc(1, sizeof(struct gic_head));
	if (ret != NULL) {
		ggstrlcpy(ret->name, name, (size_t)(65));
		ret->contexts = NULL;
	}
	return ret;
}

void gicHeadFree(struct gg_stem *stem, struct gic_head * head)
{
	free(head);
}

int gicHeadAttachContext(struct gg_stem *stem, struct gic_head * head,
			 struct gic_context * context)
{
	struct gic_contextlist *listitem, *cur;

	cur = calloc((size_t)(1), sizeof(struct gic_contextlist));
	if (cur == NULL) {
		return GGI_ENOMEM;
	}

	cur->next = NULL;
	cur->context = context;

	if (head->contexts == NULL) {
		head->contexts = cur;
		return 0;
	}

	for (listitem = head->contexts;
	     listitem->next; listitem = listitem->next) {
	}

	listitem->next = cur;
	return 0;
}

int gicHeadDetachContext(struct gg_stem *stem, struct gic_head * head,
			 struct gic_context * context)
{
	struct gic_contextlist *listitem, **last;

	for (listitem = head->contexts, last = &head->contexts;
	     listitem != NULL; listitem = *(last = &listitem->next)) {
		if (listitem->context == context) {
			*last = listitem->next;
			free(listitem);
			return 0;
		}
	}
	return GGI_ENOMATCH;
}

struct gic_context *gicHeadLookupContext(struct gg_stem *stem,
				struct gic_head * head,
				const char *name)
{
	struct gic_contextlist *listitem;

	for (listitem = head->contexts;
	     listitem != NULL; listitem = listitem->next) {
		if (0 == strcmp(listitem->context->name, name)) {
			return listitem->context;
		}
	}
	return NULL;
}

struct gic_context *gicHeadGetContext(struct gg_stem *stem,
				struct gic_head * head,
				int number)
{
	struct gic_contextlist *listitem;

	for (listitem = head->contexts;
	     listitem != NULL; listitem = listitem->next) {
		if (number-- == 0)
			return listitem->context;
	}
	return NULL;
}

int gicHeadNumContexts(struct gg_stem *stem, struct gic_head * head)
{
	int count = 0;
	struct gic_contextlist *listitem;

	for (listitem = head->contexts;
	     listitem != NULL; listitem = listitem->next) {
		count++;
	}
	return count;
}

int gicHeadWrite(struct gg_stem *stem, struct gic_head * head, FILE * where)
{
	struct gic_contextlist *listitem;
	int rc;

	rc = fprintf(where, "gic:Head \"%s\"\n", head->name);
	if (rc < 0) return rc;
	for (listitem = head->contexts; listitem != NULL;
	     listitem = listitem->next)
	{
		rc = gicContextWrite(stem, listitem->context, where);
		if (rc < 0) return rc;
	}
	rc = fprintf(where, "gic:Head END\n");
	if (rc < 0) return rc;

	return 0;
}

struct gic_head *gicHeadRead(struct gg_stem *stem, FILE * where)
{
	struct gic_context *context;
	struct gic_head *head;
	char buffer[1024], *hlp;

	fgets(buffer, (int)sizeof(buffer), where);
	if (0 == strncmp("gic:Head \"", buffer, (size_t)(10)) &&
	    (hlp = strchr(buffer + 10, '"'))) {
		*hlp = '\0';	/* Terminate string */
		head = gicHeadAllocate(stem, buffer + 10);
		if (head == NULL)
			return NULL;

		/* Attention: The last gicContextRead will fail, as it reads
		 * the gic:Head END. This is intended behaviour. It detects
		 * the end of the contexts.
		 */
		while ((context = gicContextRead(stem, where)))
			gicHeadAttachContext(stem, head, context);

		return head;
	}
	return NULL;
}

int gicHeadMapActions(struct gg_stem *stem, struct gic_head * head,
		      struct gic_actionlist * actions)
{
	struct gic_contextlist *listitem;

	for (listitem = head->contexts; listitem != NULL;
	     listitem = listitem->next) {
		gicContextMapActions(stem, listitem->context, actions);
	}

	return 0;
}
