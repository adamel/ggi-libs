/* $Id: manager.c,v 1.6 1999/02/13 20:29:10 becka Exp $
******************************************************************************

   LibGIC - Config Manager

   Copyright (C) 1999  Andrew Apted    [andrew@ggi-project.org]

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
#include <unistd.h>

#include <ggi/gic.h>
#include <ggi/gic_confmgr.h>
#include <ggi/errors.h>


#ifndef MAX
#define MAX(a, b)  ((a) > (b) ? (a) : (b))
#endif
#ifndef MIN
#define MIN(a, b)  ((a) < (b) ? (a) : (b))
#endif


typedef struct little_window
{
	int x, y, w, h;  /* bounding box */

	int total;	 /* total number of whatsits */
	int current;	 /* current one */
	int start;	 /* first one currently on screen */
	int room;	 /* how many will fit on screen */
	
	int refresh;	 /* need refresh ? */
	
} LittleWin;

#define SECTIONKIND_NR  3

typedef enum section_kind
{
	CM_CONTEXT, 
	CM_CONTROL, 
	CM_FEATURE

} SectionKind;

typedef struct manager_priv
{
	/* Head used for controlling the config manager.
	 */
	gic_head *head;
	
	/* Contexts used by the config manager.
	 */
	gic_context *browsing;
	gic_context *training;
	gic_context *testing;

	SectionKind section;

	LittleWin context_w;  gic_context    *context_p;
	LittleWin control_w;  gic_control    *control_p;
	LittleWin feature_w;  gic_feature    *feature_p;
	LittleWin binding_w;  gic_recognizer *binding_p;

	int do_quit, do_train, do_test, do_cancel, do_delete;
	int move_up, move_down, move_left, move_right;
	int next_section, prev_section;
	
} ManagerPriv;

static void CM_action(gic_actionlist *action, gic_feature *feature, 
		      int newstate, gic_flag flag)
{
	int *data = (int *) action->privdata;

	if (flag & GIC_FLAG_PULSE) {
		if (newstate >= GIC_STATE_MIDDLE) {
			/* ACTIVATE THINGY ! */
		}
		return;
	}
	
	if (flag & GIC_FLAG_MUSTKNOWMASK) {
		/* something we don't know how to handle... */
		return;
	}
	
	*data = (newstate >= GIC_STATE_MIDDLE);
}


/* ---------------------------------------------------------------------- */


static gic_state test_feature(gic_feature *f, gii_event *ev)
{
	gic_recognizer *rec;

	gic_state cur = GIC_NOACTION;

	for (rec=f->recognizers; rec != NULL; rec=rec->next) {

		gic_state hlp = rec->driver->check(rec, ev, f);

		if (hlp == GIC_NOACTION) {
			continue;
		}

		if ((cur == GIC_NOACTION) || (hlp > cur)) {
			cur = hlp;
		}
	}

	return cur;
}

static void clear_box(confmgr_info *info, LittleWin *lw, int cur)
{
	info->draw_box(info, cur ? CONFMGR_STYLE_SECTION_HIGHLIGHT :
			CONFMGR_STYLE_SECTION_BACKGROUND,
		       lw->x, lw->y, lw->w, lw->h);
}

static void flush_input(confmgr_info *info)
{
	for (;;) {
		gii_event ev;

		struct timeval t = { 0, 0 };
	
		if ((* info->read_event)(info, &ev, &t) == 0) {
			return;
		}
	}
}


/* ---------------------------------------------------------------------- */


static void initial_context(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	priv->context_w.x = 0;
	priv->context_w.y = 0;
	priv->context_w.w = info->screen_size.x;
	priv->context_w.h = info->big_size.y * 4;

	priv->context_w.total = gicHeadNumContexts(info->head);
	priv->context_w.current = 0;
	priv->context_w.start = 0;
	priv->context_w.room  = priv->context_w.w / (info->big_size.x * 20);

	priv->context_p = gicHeadGetContext(info->head, 
		priv->context_w.current);

	clear_box(info, &priv->context_w, 0); // priv->section == CM_CONTEXT);
}

