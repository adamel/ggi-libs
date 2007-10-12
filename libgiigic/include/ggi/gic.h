/* $Id: gic.h,v 1.16 2007/10/11 22:04:21 cegger Exp $
******************************************************************************

   Generic Input Configuration library for GII.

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

#ifndef _GGI_GIC_H
#define _GGI_GIC_H


#include <ggi/gg-api.h>
#include <ggi/gic-defs.h>


__BEGIN_DECLS

/*
******************************************************************************
**  API definition
******************************************************************************
*/

GIIGICAPIVAR struct gg_api *libgiigic;

/* Get the master config dir
 */
GIIGICAPIFUNC const char *gicGetConfDir(void);

/* Enter and leave the library. 
 */
GIIGICAPIFUNC int gicInit(void);
GIIGICAPIFUNC int gicExit(void);

GIIGICAPIFUNC int gicAttach(struct gg_stem *);
GIIGICAPIFUNC int gicDetach(struct gg_stem *);



/*  Publishers and events.
*/

/* Issued after a source join or leave an input
*/

#include <ggi/gic_structs.h>

/*
******************************************************************************
**  Input manipulation functions 
******************************************************************************
*/


/* Open a new GIC instance.
 */
GIIGICAPIFUNC int gicOpen(struct gg_stem *stem,
			const char *recognizers, void *argptr);
GIIGICAPIFUNC int gicClose(struct gg_stem *stem);

/*
 * Miscellaneous stuff that can be associated to a GIC handle:
 */

/* Register a GII gii_input_t with the GIC instance. This is needed by some
 * recognizers to be able to store their configuration in a portable way.
 */
GIIGICAPIFUNC int gicInputRegister(struct gg_stem *stem, struct gg_module *inp);

/*
 * Recognizerdrivers. The work-monkeys. The recognizers given in
 * gicOpen are automatically open.
 * But you might want to adjust that list.
 */

GIIGICAPIFUNC int gicRecognizerDriverRegister(
	struct gg_stem *stem, struct gic_recognizerdriver *driver);
GIIGICAPIFUNC int gicRecognizerDriverUnregister(
	struct gg_stem *stem, struct gic_recognizerdriver *driver);
GIIGICAPIFUNC struct gic_recognizerdriver *gicRecognizerDriverLookup(
	struct gg_stem *stem, const char *name);

/*
 * Stage 5: Recognizers
 * the helper libraries that decide whether some event is matched.
 */

GIIGICAPIFUNC int gicRecognizerWrite(
	struct gg_stem *stem, struct gic_recognizer *recognizer, FILE *file);
GIIGICAPIFUNC int gicRecognizerTrain(
	struct gg_stem *stem, struct gic_recognizer **recognizerlist,
	gii_event *event);

#define	gicRecognizerTrainStart(hand,x) gicRecognizerTrain(hand,x,NULL)
#define	gicRecognizerTrainStop(hand,x)  gicRecognizerTrain(hand,x,NULL)

GIIGICAPIFUNC int gicRecognizerTrainAdd(struct gg_stem *stem,
	struct gic_recognizer **recognizerlist, struct gic_recognizer *newone);
GIIGICAPIFUNC int gicRecognizerTrainMove(struct gg_stem *stem,
	struct gic_recognizer **recognizerlist, struct gic_recognizer *newone);
GIIGICAPIFUNC int gicRecognizerFindConflict(struct gg_stem *stem,
	struct gic_recognizer *recognizer, struct gic_recognizer *compare_to);
GIIGICAPIFUNC int gicRecognizerGetName(struct gg_stem *stem,
	struct gic_recognizer *recognizer, char *string, size_t maxlen);
GIIGICAPIFUNC int gicRecognizerGetOpposite(struct gg_stem *stem,
	struct gic_recognizer *recognizer, struct gic_recognizer **opposite);

/*
 * Stage 5B: Actions
 * the functions called, when features get active
 */
GIIGICAPIFUNC int gicActionWrite(struct gg_stem *stem,
	struct gic_actionlist *aclist, FILE *where);
