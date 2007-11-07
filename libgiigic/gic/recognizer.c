/* $Id: recognizer.c,v 1.15 2007/10/13 00:54:58 cegger Exp $
******************************************************************************

   LibGIC - Recognizers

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

#include <ggi/gg.h>
#include <ggi/internal/gic.h>
#include <ggi/internal/gic_debug.h>

int _gicRecognizerDriverRegister(struct gic_handle *hand,
				 struct gic_recognizerdriver * driver,
				 void *handle)
{
	struct gic_recognizerlist *listitem;

	listitem = calloc(1, sizeof(struct gic_recognizer));
	if (listitem == NULL)
		return GGI_ENOMEM;

	listitem->handle = handle;
	listitem->driver = driver;

	RECOGNIZER_DRIVER_INSERT(hand, listitem);
	return 0;
}

int gicRecognizerDriverRegister(struct gg_stem *stem,
				struct gic_recognizerdriver * driver)
{
	struct gic_handle *hnd = GIC_HANDLE(stem);

	LIB_ASSERT(hnd != NULL, "! invalid gic handle");

	return _gicRecognizerDriverRegister(hnd, driver, NULL);
}

int gicRecognizerDriverUnregister(struct gg_stem *stem,
				  struct gic_recognizerdriver * driver)
{
	struct gic_handle *hnd;
	struct gic_recognizerlist *listitem;

	hnd = GIC_HANDLE(stem);
	LIB_ASSERT(hnd != NULL, "! invalid gic handle");

	RECOGNIZER_DRIVER_FOREACH(hnd, listitem) {
		if (listitem->driver == driver) {
			RECOGNIZER_DRIVER_REMOVE(hnd, listitem);

			if (listitem->handle)
				ggDelScope(listitem->handle);

			free(listitem);
			return 0;
		}
	}
	return GGI_ENOMATCH;
}

struct gic_recognizerdriver *gicRecognizerDriverLookup(struct gg_stem *stem,
						const char *name)
{
	struct gic_handle *hnd;
	struct gic_recognizerlist *listitem;

	hnd = GIC_HANDLE(stem);
	LIB_ASSERT(hnd != NULL, "! invalid gic handle");

	RECOGNIZER_DRIVER_FOREACH(hnd, listitem) {
		if (0 == strcmp(listitem->driver->drivername, name)) {
			return listitem->driver;
		}
	}
	return NULL;
}

int gicRecognizerWrite(struct gg_stem *stem, struct gic_recognizer * recognizer,
		       FILE * where)
{
	char buffer[1024];
	fprintf(where, "gic:        Recognizer \"%s\"\n",
		recognizer->driver->drivername);
	recognizer->driver->write_pvtdata(stem, recognizer, buffer,
					  (int)sizeof(buffer));
	fprintf(where, "gic:          \"%s\"\n", buffer);
	fprintf(where, "gic:        Recognizer END\n");

	return 0;
}

int gicRecognizerTrain(struct gg_stem *stem,
			struct gic_recognizer ** recognizerlist,
		       gii_event * event)
{
	struct gic_handle *hnd;
	struct gic_recognizer *listitem, *lastitem;
	struct gic_recognizerlist *listitem2;
	int rc = 0;
	int rc1;

	hnd = GIC_HANDLE(stem);
	LIB_ASSERT(hnd != NULL, "! invalid gic handle");

	if (event == NULL) {	/* Start a new training sequence. */

		for (listitem = *recognizerlist; listitem != NULL;) {
			if (listitem->privdata)
				free(listitem->privdata);
			lastitem = listitem;
			listitem = GG_SIMPLEQ_NEXT(listitem, next);
			free(lastitem);
		}
		*recognizerlist = NULL;
	}
	RECOGNIZER_DRIVER_FOREACH(hnd, listitem2) {
		rc1 = listitem2->driver->train(stem, recognizerlist, event);
		if (rc1 < 0)
			return rc1;
		else
			rc += rc1;
	}
	return rc;
}

int gicRecognizerTrainAdd(struct gg_stem *stem,
			  struct gic_recognizer ** recognizerlist,
			  struct gic_recognizer * newone)
{
	struct gic_recognizer *listitem, **last;

	for (listitem = *(last = recognizerlist);
	     listitem != NULL;
	     listitem = *(last = &(GG_SIMPLEQ_NEXT(listitem, next))))
	{
		if (listitem->confidence < newone->confidence) {
			*last = newone;
			GG_SIMPLEQ_NEXT(newone, next) = listitem;
			return 0;
		}
	}
	*last = newone;
	GG_SIMPLEQ_NEXT(newone, next) = NULL;
	return 0;
}

int gicRecognizerTrainMove(struct gg_stem *stem,
			   struct gic_recognizer ** recognizerlist,
			   struct gic_recognizer * theone)
{
	struct gic_recognizer *listitem, **last;

	for (listitem = *(last = recognizerlist);
	     listitem != NULL;
	     listitem = *(last = &(GG_SIMPLEQ_NEXT(listitem, next))))
	{
		if (listitem == theone) {
			*last = GG_SIMPLEQ_NEXT(theone, next);
			return gicRecognizerTrainAdd(stem, recognizerlist,
						     theone);
		}
	}
	return GGI_ENOMATCH;
}

int gicRecognizerFindConflict(struct gg_stem *stem,
			      struct gic_recognizer * recognizer,
			      struct gic_recognizer * compare_to)
{
	return recognizer->driver->check_conflict(stem, recognizer,
						  compare_to);
}

int gicRecognizerGetName(struct gg_stem *stem,
			 struct gic_recognizer *recognizer,
			 char *string, size_t maxlen)
{
	return recognizer->driver->get_name(stem, recognizer, string,
					    maxlen);
}

struct gic_recognizer *gicRecognizerGetNext(struct gg_stem *stem,
			struct gic_recognizer *recognizer)
{
	return GG_SIMPLEQ_NEXT(recognizer, next);
}

int gicRecognizerGetOpposite(struct gg_stem *stem,
			     struct gic_recognizer * recognizer,
			     struct gic_recognizer ** opposite)
{
	return recognizer->driver->get_opposite(stem, recognizer,
						opposite);
}
