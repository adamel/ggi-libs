/*
 *  Config Manager for LibGIC.
 *
 *  Copyright (C) 1999 Andrew Apted. <andrew@ggi-project.org>
 *
 */

#ifndef _GIC_CONFIGMANAGER_H
#define _GIC_CONFIGMANAGER_H

#include <ggi/gic.h>


/* Styles.  You can control the "look and feel" of the config manager by
 * way your program renders boxes & text in these styles.
 */

typedef enum configmanager_style
{
	/* The background, which generally appears in the places that
	 * text doesn't :).  Text is never drawn using this style.
	 */
	CONFIGMANAGER_STYLE_BACKGROUND,

	/* General messages and error messages.
	 */
	CONFIGMANAGER_STYLE_MESSAGE,
	CONFIGMANAGER_STYLE_ERROR,

	/* The various headings that appear on-screen.
	 */
	CONFIGMANAGER_STYLE_HEADING,
	CONFIGMANAGER_STYLE_HEADING_HIGHLIGHT,

	/* The names of mainmenu items, contexts, controls, features,
	 * and bindings.
	 */
	CONFIGMANAGER_STYLE_MAINMENU,
	CONFIGMANAGER_STYLE_CONTEXT,
	CONFIGMANAGER_STYLE_CONTROL,
	CONFIGMANAGER_STYLE_FEATURE,
	CONFIGMANAGER_STYLE_BINDING,

	CONFIGMANAGER_STYLE_MAINMENU_HIGHLIGHT,
	CONFIGMANAGER_STYLE_CONTEXT_HIGHLIGHT,
	CONFIGMANAGER_STYLE_CONTROL_HIGHLIGHT,
	CONFIGMANAGER_STYLE_FEATURE_HIGHLIGHT,
	CONFIGMANAGER_STYLE_BINDING_HIGHLIGHT

} configmanager_style;


/* Sounds.  You can also enhance the "look and feel" of the config
 * manager by the way your program generates these sounds.
 */

typedef enum configmanager_sound
{
	/* Initial and final sounds, which occur at the very beginning
	 * and very end, respectively.
	 */
	CONFIGMANAGER_SOUND_INITIAL,
	CONFIGMANAGER_SOUND_FINAL,

	/* Sounds for moving between two items in the same section,
	 * and between two sections.
	 */
	CONFIGMANAGER_SOUND_NEW_ITEM,
	CONFIGMANAGER_SOUND_NEW_SECTION,
	
	/* Sounds for feature training.
	 */
	CONFIGMANAGER_SOUND_TRAIN_START,
	CONFIGMANAGER_SOUND_TRAIN_STOP,
	
	/* Sounds for feature testing.
	 */
	CONFIGMANAGER_SOUND_TEST_START,
	CONFIGMANAGER_SOUND_TEST_STOP,
	
	/* Error sound, played when the user tried to do something that
	 * they cannot do.
	 */
	CONFIGMANAGER_SOUND_ERROR
	
} configmanager_sound;


/* Flags. */

/* #define CONFIGMANAGER_FLAG_...  0x0000 */


/* Info.  This structure defines the interface between the program and
 * the config manager.  It contains a callback API which the config
 * manager uses to read events and draw it's screen.
 */

typedef struct configmanager_info
{
	/* The LibGIC head, whose contexts, controls & features will be
	 * managed by the config manager.
	 */
	gic_head *head;

	/* Private fields, one for the application, and one for the
	 * config manager itself.
	 */
	void *appl_priv;
	void *manager_priv;

	/* Screen and character sizes.
	 * Note that the config manager will never try to draw anything
	 * outside the bounds of the screen.
	 */
	int screen_width, screen_height;
	int char_width,   char_height;

	/* Flags, used to tweak various things.  Set to 0 to get the
	 * default behaviour.
	 */
	int flags;


	/*---- Callback API ----*/
	

	/* Read an event.  The call should block if there aren't any
	 * events available.
	 */
	void (* read_event)(struct configmanager_info *info,
	                    gii_event *event);

	/* Draw a box, using the given style, at the given coordinates
	 * (x, y) and of the given size (w, h).
	 */
	void (* draw_box)(struct configmanager_info *info,
	                  configmanager_style style,
	                  int x, int y, int w, int h);
	
	/* Draw some text, using the given style, at the given
	 * coordinates (x, y).  The background of the text should be
	 * solid, matching the result of draw_box() over the same area
	 * with the same style.
	 */
	void (* draw_text)(struct configmanager_info *info,
	                   configmanager_style style,
	                   int x, int y, char *text);

	/* Draw a status-like bar, which shows the user visually the
	 * given state (from GIC_STATE_MIN to GIC_STATE_MAX).  The bar
	 * has the given coordinates (x, y) and size (w, h).  It can be
	 * assumed, that bar always moves horizontally (i.e. no tall
	 * skinny bars).  Note that `state' may be GIC_NOACTION.
	 */
	void (* draw_bar)(struct configmanager_info *info,
			  gic_state state, int x, int y, int w, int h);

	/* Make a sound, of the given type.
	 */
	void (* make_sound)(struct configmanager_info *info,
	                    configmanager_sound sound);

} configmanager_info;


/* The main function.
 *
 * This will do everything, using the information in the configmanager
 * info, such as draw the screen, read events from the user, allow the
 * user to browse the contexts, controls & features and train the
 * features (adding new bindings or removing old ones).
 *
 * It returns 0 if all went well, or a negative error code if some
 * serious problem occurred (like out of memory).
 */

int gicConfigManager(configmanager_info *info);


#endif /* _GIC_CONFIGMANAGER_H */