static void initial_control(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	priv->control_w.x = 0;
	priv->control_w.y = priv->context_w.y + priv->context_w.h;
	priv->control_w.w = info->screen_size.x;
	priv->control_w.h = info->big_size.y * 4;

	priv->control_w.total = gicContextNumControls(priv->context_p);
	priv->control_w.current = 0;
	priv->control_w.start = 0;
	priv->control_w.room  = priv->control_w.w / (info->big_size.x * 20);

	priv->control_p = gicContextGetControl(priv->context_p,
		priv->control_w.current);

	clear_box(info, &priv->control_w, 0); // priv->section == CM_CONTROL);
}

static void initial_feature(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	priv->feature_w.x = 0;
	priv->feature_w.y = priv->control_w.y + priv->control_w.h;
	priv->feature_w.w = info->screen_size.x - priv->feature_w.x;
	priv->feature_w.h = info->screen_size.y - priv->feature_w.y;

	priv->feature_w.total = gicControlNumFeatures(priv->control_p);
	priv->feature_w.current = 0;
	priv->feature_w.start = 0;
	priv->feature_w.room  = priv->feature_w.h / 
		((info->big_size.y * 3 + 1) / 2);

	priv->feature_p = gicControlGetFeature(priv->control_p,
		priv->feature_w.current);

	
	clear_box(info, &priv->feature_w, 0); // priv->section == CM_FEATURE);
}

static void initial_binding(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	priv->binding_w.x = info->big_size.x * 12;
	priv->binding_w.y = priv->feature_w.y;
	priv->binding_w.w = info->screen_size.x - priv->binding_w.x;
	priv->binding_w.h = priv->feature_w.h;

	priv->binding_w.total = gicFeatureNumRecognizers(priv->feature_p) + 1;
	priv->binding_w.current = 0;
	priv->binding_w.start = 0;
	priv->binding_w.room  = priv->binding_w.w / (info->big_size.x * 12);

	priv->binding_p = gicFeatureGetRecognizer(priv->feature_p,
		priv->binding_w.current);
}


/* ---------------------------------------------------------------------- */


static void move_context(confmgr_info *info, int amount)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int new_x;
	
	
	new_x = priv->context_w.current + amount;

	if ((new_x < 0) || (new_x >= priv->context_w.total)) {
		return;
	}
	if (priv->context_w.current == new_x) {
		return;
	}

	(* info->make_sound)(info, CONFMGR_SOUND_NEW_ITEM);
	
	priv->context_w.current = new_x;
	priv->context_p = gicHeadGetContext(info->head, new_x);
	
	initial_control(info);
	initial_feature(info);
	initial_binding(info);
}

static void move_control(confmgr_info *info, int amount)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int new_c;

	if (priv->context_p == NULL) {
		return;
	}
	
	new_c = priv->control_w.current + amount;

	if ((new_c < 0) || (new_c >= priv->control_w.total)) {
		return;
	}
	if (priv->control_w.current == new_c) {
		return;
	}

	(* info->make_sound)(info, CONFMGR_SOUND_NEW_ITEM);

	priv->control_w.current = new_c;
	priv->control_p = gicContextGetControl(priv->context_p, new_c);

	initial_feature(info);
	initial_binding(info);
}

static void move_section(confmgr_info *info, int amount)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int new_s = priv->section + amount;
	
	if ((new_s < CM_CONTEXT) || (new_s > CM_FEATURE)) {
		return;
	}

	switch (new_s) {
	    
	    case CM_CONTEXT:
	    	break;

	    case CM_CONTROL:
		if (priv->context_p == NULL) {
			new_s = CM_CONTEXT;
		}
	    	break;

	    case CM_FEATURE:
		if (priv->control_p == NULL) {
			new_s = CM_CONTEXT;
		}
	    	break;
	}

	if (priv->section == new_s) {
		return;
	}

	(* info->make_sound)(info, CONFMGR_SOUND_NEW_SECTION);

	priv->section = new_s;
}

static void move_feature(confmgr_info *info, int amount)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int new_f;


	if (priv->control_p == NULL) {
		return;
	}
	
	new_f = priv->feature_w.current + amount;

	if (new_f < 0) {
		move_section(info, amount);
		return;
	}
	if (new_f >= priv->feature_w.total) {
		return;
	}
	
	if (priv->feature_w.current == new_f) {
		return;
	}

	(* info->make_sound)(info, CONFMGR_SOUND_NEW_ITEM);

	priv->feature_w.current = new_f;
	priv->feature_p = gicControlGetFeature(priv->control_p, new_f);

	initial_binding(info);
}

