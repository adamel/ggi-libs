/*
 * demo.c - (c) 1999 Andreas Beck   becka@ggi-project.org
 *
 * This is a demonstration of LibGII's functions and can be used as a
 * reference programming example.
 *
 *   This software is placed in the public domain and can be used freely
 *   for any purpose. It comes without any kind of warranty, either
 *   expressed or implied, including, but not limited to the implied
 *   warranties of merchantability or fitness for a particular purpose.
 *   Use it at your own risk. the author is not responsible for any damage
 *   or consequences raised by use or inability to use this program.
 */

#include <ggi/gic.h>
#include <ggi/ggi.h>

ggi_visual_t	vis;
ggi_pixel	white,black;
int sx,sy;

/* First we define some "actions". Actions are called, whenever a LibGIC
 * "feature" (that is something you want to control) changes state.
 *
 * Depending on your programming model, you will either directly use that
 * for callback functions or rather map the actions to a function that
 * posts program-events.
 *
 */

void boss_action(gic_actionlist *action,gic_feature *feature,int newstate)
{
	exit(999);
}

enum directions {UP,DOWN,LEFT,RIGHT};
int directions[RIGHT+1]={UP,DOWN,LEFT,RIGHT};

void turn_action(gic_actionlist *action,gic_feature *feature,int newstate)
{
	switch(*((int *)action->privdata)) {
		case UP:
			ggiSetGCForeground(vis,black);
			ggiDrawBox(vis,sx/2-10,0,20,sy/2);
			ggiSetGCForeground(vis,white);
			ggiDrawBox(vis,sx/2-10,sy/2-newstate/(GIC_STATE_MAX/(sy/2.2)),20,newstate/(GIC_STATE_MAX/(sy/2.2)));
			break;
		case DOWN:
			ggiSetGCForeground(vis,black);
			ggiDrawBox(vis,sx/2-10,sy/2,20,sy-1);
			ggiSetGCForeground(vis,white);
			ggiDrawBox(vis,sx/2-10,sy/2,20,newstate/(GIC_STATE_MAX/(sy/2.2)));
			break;
		case LEFT:
			ggiSetGCForeground(vis,black);
			ggiDrawBox(vis,0,sy/2-10,sx/2,20);
			ggiSetGCForeground(vis,white);
			ggiDrawBox(vis,sx/2-newstate/(GIC_STATE_MAX/(sx/2.2)),sy/2-10,newstate/(GIC_STATE_MAX/(sx/2.2)),20);
			break;
		case RIGHT:
			ggiSetGCForeground(vis,black);
			ggiDrawBox(vis,sx/2,sy/2-10,sx-1,20);
			ggiSetGCForeground(vis,white);
			ggiDrawBox(vis,sx/2,sy/2-10,newstate/(GIC_STATE_MAX/(sx/2.2)),20);
			break;
	}
}

/* As one cannot reliably save function mappings, you need a table for 
 * mapping between action-names (like "mynextaction") and the functions
 * (like my_action()) you want to be called and their "privdata" argument
 * which can be used to distinguish multiple different features, that
 * essentially call the same action function.
 */

gic_actionlist actionmapping[]= {
	{NULL,"boss",		boss_action,	NULL},
	{NULL,"turn_up",	turn_action,	&directions[UP]},
	{NULL,"turn_down",	turn_action,	&directions[DOWN]},
	{NULL,"turn_left",	turn_action,	&directions[LEFT]},
	{NULL,"turn_right",	turn_action,	&directions[RIGHT]},
	{NULL,NULL,NULL,NULL}
};

void training(gic_context *context,char *Control,char *Feature)
{
	int error;
	gic_recognizerlist	*trainresult,*trainremain;
	gii_event	event;
	gic_feature	*feature;
	gic_control	*control;

	control=gicContextLookupControl(context,Control);
	feature=gicControlLookupFeature(control,Feature);
	printf("Training: %s(%p),%s(%p).\n",Control,control,Feature,feature);

	trainresult=NULL;
	error=gicRecognizerTrain(&trainresult,NULL);

	do {
		ggiEventRead(vis,&event,emAll);
		error=gicRecognizerTrain(&trainresult,&event);
	} while(event.any.type!=evKeyPress || event.key.sym!=GIIUC_Escape );

	if (trainresult) {
		trainremain=trainresult->next;
		error=gicFeatureAttachRecognizerlist(feature,trainresult);
	}

	error=gicRecognizerTrain(&trainremain,NULL);
}

/* Now for the main routine, which just demonstrates how a LibGIC using
 * program looks like.
 */
int main(void)
{
	/* gic_head is a type that stores a collection of different
	 * "contexts". A typical application will have several contexts,
	 * as you will want different actions to be invoked, when you
	 * are using the cursors inside say the game engine or in a
	 * configuration menu.
	 */
	gic_head	*head;

	/* This demo features two such contexts:
	 */
	gic_context	*menu,*game;

	/* The "real" LibGIC configuration info is read from a file.
	 * Note, that LIbGIC configuration info is human-readable, line
	 * oriented, and you can detected LibGIC generated lines by the
	 * "gic:" prefix. This should allow you to insert LibGIC data
	 * in about any style configuration file. Remember, that LibGIC
	 * configuration data size is variable, as you can add/delete
	 * bindings.
	 */
	FILE		*config;
	
	/* LibGIC is designed to get input from gii_events. In case you 
	 * are not using LibGII for input (why ?), you'll need to convert
	 * to LibGII event format. The recognizers need to understand
	 * the shall parse ...
	 */
	gii_event	event;

	/* Initialize LibGIC
	 */
	gicInit();

	/* Read in the config file. Yes it is that simple.
	 */
	config=fopen("ggidemo.gic","r");
	head=gicHeadRead(config);
	fclose(config);

	/* Now look up the contexts in the head. You could as well store 
	 * individual contexts, but this is much more convenient.
	 */
	menu=gicHeadLookupContext(head,"Menu context");
	game=gicHeadLookupContext(head,"Game context");
	printf("Looked up contexts game=%p menu=%p.\n",game,menu);

	/* We have the structure, but actions are not completely mapped yet,
	 * as there is no way to portably store function addresses and contents
	 * of "void *privdata". Use the mapping table shown above to re-
	 * establish those.
	 */
	printf("(Re)mapping all events.\n");
	gicHeadMapActions(head,actionmapping);

	/* Now we are set. We now use LibGGI to get events and send 
	 * them to LibGIC. 
	 */
	 
	ggiInit();
	vis=ggiOpen(NULL);
	ggiSetGraphMode(vis,GGI_AUTO,GGI_AUTO,GGI_AUTO,GGI_AUTO,GT_AUTO);
	{
		ggi_mode	mode;
		ggi_color	color;
		ggiGetMode(vis,&mode);
		sx=mode.visible.x;
		sy=mode.visible.y;
		color.r=color.g=color.b=0;
		black=ggiMapColor(vis,&color);
		color.r=color.g=color.b=0xffff;
		white=ggiMapColor(vis,&color);
	}

	printf("Training: Press the keys followed by ESC.\n");
	training(game,"Turning","up");
	training(game,"Turning","down");
	training(game,"Turning","left");
	training(game,"Turning","right");
	/* gicHeadWrite(head,stdout); */

	while(1) {
		ggiEventRead(vis,&event,emAll);
		gicContextHandleEvent(game, &event);
	}

	gicExit();
	return 0;
}
