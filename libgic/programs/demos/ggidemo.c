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
#include <ggi/gic_aclib_lazy.h>
#include <ggi/ggi.h>

ggi_visual_t	vis;
ggi_pixel	white,black,red;
int sx,sy;


/* First we define some "actions". Actions are called, whenever a LibGIC
 * "feature" (that is something you want to control) changes state.
 *
 * Depending on your programming model, you will either directly use that
 * for callback functions or rather map the actions to a function that
 * posts program-events.
 *
 */

/* Programming model 1: Directly executing the requested action. 
 * Very simple, but not always easily doable, as you might want to 
 * interrupt running loops and such.
 */
void boss_action(gic_handle_t hand, gic_actionlist *action,gic_feature *feature,int newstate,gic_flag flag,int recnum)
{
	gicClose(hand);
	gicExit();
	ggiClose(vis);
	ggiExit();
	exit(999);
}

enum directions {UP,DOWN,LEFT,RIGHT};
int directions[RIGHT+1]={UP,DOWN,LEFT,RIGHT};

void turn_action(gic_handle_t hand, gic_actionlist *action,gic_feature *feature,int newstate,gic_flag flag,int recnum)
{
	switch(*((int *)action->privdata)) {
		case UP:
			ggiSetGCForeground(vis,black);
			ggiDrawBox(vis,sx/2-10,0,20,sy/2);
			ggiSetGCForeground(vis,(flag & GIC_FLAG_PULSE) ? red : white);
			ggiDrawBox(vis,sx/2-10,sy/2-newstate/(GIC_STATE_MAX/(sy/2.2)),20,newstate/(GIC_STATE_MAX/(sy/2.2)));
			break;
		case DOWN:
			ggiSetGCForeground(vis,black);
			ggiDrawBox(vis,sx/2-10,sy/2,20,sy-1);
			ggiSetGCForeground(vis,(flag & GIC_FLAG_PULSE) ? red : white);
			ggiDrawBox(vis,sx/2-10,sy/2,20,newstate/(GIC_STATE_MAX/(sy/2.2)));
			break;
		case LEFT:
			ggiSetGCForeground(vis,black);
			ggiDrawBox(vis,0,sy/2-10,sx/2,20);
			ggiSetGCForeground(vis,(flag & GIC_FLAG_PULSE) ? red : white);
			ggiDrawBox(vis,sx/2-newstate/(GIC_STATE_MAX/(sx/2.2)),sy/2-10,newstate/(GIC_STATE_MAX/(sx/2.2)),20);
			break;
		case RIGHT:
			ggiSetGCForeground(vis,black);
			ggiDrawBox(vis,sx/2,sy/2-10,sx-1,20);
			ggiSetGCForeground(vis,(flag & GIC_FLAG_PULSE) ? red : white);
			ggiDrawBox(vis,sx/2,sy/2-10,newstate/(GIC_STATE_MAX/(sx/2.2)),20);
			break;
	}
	ggiFlush(vis);
}

#define CHEATCOOKIE 0x68b9d7f0

void cheat_action(gic_handle_t hand, gic_actionlist *action,gic_feature *feature,int newstate,gic_flag flag,int recnum)
{
#if 0
	printf("Cheat: %08x\n",newstate);  /* Use that to find out the cookie ... */
#endif
	if (newstate!=CHEATCOOKIE) return;

	ggiSetGCBackground(vis,black);
	ggiSetGCForeground(vis,white);
	ggiPuts(vis,rand()%(sx-80),rand()%(sy-10),"Cheater !");
	ggiFlush(vis);
}

/* Programming model 2: Changing some global state variables.
 * This is not too nice, but simple and effective.
 */
struct globalstate {
	gic_state	mainmenu;
} globalstate;

void action_setstate(gic_handle_t hand, gic_actionlist *action,gic_feature *feature,int newstate,gic_flag flag,int recnum)
{
	*((gic_state *)action->privdata)=newstate;
}

/* Programming model 3: Use a predefined action handling system. The "lazy"
 * handler is a relatively sophisticated default case handler for the
 * average programmer (hence the name).
 */

gicAclibLazyData lazydata;