static void move_binding(confmgr_info *info, int amount)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int new_b;


	if (priv->feature_p == NULL) {
		return;
	}
	
	new_b = priv->binding_w.current + amount;

	if ((new_b < 0) || (new_b >= priv->binding_w.total)) {
		return;
	}
	
	if (priv->binding_w.current == new_b) {
		return;
	}

	(* info->make_sound)(info, CONFMGR_SOUND_NEW_ITEM);

	priv->binding_w.current = new_b;
	priv->binding_p = gicFeatureGetRecognizer(priv->feature_p, new_b);
}


/* ---------------------------------------------------------------------- */


static void draw_contexts(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int i;
	int x = priv->context_w.x;
	int y = priv->context_w.y;
	int sect = (priv->section == CM_CONTEXT);

	gic_context *cur;


// clear_box(info, &priv->context_w, priv->section == CM_CONTEXT);

	info->draw_text(info, (priv->section == CM_CONTEXT) ?
		CONFMGR_STYLE_HEADING_HIGHLIGHT :
		CONFMGR_STYLE_HEADING_TEXT,
		CONFMGR_FONT_BIG,
		0, y, "CONTEXTS");

	y += info->big_size.y * 3/2;

	for (i=0; i < priv->context_w.total; i++) {

		char buf[20];

		cur = gicHeadGetContext(info->head, i);
		
		if ((i < priv->context_w.start) ||
		    (i >= priv->context_w.start +
			    priv->context_w.room)) {
			continue;
		}

		strncpy(buf, cur->name, 19);  //!!
		buf[19] = 0;

		info->draw_text(info, (i == priv->context_w.current) ?
			(sect ? CONFMGR_STYLE_ITEM_HIGHLIGHT :
			 CONFMGR_STYLE_ITEM_CURRENT) :
			CONFMGR_STYLE_ITEM_TEXT, 
			CONFMGR_FONT_BIG, x, y, buf);

		x += 20 * info->big_size.x;
	}
}

static void draw_controls(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int i;
	int x = priv->control_w.x;
	int y = priv->control_w.y;
	int sect = (priv->section == CM_CONTROL);

	gic_control *cur;


	if (priv->context_p == NULL) {
		return;
	}

// clear_box(info, &priv->control_w, priv->section == CM_CONTROL);

	info->draw_text(info, (priv->section == CM_CONTROL) ?
		CONFMGR_STYLE_HEADING_HIGHLIGHT :
		CONFMGR_STYLE_HEADING_TEXT,
		CONFMGR_FONT_BIG,
		0, y, "CONTROLS");

	y += info->big_size.y * 3/2;

	for (i=0; i < priv->control_w.total; i++) {

		char buf[20];

		cur = gicContextGetControl(priv->context_p, i);

		if ((i < priv->control_w.start) ||
		    (i >= priv->control_w.start +
			    priv->control_w.room)) {
			continue;
		}

		strncpy(buf, cur->name, 19);  //!!
		buf[19] = 0;

		info->draw_text(info, (i == priv->control_w.current) ?
			(sect ? CONFMGR_STYLE_ITEM_HIGHLIGHT :
			 CONFMGR_STYLE_ITEM_CURRENT) :
			CONFMGR_STYLE_ITEM_TEXT, 
			CONFMGR_FONT_BIG, x, y, buf);

		x += 20 * info->big_size.x;
	}
}

static void draw_bindings(confmgr_info *info, gic_feature *f, int fnum, int y)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int x = priv->binding_w.x;

	int i;
	int max_i = (priv->binding_w.w - x) /
		    (info->big_size.x * 12);

	int total = gicFeatureNumRecognizers(f);

	for (i=priv->binding_w.start; i < max_i; i++) {

		char buf[20];
		int len;

		gic_recognizer *cur = gicFeatureGetRecognizer(f, i);

		if (i > total) {
			break;
		}

		if (cur == NULL) {
			buf[0] = 0;
		} else {
			gicRecognizerGetName(cur, buf, 11);
			buf[11] = 0;
		}

		for (len=strlen(buf); len < 11; len++) {
			buf[len] = ' ';
		}
		buf[len] = 0;

		info->draw_text(info, (1
			&& (priv->feature_w.current == fnum)
		  	&& (priv->binding_w.current == i)) ?
			CONFMGR_STYLE_BINDING_HIGHLIGHT :
			CONFMGR_STYLE_BINDING_TEXT,
			CONFMGR_FONT_BIG,
				x, y, buf);

		x += info->big_size.x * 12;
	}
}

