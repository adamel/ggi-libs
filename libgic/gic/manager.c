/* $Id: manager.c,v 1.3 1999/02/04 11:24:13 ajapted Exp $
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
	
} LittleWin;

#define SECTIONKIND_NR  4

typedef enum section_kind
{
	CM_MAINMENU, 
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

	LittleWin mainmenu_w;
	LittleWin context_w;  gic_contextlist *context_l;
	LittleWin control_w;  gic_controllist *control_l;
	LittleWin feature_w;  gic_featurelist *feature_l;
	LittleWin binding_w;

	SectionKind section;

	int do_quit, do_select, do_cancel, do_delete;
	int move_up, move_down, move_left, move_right;
	int next_section, prev_section;
	
} ManagerPriv;


static void quit_action(gic_actionlist *action, 
			gic_feature *feature, int newstate)
{
	ManagerPriv *priv = (ManagerPriv *) action->privdata;

	priv->do_quit = (newstate >= GIC_STATE_MIDDLE);
}

static void select_action(gic_actionlist *action, 
			  gic_feature *feature, int newstate)
{
	ManagerPriv *priv = (ManagerPriv *) action->privdata;

	priv->do_select = (newstate >= GIC_STATE_MIDDLE);
}

static void cancel_action(gic_actionlist *action, 
			  gic_feature *feature, int newstate)
{
	ManagerPriv *priv = (ManagerPriv *) action->privdata;

	priv->do_cancel = (newstate >= GIC_STATE_MIDDLE);
}

static void delete_action(gic_actionlist *action, 
			  gic_feature *feature, int newstate)
{
	ManagerPriv *priv = (ManagerPriv *) action->privdata;

	priv->do_delete = (newstate >= GIC_STATE_MIDDLE);
}

static void move_up_action(gic_actionlist *action, 
			   gic_feature *feature, int newstate)
{
	ManagerPriv *priv = (ManagerPriv *) action->privdata;

	priv->move_up = (newstate >= GIC_STATE_MIDDLE);
}

static void move_down_action(gic_actionlist *action, 
			     gic_feature *feature, int newstate)
{
	ManagerPriv *priv = (ManagerPriv *) action->privdata;

	priv->move_down = (newstate >= GIC_STATE_MIDDLE);
}

static void move_left_action(gic_actionlist *action, 
			     gic_feature *feature, int newstate)
{
	ManagerPriv *priv = (ManagerPriv *) action->privdata;

	priv->move_left = (newstate >= GIC_STATE_MIDDLE);
}

static void move_right_action(gic_actionlist *action, 
			      gic_feature *feature, int newstate)
{
	ManagerPriv *priv = (ManagerPriv *) action->privdata;

	priv->move_right = (newstate >= GIC_STATE_MIDDLE);
}

static void next_section_action(gic_actionlist *action, 
				gic_feature *feature, int newstate)
{
	ManagerPriv *priv = (ManagerPriv *) action->privdata;

	priv->next_section = (newstate >= GIC_STATE_MIDDLE);
}

static void prev_section_action(gic_actionlist *action, 
				gic_feature *feature, int newstate)
{
	ManagerPriv *priv = (ManagerPriv *) action->privdata;

	priv->prev_section = (newstate >= GIC_STATE_MIDDLE);
}

static gic_actionlist CM_actionmapping[] = 
{
	{ NULL, "quit",       quit_action,   NULL },
	{ NULL, "select",     select_action, NULL },
	{ NULL, "cancel",     cancel_action, NULL },
	{ NULL, "delete",     delete_action, NULL },

	{ NULL, "move_up",    move_up_action,    NULL },
	{ NULL, "move_down",  move_down_action,  NULL },
	{ NULL, "move_left",  move_left_action,  NULL },
	{ NULL, "move_right", move_right_action, NULL },
	
	{ NULL, "next_section", next_section_action, NULL },
	{ NULL, "prev_section", prev_section_action, NULL },
	
	{ NULL,NULL,NULL,NULL}
};


/* ---------------------------------------------------------------------- */


