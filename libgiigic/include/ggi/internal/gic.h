/* $Id: gic.h,v 1.9 2007/10/12 23:07:51 cegger Exp $
******************************************************************************

   LibGII internals
 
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

#ifndef _GGI_INTERNAL_GIC_H
#define _GGI_INTERNAL_GIC_H


#include <ggi/gic.h>
#include <ggi/gg-queue.h>
#include <ggi/internal/gic_structs.h>

#define RECOGNIZER_DRIVER_INIT(hand)		\
	GG_SLIST_INIT(&(hand)->reclist)
#define RECOGNIZER_DRIVER_INSERT(hand, elm)	\
	GG_SLIST_INSERT_HEAD(&(hand)->reclist, elm, next)
#define RECOGNIZER_DRIVER_REMOVE(hand, elm)	\
	GG_SLIST_REMOVE(&(hand)->reclist, elm, gic_recognizerlist, next)
#define RECOGNIZER_DRIVER_FOREACH(hand, elm)	\
	GG_SLIST_FOREACH(elm, &(hand)->reclist, next)

struct gic_recognizerlist {
	GG_SLIST_ENTRY(gic_recognizerlist) next;
	struct gic_recognizerdriver *driver;
	void *handle;
};

struct gic_handle {
	struct gg_module *input;
	GG_SLIST_HEAD(, gic_recognizerlist) reclist;
};

int _gicRecognizerDriverRegister(struct gic_handle *hand,
		struct gic_recognizerdriver *driver, void *handle);


#define GIC_HANDLE(stem) STEM_API_DATA(stem, (libgiigic), struct gic_handle *)
#define GIC_PRIV(stem) STEM_API_PRIV(stem, (libgiigic))

/*
 * Recognizerdrivers. The work-monkeys. The recognizers given in
 * gicOpen are automatically open.
 * But you might want to adjust that list.
 */

struct gic_recognizerdriver *gicRecognizerDriverLookup(struct gg_stem *stem,
							const char *name);


/*
 * Stage 5: Recognizers
 * the helper libraries that decide whether some event is matched.
 */
int gicRecognizerWrite(struct gg_stem *stem, struct gic_recognizer *recognizer,
			FILE *file);

GIIGICAPIFUNC int gicRecognizerTrainAdd(struct gg_stem *stem,
        struct gic_recognizer **recognizerlist, struct gic_recognizer *newone);
GIIGICAPIFUNC int gicRecognizerTrainMove(struct gg_stem *stem,
        struct gic_recognizer **recognizerlist, struct gic_recognizer *newone);
int gicRecognizerFindConflict(struct gg_stem *stem,
        struct gic_recognizer *recognizer, struct gic_recognizer *compare_to);

/*
 * Stage 5B: Actions
 * the functions called, when features get active
 */
int gicActionWrite(struct gg_stem *stem,
        struct gic_actionlist *aclist, FILE *where);
int gicActionMapActions(struct gg_stem *stem,
        struct gic_actionlist *aclist, struct gic_action actions[]);

/*
 * Stage 4: Features.
 * Features are individual "moves" that control something.
 * They can have multiple actions and recognizers attached.
 */

struct gic_feature *gicFeatureAllocate(struct gg_stem *stem,
        const char *name,const char *shortname);
int gicFeatureDetachRecognizer(struct gg_stem *stem,
        struct gic_feature *feature, struct gic_recognizer *recognizer);
int gicFeatureNumRecognizers(struct gg_stem *stem,
        struct gic_feature *feature);
int gicFeatureGetName(struct gg_stem *stem,
        struct gic_feature *feature, char *string, size_t maxlen);

int gicFeatureAttachAction(struct gg_stem *stem,
        struct gic_feature *feature, gicfunc_action *action,
        void *privdata, const char *name);

int gicFeatureWrite(struct gg_stem *stem,
        struct gic_feature *feature, FILE *file);
struct gic_feature *gicFeatureRead(struct gg_stem *stem,
        FILE *file);

int gicFeatureMapActions(struct gg_stem *stem,
        struct gic_feature *feature, struct gic_action actions[]);
int gicFeatureFindConflict(struct gg_stem *stem,
        struct gic_feature *feature, struct gic_recognizer *rec,
        struct gic_recognizer **start_and_return);

/* "Fake" a feature activation. Pretty much like a SendEvent.
 */
GIIGICAPIFUNC int gicFeatureActivate(struct gg_stem *stem,
        struct gic_feature *feature, gic_state newstate,
        gic_flag flag, int recnum);

/* Check for a feature activation. Tries all recognizers. RC is number of
 * activations, i.e. zero for an unmatched event.
 */
int gicFeatureHandleEvent(struct gg_stem *stem,
        struct gic_feature *feature, gii_event *event);


/*
 * Stage 3: Controls.
 * Contexts contain all "Features" that make up a given set like all things
 * you might need to do for navigating a menu.
 */

int gicControlWrite(struct gg_stem *stem,
        struct gic_control *control, FILE *file);
struct gic_control *gicControlRead(struct gg_stem *stem,
        FILE *file);
struct gic_feature *gicControlGetFeature(struct gg_stem *stem,
        struct gic_control *context, int number);
int gicControlNumFeatures(struct gg_stem *stem,
        struct gic_control *context);
int gicControlGetName(struct gg_stem *stem,
        struct gic_control *control, char *string, size_t maxlen);
int gicControlMapActions(struct gg_stem *stem,
        struct gic_control *control, struct gic_action actions[]);
int gicControlFindConflict(struct gg_stem *stem,
	struct gic_control *control, struct gic_recognizer *feature,
	struct gic_recognizer **start_and_return,
	struct gic_feature **optional); 



/* Check for a control activation. Loops through all features.
 * RC is number of total activations, i.e. zero for an unmatched event.
 */
GIIGICAPIFUNC int gicControlHandleEvent(struct gg_stem *stem,
        struct gic_control *control, gii_event *event);


/*
 * Stage 2: Contexts.
 * Contexts describe _all_ "Controls" that are applicable in a given state of
 * an application.
 */
struct gic_control *gicContextGetControl(struct gg_stem *stem,
        struct gic_context *context, int number);
int gicContextNumControls(struct gg_stem *stem,
        struct gic_context *context);
int gicContextWrite(struct gg_stem *stem,
        struct gic_context *context, FILE *file);
struct gic_context *gicContextRead(struct gg_stem *stem,
        FILE *file);
int gicContextMapActions(struct gg_stem *stem,
        struct gic_context *context, struct gic_action actions[]);
int gicContextGetName(struct gg_stem *stem,
        struct gic_context *context, char *string, size_t maxlen);

/*
 * Stage 1: Heads.
 * This is a convenience structure that can be used to group contexts.
 * There are some convenience functions that will load/restore complete heads
 * allowing to save configuration with a single call.
 */

struct gic_context *gicHeadGetContext(struct gg_stem *stem,
        struct gic_head *head, int number);
int gicHeadNumContexts(struct gg_stem *stem,
        struct gic_head *head);


#endif /* _GGI_INTERNAL_GIC_H */