/* As one cannot reliably save function mappings, you need a table for 
 * mapping between action-names (like "mynextaction") and the functions
 * (like my_action()) you want to be called and their "privdata" argument
 * which can be used to distinguish multiple different features, that
 * essentially call the same action function.
 */

gic_actionlist actionmapping[]= {
	{NULL,"boss",		boss_action,	NULL},
	{NULL,"cheat",		cheat_action,	NULL},
	{NULL,"lazy",		gicAclibLazyAction,	&lazydata},
	{NULL,"turn_up",	turn_action,		&directions[UP]},
	{NULL,"turn_down",	turn_action,		&directions[DOWN]},
	{NULL,"turn_left",	turn_action,		&directions[LEFT]},
	{NULL,"turn_right",	turn_action,		&directions[RIGHT]},
	{NULL,"mainmenu",	action_setstate,	&globalstate.mainmenu},
	{NULL,NULL,NULL,NULL}
};

void training(gic_handle_t hand, gic_context *context,char *Control,char *Feature)
{
	int error,numold;
	char buffer[128],buffer2[128];
	gic_recognizer	*trainresult,*trainremain,*conflict;
	gii_event	event;
	gic_feature	*feature,*conffeat;
	gic_control	*control;

	ggiSetGCForeground(vis,black);
	ggiFillscreen(vis);
	ggiSetGCForeground(vis,white);
	ggiSetGCForeground(vis,white);
	ggiSetGCBackground(vis,black);
	ggiPuts(vis,10,10,"Training mode. Press the keys you want bound to the action and then <Esc>.");

	control=gicContextLookupControl(hand, context,Control);
	feature=gicControlLookupFeature(hand, control,Feature);
	sprintf(buffer,"Training: %-10s(%p),%-10s(%p).",Control,control,Feature,feature);
	ggiPuts(vis,10,30,buffer);
	
	for(numold=0;;numold++) {
		conflict=gicFeatureGetRecognizer(hand, feature,numold);
		if (NULL==conflict) break;
		gicRecognizerGetName(hand, conflict,buffer2,sizeof(buffer2));
		sprintf(buffer,"Binding %d: %-40s",numold,buffer2);
		ggiPuts(vis,10,70+10*numold,buffer);
	}
	ggiFlush(vis);

	trainresult=NULL;
	retrain:
	error=gicRecognizerTrainStart(hand, &trainresult);
	ggiFlush(vis);

	do {
		ggiEventRead(vis,&event,emAll);
		error=gicRecognizerTrain(hand, &trainresult,&event);
		sprintf(buffer,"Traning RC = %4d",error);
		ggiPuts(vis,10,50,buffer);
		if (error>0) {
			
			for(numold=0,trainremain=trainresult;trainremain;numold++,trainremain=trainremain->next) {
				gicRecognizerGetName(hand, trainremain,buffer2,sizeof(buffer2));
				sprintf(buffer,"Train %d: %-37s",numold,buffer2);
				ggiPuts(vis,sx/2,70+10*numold,buffer);
			}
		}
		ggiFlush(vis);
	} while(event.any.type!=evKeyPress || event.key.sym!=GIIUC_Escape );

	if (trainresult) {
		ggiPuts(vis,10,50,"Checking for conflicts ...");
		conflict=NULL;
		ggiFlush(vis);

		while((error=gicContextFindConflict(hand, context,trainresult,&conflict,&conffeat)))
		{
			gicRecognizerGetName(hand, conflict,buffer2,sizeof(buffer2));
			sprintf(buffer,"Found conflict, class=%x at %p [%-30s]",error,conflict,buffer2);
			ggiPuts(vis,10,50,buffer);
			sprintf(buffer,"Conflict is with feature %s(%p).",conffeat->name,conffeat);
			ggiPuts(vis,10,70,buffer);
			ggiFlush(vis);
			if (error>=GIC_C_ALWAYSATSAMETIME)
				goto retrain;
		}

		trainremain=trainresult->next;
		error=gicFeatureAttachRecognizer(hand, feature,trainresult);
		error=gicRecognizerTrainStop(hand, &trainremain);
	}

	ggiPuts(vis,10,50,"Training o.k. ...         ");
	for(numold=0;;numold++) {
		conflict=gicFeatureGetRecognizer(hand, feature,numold);
		if (NULL==conflict) break;
		gicRecognizerGetName(hand, conflict,buffer2,sizeof(buffer2));
		sprintf(buffer,"NewBinding %d: %-37s",numold,buffer2);
		ggiPuts(vis,10,70+10*numold,buffer);
	}
	ggiFlush(vis);
	sleep(1);
}