#define MAINMENU_NR  3

typedef enum mainmenu_item
{
	MAINMENU_TRAIN,
	MAINMENU_TEST,
	MAINMENU_QUIT
	
} MainMenuItem;

static char *mainmenu_item_names[MAINMENU_NR] =
{
	"Train",
	"Test",
	"Quit"
};


/* ---------------------------------------------------------------------- */


/* HACK: remove it when GIC has gicXXXcountYYY */
static int count_things(void *first)
{
	int result = 0;

	while (first != NULL) {
		result++;
		first = * ((void **) first);
	}

	return result;
}

/* HACK: remove it when GIC has gicXXXgetYYY */
static void *find_things(void *first, int index /* from 0 */)
{
	while ((first != NULL) && (index > 0)) {
		index--;
		first = * ((void **) first);
	}

	return first;
}

/* HACK: remove it when GIC has gicFeatureCountRecognizers */
static int count_recs(gic_feature *f)
{
	int result = 0;

	while (gicFeatureLookupRecognizer(f, result)) {
		result++;
	}

	return result;
}


static void clear_box(confmgr_info *info, LittleWin *lw)
{
	info->draw_box(info, CONFMGR_STYLE_SECTION_BACKGROUND,
		       lw->x, lw->y, lw->w, lw->h);
}

static gic_state test_feature(gic_feature *f, gii_event *ev)
{
	gic_recognizer *rec;

	gic_state cur = GIC_NOACTION;

	for (rec=f->recognizers; rec != NULL; rec=rec->next) {

		gic_state hlp = rec->driver->check(rec, ev);

		if (hlp == GIC_NOACTION) {
			continue;
		}

		if ((cur == GIC_NOACTION) || (hlp > cur)) {
			cur = hlp;
		}
	}

	return cur;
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


static void initial_mainmenu(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	priv->mainmenu_w.x = 0;
	priv->mainmenu_w.y = 0;
	priv->mainmenu_w.w = info->screen_size.x;
	priv->mainmenu_w.h = info->char_size.y * 4;

	priv->mainmenu_w.total = MAINMENU_NR;
	priv->mainmenu_w.current = 0;
	priv->mainmenu_w.start = 0;
	priv->mainmenu_w.room  = priv->mainmenu_w.w / (info->char_size.x * 20);

	clear_box(info, &priv->mainmenu_w);
}

static void initial_context(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	priv->context_l = (priv->mainmenu_w.current <= MAINMENU_TEST) ?
		info->head->contexts : NULL;

	priv->context_w.x = 0;
	priv->context_w.y = priv->mainmenu_w.y + priv->mainmenu_w.h;
	priv->context_w.w = info->screen_size.x;
	priv->context_w.h = info->char_size.y * 4;

	priv->context_w.total = count_things(priv->context_l);
	priv->context_w.current = 0;
	priv->context_w.start = 0;
	priv->context_w.room  = priv->context_w.w / (info->char_size.x * 20);

	clear_box(info, &priv->context_w);
}

static void initial_control(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	priv->control_l = priv->context_l ?
		priv->context_l->context->controls : NULL;

	priv->control_w.x = 0;
	priv->control_w.y = priv->context_w.y + priv->context_w.h;
	priv->control_w.w = info->screen_size.x;
	priv->control_w.h = info->char_size.y * 4;

	priv->control_w.total = count_things(priv->control_l);
	priv->control_w.current = 0;
	priv->control_w.start = 0;
	priv->control_w.room  = priv->control_w.w / (info->char_size.x * 20);

	clear_box(info, &priv->control_w);
}

static void initial_feature(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	priv->feature_l = priv->control_l ?
		priv->control_l->control->features : NULL;

	priv->feature_w.x = 0;
	priv->feature_w.y = priv->control_w.y + priv->control_w.h;
	priv->feature_w.w = info->screen_size.x  - priv->feature_w.x;
	priv->feature_w.h = info->screen_size.y - priv->feature_w.y;

	priv->feature_w.total = count_things(priv->feature_l);
	priv->feature_w.current = 0;
	priv->feature_w.start = 0;
	priv->feature_w.room  = priv->feature_w.h / 
		((info->char_size.y * 3 + 1) / 2);

	clear_box(info, &priv->feature_w);
}

static void initial_binding(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	priv->binding_w.x = info->char_size.x * 12;
	priv->binding_w.y = priv->feature_w.y + info->char_size.y * 3/2;
	priv->binding_w.w = info->screen_size.x  - priv->feature_w.x;
	priv->binding_w.h = info->screen_size.y - priv->feature_w.y;

	priv->binding_w.total = count_recs(priv->feature_l->feature) + 1;
	priv->binding_w.current = 0;
	priv->binding_w.start = 0;
	priv->binding_w.room  = priv->binding_w.w / (info->char_size.x * 12);

	clear_box(info, &priv->binding_w);
}


/* ---------------------------------------------------------------------- */


static void move_mainmenu(confmgr_info *info, int amount)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int new_m = priv->mainmenu_w.current + amount;
	
	if ((new_m < 0) || (new_m >= priv->mainmenu_w.total)) {
		return;
	}
	if (priv->mainmenu_w.current == new_m) {
		return;
	}

	(* info->make_sound)(info, CONFMGR_SOUND_NEW_ITEM);
	
	priv->mainmenu_w.current = new_m;
	
	initial_context(info);
	initial_control(info);
	initial_feature(info);
	initial_binding(info);
}

