/* $Id: confmgrdemo.c,v 1.8 2007/10/12 00:01:09 cegger Exp $
 * confmgrdemo.c
 *
 * 1999 Andrew Apted  <andrew@ggi-project.org>
 *
 * This is a demonstration of LibGIC's config manager functionality and
 * can be used as a reference programming example.
 *
 *   This software is placed in the public domain and can be used freely
 *   for any purpose. It comes WITHOUT ANY KIND OF WARRANTY, either
 *   expressed or implied, including, but not limited to the implied
 *   warranties of merchantability or fitness for a particular purpose.
 *   USE IT AT YOUR OWN RISK. The author is not responsible for any damage
 *   or consequences raised by use or inability to use this program.
 */

#include <ggi/gg.h>
#include <ggi/gii.h>
#include <ggi/ggi.h>
#include <ggi/gic.h>
#include <ggi/gic_confmgr.h>


static ggi_pixel black, grey, white, br_white,
		 red, br_red, blue, br_blue,
		 green, br_green, cyan, br_cyan,
		 yellow, br_yellow;


static ggi_pixel map_color(struct gg_stem *stem, int r, int g, int b)
{
	ggi_color col;

	col.r = r;  col.g = g;  col.b = b;

	return ggiMapColor(stem, &col);
}

static void setup_colors(struct gg_stem *stem)
{
	black     = map_color(stem, 0x0000, 0x0000, 0x0000);
	grey      = map_color(stem, 0x5555, 0x5555, 0x5555);
	white     = map_color(stem, 0xaaaa, 0xaaaa, 0xaaaa);
	br_white  = map_color(stem, 0xffff, 0xffff, 0xffff);
	red       = map_color(stem, 0xaaaa, 0x0000, 0x0000);
	br_red    = map_color(stem, 0xffff, 0x0000, 0x0000);
	blue      = map_color(stem, 0x0000, 0x0000, 0xaaaa);
	br_blue   = map_color(stem, 0x0000, 0x0000, 0xffff);
	cyan      = map_color(stem, 0x0000, 0xaaaa, 0xaaaa);
	br_cyan   = map_color(stem, 0x0000, 0xffff, 0xffff);
	green     = map_color(stem, 0x0000, 0xaaaa, 0x0000);
	br_green  = map_color(stem, 0x0000, 0xffff, 0x0000);
	yellow    = map_color(stem, 0xaaaa, 0xaaaa, 0x0000);
	br_yellow = map_color(stem, 0xffff, 0xffff, 0x0000);
}


static int my_read_event(struct confmgr_info *info, gii_event *event, 
			 struct timeval *timeout)
{
	if (giiEventPoll(info->stem, emAll, timeout)) {
		giiEventRead(info->stem, event, emAll);
		return 1;
	}

	return 0;
}

static void my_set_color(struct gg_stem *stem,
		enum confmgr_style style,
		int is_box)
{
	ggi_pixel bg, fg;

	switch (style) {
	case CONFMGR_STYLE_BACKGROUND:
	case CONFMGR_STYLE_SECTION_BACKGROUND:
	case CONFMGR_STYLE_TEST_BACKGROUND:
	    	bg = fg = black;
		break;

	case CONFMGR_STYLE_HEADING_TEXT:
	        bg = black; fg = white;
		break;

	case CONFMGR_STYLE_HEADING_HIGHLIGHT:
	        bg = black; fg = br_yellow;
		break;

	case CONFMGR_STYLE_ITEM_TEXT:
	    	bg = grey; fg = white;
		break;

	case CONFMGR_STYLE_ITEM_CURRENT:
	    	bg = red; fg = br_white;
		break;

	case CONFMGR_STYLE_ITEM_HIGHLIGHT:
	    	bg = green; fg = br_white;
		break;

	case CONFMGR_STYLE_BINDING_TEXT:
	    	bg = blue; fg = white;
		break;

	case CONFMGR_STYLE_BINDING_HIGHLIGHT:
	    	bg = cyan; fg = br_white;
		break;

	default:
	        bg = grey; fg = white;
		break;
	}

	if (is_box) {
		ggiSetGCForeground(stem, bg);
	} else {
		ggiSetGCBackground(stem, bg);
		ggiSetGCForeground(stem, fg);
	}
}

static void my_draw_box(struct confmgr_info *info,
                        enum confmgr_style style,
			int x, int y, int w, int h)
{
	my_set_color(info->stem, style, 1);
	ggiDrawBox(info->stem, x, y, w, h);
}