static void draw_features(confmgr_info *info, gic_state *states)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int i;
	int x  = priv->feature_w.x;
	int y  = priv->feature_w.y;
	int x2 = x + info->big_size.x * 12;
	int sect = (priv->section == CM_FEATURE);

	gic_feature *cur;


	if (priv->feature_p == NULL) {
		return;
	}

// clear_box(info, &priv->feature_w, priv->section == CM_FEATURE);

	info->draw_text(info, (priv->section == CM_FEATURE) ?
		CONFMGR_STYLE_HEADING_HIGHLIGHT :
		CONFMGR_STYLE_HEADING_TEXT,
		CONFMGR_FONT_BIG,
		0, y, "FEATURES");

	y += info->big_size.y * 3/2;

	for (i=0; i < priv->feature_w.total; i++) {

		char buf[20];

		cur = gicControlGetFeature(priv->control_p, i);

		if ((i < priv->feature_w.start) ||
		    (i >= priv->feature_w.start +
			    priv->feature_w.room)) {
			continue;
		}

		strncpy(buf, cur->name, 11);  //!!
		buf[19] = 0;

		info->draw_text(info, (i == priv->feature_w.current) ?
			(sect ? CONFMGR_STYLE_ITEM_HIGHLIGHT : 
			 CONFMGR_STYLE_ITEM_CURRENT) :
			CONFMGR_STYLE_ITEM_TEXT,
			CONFMGR_FONT_BIG, x, y, buf);

		if (states) {
			(* info->draw_bar)(info, states[i],
				x2, y, MIN(priv->feature_w.w - x2,
					   info->big_size.x * 40),
				info->big_size.y);
		} else {
			draw_bindings(info, cur, i, y);
		}

		y += (info->big_size.y * 3 + 1) / 2;
	}
}


/* ---------------------------------------------------------------------- */


static void delete_binding(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	gic_recognizer *rec;
	
	if (priv->feature_p == NULL) {
		(* info->make_sound)(info, CONFMGR_SOUND_INVALID);
		return;
	}

	if (priv->binding_w.current == priv->binding_w.total) {
		/* don't delete the space */
		(* info->make_sound)(info, CONFMGR_SOUND_INVALID);
		return;
	}

	rec = gicFeatureGetRecognizer(priv->feature_p,
		priv->binding_w.current);

	if (rec == NULL) {
		(* info->make_sound)(info, CONFMGR_SOUND_INVALID);
		return;
	}

	gicFeatureDetachRecognizer(priv->feature_p, rec);

	(* info->make_sound)(info, CONFMGR_SOUND_DELETED);

	initial_binding(info);
}


/* ---------------------------------------------------------------------- */


#if 0
static void draw_training(confmgr_info *info, gic_recognizer *T)
{
	int x = 0;
	int y = info->screen_size.y - info->big_size.y;

	(* info->draw_box)(info, CONFMGR_STYLE_BACKGROUND,
			   x, y, info->screen_size.x, info->big_size.y);

	for (; T != NULL; T = T->next) {

		char buf[20];
		int len;
#if 1
		sprintf(buf, "%d%%", (int) (100.0 * (float) T->confidence /
			(float) GIC_STATE_MAX));

		(* info->draw_text)(info,
			CONFMGR_STYLE_MESSAGE_NORMAL,
			CONFMGR_FONT_BIG,
			x, y - info->big_size.y, buf);
#endif
		gicRecognizerGetName(T, buf, 11);
		buf[11] = 0;

		for (len=strlen(buf); len < 11; len++) {
			buf[len] = ' ';
		}
		buf[len] = 0;

		(* info->draw_text)(info,
			CONFMGR_STYLE_BINDING_TEXT,
			CONFMGR_FONT_BIG,
			x, y, buf);

		x += info->big_size.x * 12;
	}
}
#endif