static void move_context(confmgr_info *info, int amount)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int new_x;
	
	if (priv->context_l == NULL) {
		return;
	}
	
	new_x = priv->context_w.current + amount;

	if ((new_x < 0) || (new_x >= priv->context_w.total)) {
		return;
	}
	if (priv->context_w.current == new_x) {
		return;
	}

	(* info->make_sound)(info, CONFMGR_SOUND_NEW_ITEM);
	
	priv->context_w.current = new_x;
	priv->context_l = find_things(
		info->head->contexts, new_x);
	
	initial_control(info);
	initial_feature(info);
	initial_binding(info);
}

static void move_control(confmgr_info *info, int amount)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int new_c;

	if (priv->control_l == NULL) {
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
	priv->control_l = find_things(
		priv->context_l->context->controls, new_c);

	initial_feature(info);
	initial_binding(info);
}

static void move_section(confmgr_info *info, int amount)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int new_s = priv->section + amount;
	
	if ((new_s < CM_MAINMENU) || (new_s > CM_FEATURE)) {
		return;
	}

	switch (new_s) {
	    
	    case CM_MAINMENU:
	    	break;

	    case CM_CONTEXT:
		if (priv->context_l == NULL) {
			new_s = CM_MAINMENU;
		}
	    	break;

	    case CM_CONTROL:
		if (priv->control_l == NULL) {
			new_s = CM_MAINMENU;
		}
	    	break;

	    case CM_FEATURE:
		if (priv->feature_l == NULL) {
			new_s = CM_MAINMENU;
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

	if (priv->feature_l == NULL) {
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
	priv->feature_l = find_things(
		priv->control_l->control->features, new_f);

	initial_binding(info);
}

static void move_binding(confmgr_info *info, int amount)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int new_b;

	if (priv->feature_l == NULL) {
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
}


/* ---------------------------------------------------------------------- */


static void draw_mainmenu(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int i;
	int x = priv->mainmenu_w.x;
	int y = priv->mainmenu_w.y;

	info->draw_text(info, (priv->section == CM_MAINMENU) ?
		CONFMGR_STYLE_HEADING_HIGHLIGHT :
		CONFMGR_STYLE_HEADING_TEXT,
		0, y, "MAIN MENU");

	y += info->char_size.y * 3/2;

	for (i=0; i < MAINMENU_NR; i++) {

		char buf[20];

		if ((i < priv->context_w.start) ||
		    (i >= priv->context_w.start +
			    priv->context_w.room)) {
			continue;
		}

		strncpy(buf, mainmenu_item_names[i], 19);
		buf[19] = 0;

		info->draw_text(info, (i == priv->mainmenu_w.current) ?
			CONFMGR_STYLE_ITEM_CURRENT :
			CONFMGR_STYLE_ITEM_TEXT, x, y, buf);

		x += 20 * info->char_size.x;
	}
}

static void draw_contexts(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int i;
	int x = priv->context_w.x;
	int y = priv->context_w.y;

	gic_contextlist *cur;


	if (priv->context_l == NULL) {
		return;
	}

	info->draw_text(info, (priv->section == CM_CONTEXT) ?
		CONFMGR_STYLE_HEADING_HIGHLIGHT :
		CONFMGR_STYLE_HEADING_TEXT,
		0, y, "CONTEXTS");

	y += info->char_size.y * 3/2;

	for (cur = info->head->contexts, i=0;
	     cur != NULL;
	     cur = cur->next, i++) {

		char buf[20];

		if ((i < priv->context_w.start) ||
		    (i >= priv->context_w.start +
			    priv->context_w.room)) {
			continue;
		}

		strncpy(buf, cur->context->name, 19);
		buf[19] = 0;

		info->draw_text(info, (i == priv->context_w.current) ?
			CONFMGR_STYLE_ITEM_CURRENT :
			CONFMGR_STYLE_ITEM_TEXT, x, y, buf);

		x += 20 * info->char_size.x;
	}
}

static void draw_controls(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int i;
	int x = priv->control_w.x;
	int y = priv->control_w.y;

	gic_controllist *cur;


	if (priv->control_l == NULL) {
		return;
	}

	info->draw_text(info, (priv->section == CM_CONTROL) ?
		CONFMGR_STYLE_HEADING_HIGHLIGHT :
		CONFMGR_STYLE_HEADING_TEXT,
		0, y, "CONTROLS");

	y += info->char_size.y * 3/2;

	for (cur = priv->context_l->context->controls, i=0;
	     cur != NULL;
	     cur = cur->next, i++) {

		char buf[20];

		if ((i < priv->control_w.start) ||
		    (i >= priv->control_w.start +
			    priv->control_w.room)) {
			continue;
		}

		strncpy(buf, cur->control->name, 19);
		buf[19] = 0;

		info->draw_text(info, (i == priv->control_w.current) ?
			CONFMGR_STYLE_ITEM_CURRENT :
			CONFMGR_STYLE_ITEM_TEXT, x, y, buf);

		x += 20 * info->char_size.x;
	}
}

static void draw_bindings(confmgr_info *info, int fnum, gic_feature *f)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int x = priv->binding_w.x;
	int y = priv->binding_w.y +
		fnum * ((info->char_size.y*3 + 1)/2);

	int i;
	int max_i = (priv->binding_w.w - x) /
		    (info->char_size.x * 12);

	for (i=priv->binding_w.start; i < max_i; i++) {

		char buf[20];
		int len;

		gic_recognizer *cur = 
			gicFeatureLookupRecognizer(f, i);

		if (i >= priv->binding_w.total) {
			break;
		}

		if (cur == NULL) {
//--			if (i >= 3) {
//--				break;
//--			}
			buf[0] = 0;
		} else {
			gicRecognizerGetName(cur, buf, 11);
			buf[11] = 0;
		}

		for (len=strlen(buf); len < 11; len++) {
			buf[len] = ' ';
		}
		buf[len] = 0;

		info->draw_text(info, ((priv->mainmenu_w.current == MAINMENU_TRAIN)
			&& (priv->feature_w.current == fnum)
		  	&& (priv->binding_w.current == i)) ?
			CONFMGR_STYLE_BINDING_HIGHLIGHT :
			CONFMGR_STYLE_BINDING_TEXT,
				x, y, buf);

		x += info->char_size.x * 12;
	}
}

static void draw_features(confmgr_info *info, gic_state *states)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	int i;
	int x  = priv->feature_w.x;
	int y  = priv->feature_w.y;
	int x2 = x + info->char_size.x * 12;

	gic_featurelist *cur;


	if (priv->feature_l == NULL) {
		return;
	}

	info->draw_text(info, (priv->section == CM_FEATURE) ?
		CONFMGR_STYLE_HEADING_HIGHLIGHT :
		CONFMGR_STYLE_HEADING_TEXT,
		0, y, "FEATURES");

	y += info->char_size.y * 3/2;

	for (cur = priv->control_l->control->features, i=0;
	     cur != NULL;
	     cur = cur->next, i++) {

		char buf[20];

		if ((i < priv->feature_w.start) ||
		    (i >= priv->feature_w.start +
			    priv->feature_w.room)) {
			continue;
		}

		strncpy(buf, cur->feature->name, 11);
		buf[19] = 0;

		info->draw_text(info, (i == priv->feature_w.current) ?
			CONFMGR_STYLE_ITEM_CURRENT :
			CONFMGR_STYLE_ITEM_TEXT, x, y, buf);

		if (states) {
			(* info->draw_bar)(info, states[i],
				x2, y, MIN(priv->feature_w.w - x2,
					   info->char_size.x * 40),
				info->char_size.y);
		} else {
			draw_bindings(info, i, cur->feature);
		}

		y += (info->char_size.y * 3 + 1) / 2;
	}
}


