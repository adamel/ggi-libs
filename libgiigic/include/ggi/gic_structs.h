/* $Id: gic_structs.h,v 1.18 2007/10/12 23:36:52 cegger Exp $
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

#ifndef _GGI_GIC_STRUCTS_H
#define _GGI_GIC_STRUCTS_H

#include <stdio.h>
#include <stdlib.h>
#include <ggi/gii-events.h>

typedef int32_t gic_state;
#define GIC_STATE_MIN (0)
#define GIC_STATE_MAX (0x7fffffff)
#define GIC_STATE_MIDDLE ((GIC_STATE_MIN+GIC_STATE_MAX)/2)
#define GIC_NOACTION  (-1)

typedef uint32_t gic_flag;
#define GIC_FLAG_MUSTKNOWMASK	0x0000ffff
#define GIC_FLAG_PULSE		0x00000001	/* This event is "pulsed" */

/* We support several "levels" of conflict.
 */
enum gic_conflict {

	/* Both recognizers are compatible, as far as we can tell. 
	 */
	GIC_C_NOCONFLICT=0,

	/* There might be a conflict, but that information is only due to 
	 * a heuristic and thus unreliable.
	 */
	GIC_C_MAYBECONFLICT	=0x0100,

	/* Both recognizers cannot be active at the same time. This is usually
	 * desireable for things like forward/backward, but e.g. not for
	 * turn-left/fire. You might want to warn the user.
	 */
	GIC_C_NOTATSAMETIME	=0x0200,

	/* One of the checked recognizers implies the other. That is, when
	 * the "mightier" one gets active, the other gets active as well.
	 * This is usually the level of error you might want to use for
	 * auto-detaching, if multi-binding is not desired.
	 */
	GIC_C_ALWAYSATSAMETIME	=0x0300,

	/* Both recognizers are equivalent.
	 */
	GIC_C_ISSAME		=0x0400,

	/* Just a const to detect bogus values or newer protocols.
	 */
	GIC_C_LAST
};

struct gic_recognizer;
struct gic_feature;	/* forward declaration */

struct gic_recognizerdriver {

	const char *drivername;	/* DLL responsible for this control */
	int (*check)(struct gg_stem *stem, struct gic_recognizer *ctrl,
		gii_event *event, struct gic_feature *feature, int recnum);
	int (*get_name)(struct gg_stem *stem, struct gic_recognizer *ctrl,
		char *string, size_t maxlen);

	int (*write_pvtdata)(struct gg_stem *stem, struct gic_recognizer *ctrl,
		char *string, int maxlen);
	int (*read_pvtdata)(struct gg_stem *stem, struct gic_recognizer *ctrl,
		const char *string);
	void (*free_pvtdata)(struct gg_stem *stem, struct gic_recognizer *ctrl);

	int (*train)(struct gg_stem *stem, struct gic_recognizer **ctrl,
		gii_event *event);
	int (*check_conflict)(struct gg_stem *stem, struct gic_recognizer *ctrl,
		struct gic_recognizer *otherctrl);
	int (*get_opposite)(struct gg_stem *stem,
		struct gic_recognizer *recognizer,
		struct gic_recognizer **opposite);
};

struct gic_recognizer {
	GG_SIMPLEQ_ENTRY(gic_recognizer) next;
	struct gic_recognizerdriver *driver;
	void *privdata;
	gic_state confidence;	/* For training */
};

/* callback function */
struct gic_actionlist;
struct gic_feature;
typedef void (gicfunc_action)(struct gg_stem *stem,
		struct gic_actionlist *action, struct gic_feature *feature,
		gic_state newstate, gic_flag flag, int recnum);

struct gic_actionlist {
	GG_SIMPLEQ_ENTRY(gic_actionlist) next;
	const char *name;
	gicfunc_action *action;
	void *privdata;
};

#define GIC_NAMELEN		65
#define GIC_SHORTNAMELEN	5

/*
 * Stage 4: Features.
 * Features are individual "moves" that control something.
 * They can have multiple actions and recognizers attached.
 */

#define FEATURE_RECOGNIZER_INIT(feat)		\
	GG_SIMPLEQ_INIT(&(feat)->recognizers)
#define FEATURE_RECOGNIZER_INSERT(feat, elm)	\
	GG_SIMPLEQ_INSERT_TAIL(&(feat)->recognizers, elm, next)
#define FEATURE_RECOGNIZER_REMOVE(feat, elm)	\
	GG_SIMPLEQ_REMOVE(&(feat)->recognizers, elm, gic_recognizer, next)
#define FEATURE_RECOGNIZER_FOREACH(feat, elm)	\
	GG_SIMPLEQ_FOREACH(elm, &(feat)->recognizers, next)