static void do_training(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	gic_recognizer *trainresult = NULL;
	gic_recognizer *rec, *next_r;

	if (priv->feature_p == NULL) {
		(* info->make_sound)(info, CONFMGR_SOUND_INVALID);
		return;
	}

	rec = gicFeatureGetRecognizer(priv->feature_p,
		priv->binding_w.current);

	(* info->make_sound)(info, CONFMGR_SOUND_TRAIN_START);

	info->draw_text(info, CONFMGR_STYLE_HEADING_HIGHLIGHT,
			CONFMGR_FONT_BIG,
		info->big_size.x * 20, priv->feature_w.y, "TRAINING MODE");
	
	gicRecognizerTrainStart(&trainresult);

	priv->do_cancel = 0;

	while (! priv->do_cancel) {

		gii_event ev;

		(* info->read_event)(info, &ev, NULL);

		if (gicContextHandleEvent(priv->training, &ev) != 0) {
			continue;
		}

		if (gicRecognizerTrain(&trainresult, &ev) <= 0) {
			continue;
		}
		
		if (trainresult) {

			if (rec == NULL) {
				next_r = trainresult->next;

				gicFeatureAttachRecognizer(
					priv->feature_p, trainresult);

				trainresult = next_r;

rec = gicFeatureGetRecognizer(priv->feature_p, priv->binding_w.current);

//-- initial_binding(info);

			} else {
				/* Somebody kick me !!! */
				rec->driver   = trainresult->driver;
				rec->privdata = trainresult->privdata;
				trainresult = trainresult->next;
			}
		}

		/* This is such a hack... */
		draw_features(info, NULL);
		(* info->flush)(info);
	}

	gicRecognizerTrainStop(&trainresult);

	(* info->make_sound)(info, CONFMGR_SOUND_TRAIN_STOP);

	initial_feature(info);
	initial_binding(info);

	flush_input(info);
}


/* ---------------------------------------------------------------------- */


static void do_testing(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int i;

	gic_state *states;
	gic_feature *cur;


	if (priv->feature_p == NULL) {
		(* info->make_sound)(info, CONFMGR_SOUND_INVALID);
		return;
	}

	states = malloc(sizeof(int) * priv->feature_w.total);

	if (states == NULL) {
		/* !!! show `out of memory' error message */
		(* info->make_sound)(info, CONFMGR_SOUND_INVALID);
		return;
	}

	for (i=0; i < priv->feature_w.total; i++) {
		states[i] = GIC_NOACTION;
	}

	priv->do_cancel = 0;

	(* info->make_sound)(info, CONFMGR_SOUND_TEST_START);

	info->draw_text(info, CONFMGR_STYLE_HEADING_HIGHLIGHT,
			CONFMGR_FONT_BIG,
		info->big_size.x * 20, priv->feature_w.y, "TESTING MODE");

	while (! priv->do_cancel) {

		gii_event ev;

		(* info->read_event)(info, &ev, NULL);

		if (gicContextHandleEvent(priv->training, &ev) != 0) {
			continue;
		}
			
		for (i = 0; i < priv->feature_w.total; i++) {

			cur = gicControlGetFeature(priv->control_p, i);

			states[i] = test_feature(cur, &ev);
		}
		
		/* This is such a hack... */
		draw_features(info, states);
		(* info->flush)(info);
	}

	(* info->make_sound)(info, CONFMGR_SOUND_TEST_STOP);

	free(states);

	initial_feature(info);
	initial_binding(info);

	flush_input(info);
}


/* ---------------------------------------------------------------------- */


static void setup_action(gic_actionlist *cur, char *name, int *data)
{
	cur->next     = NULL;
	cur->name     = name;
	cur->action   = &CM_action;
	cur->privdata = data;
}

static void setup_all_actions(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	gic_actionlist actionmap[12];

	setup_action(actionmap+0, "quit",   &priv->do_quit);
	setup_action(actionmap+1, "train",  &priv->do_train);
	setup_action(actionmap+4, "test",   &priv->do_test);
	setup_action(actionmap+2, "cancel", &priv->do_cancel);
	setup_action(actionmap+3, "delete", &priv->do_delete);

	setup_action(actionmap+5, "move_up",      &priv->move_up);
	setup_action(actionmap+6, "move_down",    &priv->move_down);
	setup_action(actionmap+7, "move_left",    &priv->move_left);
	setup_action(actionmap+8, "move_right",   &priv->move_right);
	setup_action(actionmap+9, "next_section", &priv->next_section);
	setup_action(actionmap+10,"prev_section", &priv->prev_section);
	
	actionmap[11].name = NULL;  /* terminate list */

	gicHeadMapActions(priv->head, actionmap);
}