void main_menu(gic_handle_t hand, gic_context *menu,gic_context *game)
{
	gii_event event;

	ggiSetGCForeground(vis,black);
	ggiFillscreen(vis);
	ggiSetGCForeground(vis,white);
	ggiPuts(vis,10,10,"Menu mode.");
	ggiFlush(vis);

	training(hand, game,"Turning","up");
	training(hand, game,"Turning","down");
	training(hand, game,"Turning","left");
	training(hand, game,"Turning","right");
	training(hand, game,"Boss Key","lazy");

	ggiSetGCForeground(vis,black);
	ggiFillscreen(vis);
	ggiSetGCForeground(vis,white);
	ggiPuts(vis,10,10,"Training done. Now test them !");
	ggiFlush(vis);
}

/* Now for the main routine, which just demonstrates how a LibGIC using
 * program looks like.
 */
int main(void)
{
	/* gic_handle_t is an opaque handle to any instance of LibGIC running.
	 */
	gic_handle_t	handle;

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
	handle=gicOpen(NULL);

	gicAclibLazyReset(&lazydata);

	/* Read in the config file. It it is not there, create it from the
	 * compiled in default. Yes - it is that simple.
	 */
	config=fopen("ggidemo.gic","r");
	if (!config) {
		config=fopen("ggidemo.gic","w");
		gicWriteDefaultConfig(config);
		fclose(config);
		config=fopen("ggidemo.gic","r");
	}
	head=gicHeadRead(handle,config);
	fclose(config);

	/* Now look up the contexts in the head. You could as well store 
	 * individual contexts, but this is much more convenient.
	 */
	menu=gicHeadLookupContext(handle, head,"Menu context");
	game=gicHeadLookupContext(handle, head,"Game context");
	printf("Looked up contexts game=%p menu=%p.\n",game,menu);

	/* We have the structure, but actions are not completely mapped yet,
	 * as there is no way to portably store function addresses and contents
	 * of "void *privdata". Use the mapping table shown above to re-
	 * establish those.
	 */
	printf("(Re)mapping all events.\n");
	gicHeadMapActions(handle, head,actionmapping);

	/* Now we are set. We now use LibGGI to get events and send 
	 * them to LibGIC. 
	 */

	ggiInit();		/* Initialize LibGGI */
	vis=ggiOpen(NULL);	/* Open a visual */
	ggiSetFlags(vis,GGIFLAG_ASYNC);	/* Go to async Mode */
	ggiSetGraphMode(vis,GGI_AUTO,GGI_AUTO,GGI_AUTO,GGI_AUTO,GT_AUTO);	/* Set any mode the target likes */
	ggiSetColorfulPalette(vis);

	{
		ggi_mode	mode;
		ggi_color	color;

		ggiGetMode(vis,&mode);	/* read back the mode and */
		sx=mode.visible.x;	/* remember the geometry  */
		sy=mode.visible.y;

		color.r=color.g=color.b=0;	/* get us black and white */
		black=ggiMapColor(vis,&color);	/* pixelvalues to work with. */
		color.r=color.g=color.b=0xffff;
		white=ggiMapColor(vis,&color);
		color.r=0xffff;color.g=color.b=0;
		red=ggiMapColor(vis,&color);
	}



	while(1) {
		ggiEventRead(vis,&event,emAll);
		gicContextHandleEvent(handle, game, &event);
		if (globalstate.mainmenu>GIC_STATE_MIDDLE) {
			main_menu(handle, menu,game);
		}
		ggiSetGCForeground(vis,black);
		ggiDrawBox(vis,0,0,sx,20);
		ggiSetGCForeground(vis,white);
		ggiDrawBox(vis,0,0,sx*((double)gicAclibLazyGetstate(&lazydata)/GIC_STATE_MAX),20);
		ggiFlush(vis);
	}

	gicClose(handle);
	gicExit();
	ggiClose(vis);
	ggiExit();
	return 0;
}