GIIGICAPIFUNC int gicActionMapActions(struct gg_stem *stem,
	struct gic_actionlist *aclist, struct gic_actionlist *actions);

/*
 * Stage 4: Features.
 * Features are individual "moves" that control something.
 * They can have multiple actions and recognizers attached.
 */

GIIGICAPIFUNC struct gic_feature *gicFeatureAllocate(struct gg_stem *stem,
	const char *name,const char *shortname);
GIIGICAPIFUNC void gicFeatureFree(struct gg_stem *stem,
	struct gic_feature *feature);

GIIGICAPIFUNC int gicFeatureAttachRecognizerDriver(struct gg_stem *stem,
	struct gic_feature *feature, struct gic_recognizerdriver *driver,
	void *privdata);
GIIGICAPIFUNC int gicFeatureAttachRecognizer(struct gg_stem *stem,
	struct gic_feature *feature, struct gic_recognizer *recognizer);
GIIGICAPIFUNC int gicFeatureDetachRecognizer(struct gg_stem *stem,
	struct gic_feature *feature, struct gic_recognizer *recognizer);
GIIGICAPIFUNC struct gic_recognizer *gicFeatureGetRecognizer(struct gg_stem *stem,
	struct gic_feature *feature, int number);
GIIGICAPIFUNC int gicFeatureNumRecognizers(struct gg_stem *stem,
	struct gic_feature *feature);
GIIGICAPIFUNC int gicFeatureGetName(struct gg_stem *stem,
	struct gic_feature *feature, char *string, size_t maxlen);

GIIGICAPIFUNC int gicFeatureAttachAction(struct gg_stem *stem,
	struct gic_feature *feature, gicfunc_action *action,
	void *privdata, const char *name);
GIIGICAPIFUNC int gicFeatureDetachAction(struct gg_stem *stem,
	struct gic_feature *feature, gicfunc_action *action,
	void *privdata, const char *name);

GIIGICAPIFUNC int gicFeatureWrite(struct gg_stem *stem,
	struct gic_feature *feature, FILE *file);
GIIGICAPIFUNC struct gic_feature *gicFeatureRead(struct gg_stem *stem,
	FILE *file);

GIIGICAPIFUNC int gicFeatureMapActions(struct gg_stem *stem,
	struct gic_feature *feature, struct gic_actionlist *actions);