/* ---------------------------------------------------------------------- */


int gicConfigManager(confmgr_info *info)
{
	ManagerPriv *priv;

	FILE *fp;


	/* Allocate private stuff */

	priv = info->manager_priv = malloc(sizeof(ManagerPriv));

	if (priv == NULL) {
		return CONFMGR_ENOMEM;
	}

	memset(priv, 0, sizeof(ManagerPriv));
	
	/* Read in config file */

	fp = fopen("configmanager.gic", "r");

	if (fp == NULL) {
		free(priv);
		return CONFMGR_ENOFILE;
	}
	
	priv->head = gicHeadRead(fp);
	fclose(fp);
	
	if (priv->head == NULL) {
		free(priv);
		return CONFMGR_EBADFILE;
	}
	
	/* Map names to actions */

	setup_all_actions(info);

	/* Lookup all the bits we need */

	priv->browsing = gicHeadLookupContext(priv->head, "Browsing");
	priv->training = gicHeadLookupContext(priv->head, "Training");
	priv->testing  = gicHeadLookupContext(priv->head, "Testing");

	if ((priv->browsing == NULL) || (priv->training == NULL) ||
	    (priv->testing  == NULL)) {
		/* !!! gicWriteDefaultConfig() */
		free(priv);
		return CONFMGR_EBADFILE;
	}

	/* Calculate stuff */

	initial_context(info);
	initial_control(info);
	initial_feature(info);
	initial_binding(info);
	
	/* Draw initial screen */
	
	(* info->draw_box)(info, CONFMGR_STYLE_BACKGROUND,
			   0, 0, info->screen_size.x, info->screen_size.y);

	(* info->make_sound)(info, CONFMGR_SOUND_START);

	draw_contexts(info);
	draw_controls(info);
	draw_features(info, NULL);
	(* info->flush)(info);

	flush_input(info);

	while (! priv->do_quit) {

		gii_event ev;

		(* info->read_event)(info, &ev, NULL);

		if (gicContextHandleEvent(priv->browsing, &ev) == 0) {
			continue;
		}

		if ((priv->next_section) || (priv->prev_section)) {

			int amount = (priv->next_section ? +1 : 0) +
				     (priv->prev_section ? -1 : 0);

			move_section(info, amount);

			priv->next_section = priv->prev_section = 0;
		}

		if (priv->move_left || priv->move_right) {
			
			int amount = (priv->move_left  ? -1 : 0) +
				     (priv->move_right ? +1 : 0);
			
			switch (priv->section) {

			    case CM_CONTEXT:
			    	move_context(info, amount);
				break;
				
			    case CM_CONTROL:
			    	move_control(info, amount);
				break;

			    case CM_FEATURE:
			    	move_binding(info, amount);
				break;
			}

			priv->move_left = priv->move_right = 0;
		}

		if (priv->move_up || priv->move_down) {

			int amount = (priv->move_up   ? -1 : 0) +
				     (priv->move_down ? +1 : 0);
			
			switch (priv->section) {

			    case CM_CONTEXT:
			    case CM_CONTROL:
			    	move_section(info, amount);
				break;

			    case CM_FEATURE:
			    	move_feature(info, amount);
				break;
			}

			priv->move_up = priv->move_down = 0;
		}

		if (priv->do_train) {
			
			do_training(info);
			priv->do_train = 0;
		}
		
		if (priv->do_test) {

			do_testing(info);
			priv->do_test = 0;
		}
		
		if (priv->do_delete) {
		
			delete_binding(info);
			priv->do_delete = 0;
		}
		
		/* This is such a hack... */
		draw_contexts(info);
		draw_controls(info);
		draw_features(info, NULL);

		(* info->flush)(info);
	}

	/* All done... */

	(* info->make_sound)(info, CONFMGR_SOUND_STOP);

	free(priv);

	return 0;
}
