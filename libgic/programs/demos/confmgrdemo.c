/*
 * confmgrdemo.c
 *
 * (c) 1999 Andrew Apted  <andrew@ggi-project.org>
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

#include <ggi/gic.h>
#include <ggi/gic_confmgr.h>
#include <ggi/ggi.h>


static ggi_visual_t vis;
static ggi_mode     mode;

static ggi_color black     = { 0x0000, 0x0000, 0x0000 };
static ggi_color dk_grey   = { 0x4444, 0x4444, 0x4444 };
static ggi_color grey      = { 0x5555, 0x5555, 0x5555 };
static ggi_color white     = { 0xaaaa, 0xaaaa, 0xaaaa };
static ggi_color br_white  = { 0xffff, 0xffff, 0xffff };
static ggi_color red       = { 0xaaaa, 0x0000, 0x0000 };
static ggi_color br_red    = { 0xffff, 0x0000, 0x0000 };
static ggi_color blue      = { 0x0000, 0x0000, 0xaaaa };
static ggi_color br_blue   = { 0x0000, 0x0000, 0xffff };
static ggi_color cyan      = { 0x0000, 0xaaaa, 0xaaaa };
static ggi_color br_cyan   = { 0x0000, 0xffff, 0xffff };
static ggi_color green     = { 0x0000, 0xaaaa, 0x0000 };
static ggi_color br_green  = { 0x0000, 0xffff, 0x0000 };
static ggi_color yellow    = { 0xaaaa, 0xaaaa, 0x0000 };
static ggi_color br_yellow = { 0xffff, 0xffff, 0x0000 };


static int my_read_event(confmgr_info *info, gii_event *event, 
			 struct timeval *timeout)
{
	if (ggiEventPoll(vis, emAll, timeout)) {
		ggiEventRead(vis, event, emAll);
		return 1;
	}

	return 0;
}

static void my_set_color(confmgr_style style, int is_box)
{
	ggi_pixel bg, fg;

	switch (style) {
	
	    case CONFMGR_STYLE_BACKGROUND:
	    case CONFMGR_STYLE_SECTION_BACKGROUND:
	    	bg = ggiMapColor(vis, &black); 
		fg = bg;
		break;

	    case CONFMGR_STYLE_SECTION_HIGHLIGHT:
	    	bg = ggiMapColor(vis, &dk_grey); 
		fg = bg;
		break;
	        
	    case CONFMGR_STYLE_HEADING_TEXT:
	        bg = ggiMapColor(vis, &black);
		fg = ggiMapColor(vis, &white);
		break;

	    case CONFMGR_STYLE_HEADING_HIGHLIGHT:
	        bg = ggiMapColor(vis, &black);
		fg = ggiMapColor(vis, &br_yellow);
		break;

	    case CONFMGR_STYLE_ITEM_CURRENT:
	    	bg = ggiMapColor(vis, &red);
		fg = ggiMapColor(vis, &br_white);
		break;

	    case CONFMGR_STYLE_ITEM_HIGHLIGHT:
	    	bg = ggiMapColor(vis, &green);
		fg = ggiMapColor(vis, &br_white);
		break;

	    case CONFMGR_STYLE_BINDING_TEXT:
	    	bg = ggiMapColor(vis, &blue);
		fg = ggiMapColor(vis, &white);
		break;

	    case CONFMGR_STYLE_BINDING_HIGHLIGHT:
	    	bg = ggiMapColor(vis, &cyan);
		fg = ggiMapColor(vis, &br_white);
		break;

#if 0
	    case CONFMGR_STYLE_MAINMENU_HIGHLIGHT:
	    	bg = ggiMapColor(vis, &green);
		fg = ggiMapColor(vis, &br_white);
		break;

	    case CONFMGR_STYLE_MESSAGE:
	    case CONFMGR_STYLE_ERROR:

	    case CONFMGR_STYLE_MAINMENU:
	    case CONFMGR_STYLE_CONTEXT:
	    case CONFMGR_STYLE_CONTROL:
	    case CONFMGR_STYLE_FEATURE:
#endif
	    
	    default:
	        bg = ggiMapColor(vis, &grey);
		fg = ggiMapColor(vis, &white);
		break;
	}

#if 0
	if (fg == bg) {
	        /* Generally undersirable, having background and
		 * foreground the same.
		 */
		fg = ~fg;
	}