static void my_draw_text(struct confmgr_info *info,
                         enum confmgr_style style,
                         enum confmgr_font font,
			 int x, int y, const char *text)
{
	my_set_color(info->stem, style, 0);
	ggiPuts(info->stem, x, y, text);
}

static void my_draw_bar(struct confmgr_info *info,
			gic_state state,
			int x, int y, int w, int h)
{
	float frac;
	int part;

	if (state == GIC_NOACTION) {
		ggiSetGCForeground(info->stem, blue);
		ggiDrawBox(info->stem, x, y, w, h);
		return;
	}

	frac = (float) (state - GIC_STATE_MIN) /
	       (float) (GIC_STATE_MAX - GIC_STATE_MIN);
	
	part = (int) (frac * (float) w);
	
	ggiSetGCForeground(info->stem, red);
	ggiDrawBox(info->stem, x, y, w, h);

	if (part > 0) {
		ggiSetGCForeground(info->stem, br_yellow);
		ggiDrawBox(info->stem, x, y, part, h);
	}
}

static void my_flush(struct confmgr_info *info)
{
	ggiFlush(info->stem);
}

static void my_make_sound(struct confmgr_info *info,
                          enum confmgr_sound sound)
{
	switch (sound) {

	    /* ... */

	    default:
	    	/* silence */
		break;
	}
}


static struct confmgr_info my_info =
{
	NULL,		 /* handle: filled in later */

	NULL,		 /* head: filled in later */

	NULL, NULL,	 /* private stuff */

	{ -1, -1 },	 /* screen & char sizes: filled in later */
	{ -1, -1 },
	{ -1, -1 },

	19, 19, 11, 11,  /* max lengths */
	
	{  1,  1 },	 /* gaps (last two filled in later) */
	{ -1, -1 },
	{ -1, -1 },

	{ 0, 0, 0, 0 },  /* borders */
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },

	{ 0, 0, 0, 0 },  /* boxes */
	{ 0, 0, 0, 0 },
	{ 0, 0, 0, 0 },

	0,	/* flags */

	&my_read_event,    /* callback API */
	&my_draw_box,
	&my_draw_text,
	&my_draw_bar,
	&my_flush,
	&my_make_sound
};


int main(int argc, const char * const argv[])
{
	FILE *fp;
	int err;

	const char *filename = "confmgrdemo.gic";
	struct gg_stem *stem;
	ggi_mode mode;

	
	/* handle args */
	if (argc > 1) {
		filename = argv[1];
	}
	
	/* initialize */
	err = ggInit();
	if (err < 0) {
		fprintf(stderr, "Initializing libgg failed\n");
		exit(1);
	}

	stem = ggNewStem(libgii, libggi, libgiigic, NULL);
	if (stem == NULL) {
		ggPanic("Creating a stem failed\n");
	}

	gicOpen(stem, NULL, NULL);
	my_info.stem = stem;

	/* read in config file */

	fp = fopen(filename, "r");
	if (fp == NULL) {
		ggPanic("Couldn't open config file.\n");
	}
	
	my_info.head = gicHeadRead(stem, fp);
	fclose(fp);
	
	if (my_info.head == NULL) {
		ggPanic("Error reading config file.\n");
	}
	

	/* now open a LibGGI visual */
	ggiOpen(stem, NULL);
	ggiSetFlags(stem, GGIFLAG_ASYNC);

	ggiParseMode("", &mode);

	ggiCheckMode(stem, &mode);
	if (ggiSetMode(stem, &mode) != 0) {
		ggPanic("Unable to set mode.\n");
	}
	
	ggiSetColorfulPalette(stem);

	setup_colors(stem);

	my_info.screen_size.x = mode.virt.x;
	my_info.screen_size.y = mode.virt.y;
	
	ggiGetCharSize(stem, &my_info.small_size.x,
	                    &my_info.small_size.y);

	my_info.big_size    = my_info.small_size;
	my_info.item_gap    = my_info.small_size;
	my_info.binding_gap = my_info.small_size;


	/* Invoke the config manager */
	
	err = gicConfigManager(&my_info);
	if (err) {
		fprintf(stderr, "ERROR (%d) from config manager.\n", err);
	}


	/* clean up */

	ggiClose(stem);
	gicClose(stem);
	ggDelStem(stem);
	ggExit();

	return 0;
}