#define FEATURE_RECOGNIZER_NEXT(rec)		\
	GG_SIMPLEQ_NEXT(rec, next)

#define FEATURE_ACTION_INIT(feat)		\
	GG_SIMPLEQ_INIT(&(feat)->actions)
#define FEATURE_ACTION_INSERT(feat, elm)	\
	GG_SIMPLEQ_INSERT_TAIL(&(feat)->actions, elm, next)
#define FEATURE_ACTION_REMOVE(feat, elm)	\
	GG_SIMPLEQ_REMOVE(&(feat)->actions, elm, gic_actionlist, next)
#define FEATURE_ACTION_FOREACH(feat, elm)	\
	GG_SIMPLEQ_FOREACH(elm, &(feat)->actions, next)

struct gic_feature {
	char name[GIC_NAMELEN];			/* name of the feature */
	char shortname[GIC_SHORTNAMELEN];	/* name of the feature */

	/* list of attached recognizers */
	GG_SIMPLEQ_HEAD(, gic_recognizer) recognizers;
	
	/* list of attached actions */
	GG_SIMPLEQ_HEAD(, gic_actionlist) actions;
};

struct gic_featurelist {
	GG_SIMPLEQ_ENTRY(gic_featurelist) next;
	struct gic_feature *feature;
};

/*
 * Stage 3: Controls.
 * Controls contain all "Features" that make up a given set like all things
 * you might need to do for navigating a menu.
 */

#define CONTROL_FEATURE_INIT(ctrl)		\
	GG_SIMPLEQ_INIT(&(ctrl)->features)
#define CONTROL_FEATURE_INSERT(ctrl, elm)	\
	GG_SIMPLEQ_INSERT_TAIL(&(ctrl)->features, elm, next)
#define CONTROL_FEATURE_REMOVE(ctrl, elm)	\
	GG_SIMPLEQ_REMOVE(&(ctrl)->features, elm, gic_featurelist, next)
#define CONTROL_FEATURE_FOREACH(ctrl, elm)	\
	GG_SIMPLEQ_FOREACH(elm, &(ctrl)->features, next)

struct gic_control {
	char name[GIC_NAMELEN];			/* name of the control */
	char shortname[GIC_SHORTNAMELEN];	/* name of the control */

	/* list of attached features */
	GG_SIMPLEQ_HEAD(, gic_featurelist) features;
};

struct gic_controllist {
	GG_SIMPLEQ_ENTRY(gic_controllist) next;
	struct gic_control *control;
};

/*
 * Stage 2: Contexts.
 * Contexts describe _all_ "Controls" that are applicable in a given state of
 * an application.
 */

#define CONTEXT_CONTROL_INIT(ctxt)		\
	GG_SIMPLEQ_INIT(&(ctxt)->controls)
#define CONTEXT_CONTROL_INSERT(ctxt, elm)	\
	GG_SIMPLEQ_INSERT_TAIL(&(ctxt)->controls, elm, next)
#define CONTEXT_CONTROL_REMOVE(ctxt, elm)	\
	GG_SIMPLEQ_REMOVE(&(ctxt)->controls, elm, gic_controllist, next)
#define CONTEXT_CONTROL_FOREACH(ctxt, elm)	\
	GG_SIMPLEQ_FOREACH(elm, &(ctxt)->controls, next)

struct gic_context {
	char name[GIC_NAMELEN]; /* name of the context */
	/* list of attached controls */
	GG_SIMPLEQ_HEAD(, gic_controllist) controls;
};

struct gic_contextlist {
	GG_SIMPLEQ_ENTRY(gic_contextlist) next;
	struct gic_context *context;
};

/*
 * Stage 1: Heads.
 * This is a convenience structure that can be used to group contexts.
 * There are some convenience functions that will load/restore complete heads
 * allowing to save configuration with a single call.
 */

#define HEAD_CONTEXT_INIT(head)		\
	GG_SIMPLEQ_INIT(&(head)->contexts)
#define HEAD_CONTEXT_INSERT(head, elm)	\
	GG_SIMPLEQ_INSERT_TAIL(&(head)->contexts, elm, next)
#define HEAD_CONTEXT_REMOVE(head, elm)	\
	GG_SIMPLEQ_REMOVE(&(head)->contexts, elm, gic_contextlist, next)
#define HEAD_CONTEXT_FOREACH(head, elm)	\
	GG_SIMPLEQ_FOREACH(elm, &(head)->contexts, next)

struct gic_head {
	char name[GIC_NAMELEN]; /* name of the context */
	/* list of attached contexts */
	GG_SIMPLEQ_HEAD(, gic_contextlist) contexts;
};

#endif /* _GGI_GIC_STRUCTS_H */