#endif
	
	if (is_box) {
		ggiSetGCForeground(vis, bg);
	} else {
		ggiSetGCBackground(vis, bg);
		ggiSetGCForeground(vis, fg);
	}
}

static void my_draw_box(confmgr_info *info,
                        confmgr_style style,
			int x, int y, int w, int h)
{
	my_set_color(style, 1);

	ggiDrawBox(vis, x, y, w, h);
}

static void my_draw_text(confmgr_info *info,
                         confmgr_style style,
			 int x, int y, char *text)
{
	my_set_color(style, 0);

	ggiPuts(vis, x, y, text);
}

static void my_draw_bar(confmgr_info *info,
			gic_state state,
			int x, int y, int w, int h)
{
	if (state == GIC_NOACTION) {
		ggiSetGCForeground(vis, ggiMapColor(vis, &blue));
		ggiDrawBox(vis, x, y, w, h);
		return;
	}

    {
	float frac = (float) (state - GIC_STATE_MIN) /
	             (float) (GIC_STATE_MAX - GIC_STATE_MIN);
	
	int part = (int) (frac * (float) w);
	
	ggiSetGCForeground(vis, ggiMapColor(vis, &red));
	ggiDrawBox(vis, x, y, w, h);

	if (part > 0) {
		ggiSetGCForeground(vis, ggiMapColor(vis, &br_yellow));
		ggiDrawBox(vis, x, y, part, h);
	}
    }
}

static void my_flush(confmgr_info *info)
{
	ggiFlush(vis);
}

static void my_make_sound(confmgr_info *info,
                          confmgr_sound sound)
{
	switch (sound) {

	    /* ... */

	    default:
	    	/* silence */
		break;
	}
}


static confmgr_info my_info =
{
	NULL,    /* head: filled in later */

	NULL, NULL,  /* appl_priv & manager_priv */

	{ 0, 0 },    /* screen & char sizes: filled in later */
	{ 0, 0 },

	{ 0, 0 },    /* extra sizes */
	{ 0, 0 },
	{ 0, 0 },
	{ 0, 0 },

	0,	/* flags */

	&my_read_event,    /* callback API */
	&my_draw_box,
	&my_draw_text,
	&my_draw_bar,
	&my_flush,
	&my_make_sound
};


static void no_action(gic_actionlist *action, 
		      gic_feature *feature, int newstate,gic_flag flag)
{
	/* do nothing */
}

gic_actionlist actionmapping[] = 
{
	{ NULL, "turn_up",    no_action, NULL },
	{ NULL, "turn_down",  no_action, NULL },
	{ NULL, "turn_left",  no_action, NULL },
	{ NULL, "turn_right", no_action, NULL },
	
	{ NULL,NULL,NULL,NULL}
};

int main(int argc, char **argv, char **envp)
{
	FILE *fp;

	int err;

	char *filename = "confmgrdemo.gic";

	
	/* handle args */

	if (argc > 1) {
		filename = argv[1];
	}
	
	/* initialize */

	if (gicInit() < 0) {
		ggiPanic("Couldn't init GIC\n");
	}
	if (ggiInit() < 0) {
		ggiPanic("Couldn't init GGI\n");
	}

	/* read in config file */

	fp = fopen(filename, "r");

	if (fp == NULL) {
		ggiPanic("Couldn't open config file.\n");
	}
	
	my_info.head = gicHeadRead(fp);
	fclose(fp);
	
	if (my_info.head == NULL) {
		ggiPanic("Error reading config file.\n");
	}
	
	printf("(Re)mapping all events.\n");
	gicHeadMapActions(my_info.head, actionmapping);

	/* now open a LibGGI visual */

	vis = ggiOpen(NULL);
	
	ggiSetFlags(vis, GGIFLAG_ASYNC);

	ggiParseMode("", &mode);

	if (ggiSetMode(vis, &mode) != 0) {
		ggiPanic("Unable to set mode.\n");
	}
	
	ggiSetColorfulPalette(vis);

	/* inoke the config manager */
	
	my_info.screen_size.x = mode.virt.x;
	my_info.screen_size.y = mode.virt.y;
	
	ggiGetCharSize(vis, &my_info.char_size.x,
	                    &my_info.char_size.y);

	err = gicConfigManager(&my_info);

	if (err) {
		fprintf(stderr, "ERROR (%d) from config manager.\n", err);
	}

	ggiClose(vis);

	ggiExit();
	gicExit();

	return 0;
}