GIIGICAPIFUNC int gicFeatureFindConflict(struct gg_stem *stem,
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
GIIGICAPIFUNC int gicFeatureHandleEvent(struct gg_stem *stem,
	struct gic_feature *feature, gii_event *event);

/*
 * Stage 3: Controls.
 * Contexts contain all "Features" that make up a given set like all things
 * you might need to do for navigating a menu.
 */

GIIGICAPIFUNC struct gic_control *gicControlAllocate(struct gg_stem *stem,
	const char *name, const char *shortname);
GIIGICAPIFUNC void gicControlFree(struct gg_stem *stem,
	struct gic_control *control);
GIIGICAPIFUNC int gicControlAttachFeature(struct gg_stem *stem,
	struct gic_control *control, struct gic_feature *feature);
GIIGICAPIFUNC int gicControlDetachFeature(struct gg_stem *stem,
	struct gic_control *control, struct gic_feature *feature);
GIIGICAPIFUNC struct gic_feature *gicControlLookupFeature(struct gg_stem *stem,
	struct gic_control *context, const char *name);
GIIGICAPIFUNC struct gic_feature *gicControlGetFeature(struct gg_stem *stem,
	struct gic_control *context, int number);
GIIGICAPIFUNC int gicControlNumFeatures(struct gg_stem *stem,
	struct gic_control *context);
GIIGICAPIFUNC int gicControlGetName(struct gg_stem *stem,
	struct gic_control *control, char *string, size_t maxlen);
GIIGICAPIFUNC int gicControlWrite(struct gg_stem *stem,
	struct gic_control *control, FILE *file);
GIIGICAPIFUNC struct gic_control *gicControlRead(struct gg_stem *stem,
	FILE *file);
GIIGICAPIFUNC int gicControlMapActions(struct gg_stem *stem,
	struct gic_control *control, struct gic_actionlist *actions);
GIIGICAPIFUNC int gicControlFindConflict(struct gg_stem *stem,
	struct gic_control *control, struct gic_recognizer *feature,
	struct gic_recognizer **start_and_return, struct gic_feature **optional);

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

GIIGICAPIFUNC struct gic_context *gicContextAllocate(struct gg_stem *stem,
	const char *name);
GIIGICAPIFUNC void gicContextFree(struct gg_stem *stem,
	struct gic_context *context);
GIIGICAPIFUNC int gicContextAttachControl(struct gg_stem *stem,
	struct gic_context *context, struct gic_control *control);
GIIGICAPIFUNC int gicContextDetachControl(struct gg_stem *stem,
	struct gic_context *context, struct gic_control *control);
GIIGICAPIFUNC struct gic_control *gicContextLookupControl(struct gg_stem *stem,
	struct gic_context *context, const char *name);
GIIGICAPIFUNC struct gic_control *gicContextGetControl(struct gg_stem *stem,
	struct gic_context *context, int number);
GIIGICAPIFUNC int gicContextNumControls(struct gg_stem *stem,
	struct gic_context *context);
GIIGICAPIFUNC int gicContextGetName(struct gg_stem *stem,
	struct gic_context *context, char *string, size_t maxlen);
GIIGICAPIFUNC int gicContextWrite(struct gg_stem *stem,
	struct gic_context *context, FILE *file);
GIIGICAPIFUNC struct gic_context *gicContextRead(struct gg_stem *stem,
	FILE *file);
GIIGICAPIFUNC int gicContextMapActions(struct gg_stem *stem,
	struct gic_context *context, struct gic_actionlist *actions);
GIIGICAPIFUNC int gicContextFindConflict(struct gg_stem *stem,
	struct gic_context *context, struct gic_recognizer *rec,
	struct gic_recognizer **start_and_return, struct gic_feature **optional);

/* Check for a context activation. Loops through all controls and features.
 * RC is number of total activations, i.e. zero for an unmatched event.
 */
GIIGICAPIFUNC int gicContextHandleEvent(struct gg_stem *stem,
	struct gic_context *context, gii_event *event);

/*
 * Stage 1: Heads.
 * This is a convenience structure that can be used to group contexts.
 * There are some convenience functions that will load/restore complete heads
 * allowing to save configuration with a single call.
 */

GIIGICAPIFUNC struct gic_head *gicHeadAllocate(struct gg_stem *stem,
	const char *name);
GIIGICAPIFUNC void gicHeadFree(struct gg_stem *stem,
	struct gic_head *head);
GIIGICAPIFUNC int gicHeadAttachContext(struct gg_stem *stem,
	struct gic_head *head, struct gic_context *context);
GIIGICAPIFUNC int gicHeadDetachContext(struct gg_stem *stem,
	struct gic_head *head, struct gic_context *context);
GIIGICAPIFUNC struct gic_context *gicHeadLookupContext(struct gg_stem *stem,
	struct gic_head *head, const char *name);
GIIGICAPIFUNC struct gic_context *gicHeadGetContext(struct gg_stem *stem,
	struct gic_head *head, int number);
GIIGICAPIFUNC int gicHeadNumContexts(struct gg_stem *stem,
	struct gic_head *head);
GIIGICAPIFUNC int gicHeadWrite(struct gg_stem *stem,
	struct gic_head *head, FILE *file);
GIIGICAPIFUNC struct gic_head *gicHeadRead(struct gg_stem *stem,
	FILE *file);
GIIGICAPIFUNC int gicHeadMapActions(struct gg_stem *stem,
	struct gic_head *head, struct gic_actionlist *actions);

/* 
 * Miscellaneous:
 */

/* This function is NOT part of LibGIC. It is autogenerated by gic2c and used
 * for embedding a default configuration in the program executable itself.
 * You _have_ to generate the source for it with gic2c and link your program 
 * with it.
 */
size_t gicWriteDefaultConfig(FILE *outfile);

__END_DECLS

#endif /* _GGI_GIC_H */