/* ---------------------------------------------------------------------- */


static void delete_binding(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	gic_recognizer *rec;
	
	if (priv->feature_l == NULL) {
		(* info->make_sound)(info, CONFMGR_SOUND_INVALID);
		return;
	}

	if (priv->binding_w.current == priv->binding_w.total) {
		/* don't delete the space */
		(* info->make_sound)(info, CONFMGR_SOUND_INVALID);
		return;
	}

	rec = gicFeatureLookupRecognizer(priv->feature_l->feature,
		priv->binding_w.current);

	if (rec == NULL) {
		(* info->make_sound)(info, CONFMGR_SOUND_INVALID);
		return;
	}

	gicFeatureDetachRecognizer(priv->feature_l->feature, rec);

	(* info->make_sound)(info, CONFMGR_SOUND_DELETED);

	initial_binding(info);
}


/* ---------------------------------------------------------------------- */


static void draw_training(confmgr_info *info, gic_recognizer *T)
{
	int x = 0;
	int y = info->screen_size.y - info->char_size.y;

	(* info->draw_box)(info, CONFMGR_STYLE_BACKGROUND,
			   x, y, info->screen_size.x, info->char_size.y);

	for (; T != NULL; T = T->next) {

		char buf[20];
		int len;
#if 1
		sprintf(buf, "%d%%", (int) (100.0 * (float) T->confidence /
			(float) GIC_STATE_MAX));

		(* info->draw_text)(info,
			CONFMGR_STYLE_MESSAGE_NORMAL,
			x, y - info->char_size.y, buf);
#endif
		gicRecognizerGetName(T, buf, 11);
		buf[11] = 0;

		for (len=strlen(buf); len < 11; len++) {
			buf[len] = ' ';
		}
		buf[len] = 0;

		(* info->draw_text)(info,
			CONFMGR_STYLE_BINDING_TEXT,
			x, y, buf);

		x += info->char_size.x * 12;
	}
}

