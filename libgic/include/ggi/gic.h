/*
 *  Generic Input Configuration library for GII.
 *
 *  Copyright (C) 1999 Andreas Beck
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <ggi/gii.h>
#include <ggi/gic_structs.h>

/*
 * Stage 5: Recognizers
 * the helper libraries that decide whether some event is matched.
 */
gic_recognizer *gicRecognizerRegister  (gic_recognizer *recognizer);
int		gicRecognizerUnregister(gic_recognizer *recognizer);
int		gicRecognizerWrite     (gic_recognizerlist *reclist, FILE *file);

/*
 * Stage 4: Features.
 * Features are individual "moves" that control something. They can have multiple
 * actions and recognizers attached.
 */

gic_feature    *gicFeatureAllocate	  (char *name,char *shortname);
void		gicFeatureFree		  (gic_feature *feature);
int		gicFeatureAttachRecognizer(gic_feature *feature, gic_recognizer *recognizer,void *privdata);
int		gicFeatureDetachRecognizer(gic_feature *feature, gic_recognizer *recognizer,void *privdata);
int		gicFeatureAttachAction	  (gic_feature *feature, void (*action)(gic_feature *feature,int newstate,void *privdata), void *privdata);
int		gicFeatureDetachAction	  (gic_feature *feature, void (*action)(gic_feature *feature,int newstate,void *privdata), void *privdata);
int		gicFeatureWrite		  (gic_feature *feature, FILE *file);

/* "Fake" a feature activation. Pretty much like a SendEvent.
 */
int		gicFeatureActivate	  (gic_feature *feature, int newstate);

/* Check for a feature activation. Tries all recognizers. RC is number of 
 * activations, i.e. zero for an unmatched event.
 */
int		gicFeatureHandleEvent	  (gic_feature *feature, gii_event *event);

/*
 * Stage 3: Controls.
 * Contexts contain all "Features" that make up a given set like all things
 * you might need to do for navigating a menu.
 */

gic_control    *gicControlAllocate	(char *name,char *shortname);
void		gicControlFree		(gic_control *control);
int		gicControlAttachFeature	(gic_control *control,gic_feature *feature);
int		gicControlDetachFeature	(gic_control *control,gic_feature *feature);
int		gicControlWrite		(gic_control *control,FILE *file);

/* Check for a control activation. Loops through all features.
 * RC is number of total activations, i.e. zero for an unmatched event.
 */
int		gicControlHandleEvent	  (gic_control *control, gii_event *event);

/*
 * Stage 2: Contexts.
 * Contexts describe _all_ "Controls" that are applicable in a given state of
 * an application.
 */

gic_context    *gicContextAllocate	(char *name);
void		gicContextFree		(gic_context *context);
int		gicContextAttachControl	(gic_context *context,gic_control *control);
int		gicContextDetachControl	(gic_context *context,gic_control *control);
int		gicContextWrite		(gic_context *context,FILE *file);

/* Check for a context activation. Loops through all controls and features.
 * RC is number of total activations, i.e. zero for an unmatched event.
 */
int		gicContextHandleEvent	  (gic_context *context, gii_event *event);

/*
 * Stage 1: Heads.
 * This is a convenience structure that can be used to group contexts.
 * There are some convenience functions that will load/restore complete heads
 * allowing to save configuration with a single call.
 */

gic_head *gicHeadAllocate	(char *name);
void	  gicHeadFree		(gic_head *head);
int	  gicHeadAttachContext	(gic_head *head,gic_context *context);
int	  gicHeadDetachContext	(gic_head *head,gic_context *context);
int	  gicHeadWrite		(gic_head *head,FILE *file);