static void do_training(confmgr_info *info)
{
	ManagerPriv *priv = (ManagerPriv *) info->manager_priv;

	gic_recognizer *trainresult = NULL;
	gic_recognizer *rec, *next_r;

	if (priv->feature_l == NULL) {
		(* info->make_sound)(info, CONFMGR_SOUND_INVALID);
		return;
	}

	rec = gicFeatureLookupRecognizer(priv->feature_l->feature,
		priv->binding_w.current);

	(* info->make_sound)(info, CONFMGR_SOUND_TRAIN_START);

	info->draw_text(info, CONFMGR_STYLE_HEADING_HIGHLIGHT,
		info->char_size.x * 20, priv->feature_w.y, "TRAINING MODE");
	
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
				priv->feature_l->feature, trainresult);

				trainresult = next_r;

				initial_binding(info);

// rec = gicFeatureLookupRecognizer(priv->feature_l->feature, 0);
rec = priv->feature_l->feature->recognizers;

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
	gic_featurelist *cur;


	if (priv->feature_l == NULL) {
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
		info->char_size.x * 20, priv->feature_w.y, "TESTING MODE");

	while (! priv->do_cancel) {

		gii_event ev;

		(* info->read_event)(info, &ev, NULL);

		if (gicContextHandleEvent(priv->training, &ev) != 0) {
			continue;
		}
			
		for (cur = priv->control_l->control->features, i=0;
		     cur != NULL;
		     cur = cur->next, i++) {

			states[i] = test_feature(cur->feature, &ev);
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


int gicConfigManager(confmgr_info *info)
{
	ManagerPriv *priv;

	FILE *fp;


	/* Allocate private stuff */

	priv = info->manager_priv = malloc(sizeof(ManagerPriv));

	if (priv == NULL) {
		return -770;
	}

	memset(priv, 0, sizeof(ManagerPriv));
	
	/* Read in config file */

	fp = fopen("configmanager.gic", "r");

	if (fp == NULL) {
		free(priv);
		return -771;
	}
	
	priv->head = gicHeadRead(fp);
	fclose(fp);
	
	if (priv->head == NULL) {
		free(priv);
		return -772;
	}
	
	/* Map names to actions */

	CM_actionmapping[0].privdata = priv;  /* HACK !!! */
	CM_actionmapping[1].privdata = priv;
	CM_actionmapping[2].privdata = priv;
	CM_actionmapping[3].privdata = priv;
	CM_actionmapping[4].privdata = priv;
	CM_actionmapping[5].privdata = priv;
	CM_actionmapping[6].privdata = priv;
	CM_actionmapping[7].privdata = priv;
	CM_actionmapping[8].privdata = priv;

	gicHeadMapActions(priv->head, CM_actionmapping);

	/* Lookup all the bits we need */

	priv->browsing = gicHeadLookupContext(priv->head, "Browsing");
	priv->training = gicHeadLookupContext(priv->head, "Training");
	priv->testing  = gicHeadLookupContext(priv->head, "Testing");

	if ((priv->browsing == NULL) || (priv->training == NULL) ||
	    (priv->testing  == NULL)) {
		/* !!! gicWriteDefaultConfig() */
		free(priv);
		return -773;
	}

	/* Calculate stuff */

	initial_mainmenu(info);
	initial_context(info);
	initial_control(info);
	initial_feature(info);
	initial_binding(info);
	
	/* Draw initial screen */
	
	(* info->draw_box)(info, CONFMGR_STYLE_BACKGROUND,
			   0, 0, info->screen_size.x, info->screen_size.y);

	(* info->make_sound)(info, CONFMGR_SOUND_START);

	draw_mainmenu(info);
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

			    case CM_MAINMENU:
			    	move_mainmenu(info, amount);
				break;
				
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

			    case CM_MAINMENU:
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

		if (priv->do_select) {

			switch (priv->mainmenu_w.current) {

			    case MAINMENU_TRAIN:
				do_training(info);
				break;

			    case MAINMENU_TEST:
				do_testing(info);
				break;

			    case MAINMENU_QUIT:
				priv->do_quit = 1;
				break;
			}

			priv->do_select = 0;
		}
		
		if (priv->do_delete) {
		
			if (priv->mainmenu_w.current == MAINMENU_TRAIN) {
				delete_binding(info);
			}

			priv->do_delete = 0;
		}
		
		/* This is such a hack... */
		draw_mainmenu(info);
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
