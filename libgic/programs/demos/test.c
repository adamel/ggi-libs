#include <ggi/gic.h>

void my_action(gic_actionlist *action,gic_feature *feature,int newstate,gic_flag flag,int recnum)
{
	printf("my_action(%s) called with newstate=0x%x,pridata=%p,flag=%x.\n",
		action->name,newstate,action->privdata,flag);
	return;
}

void my_action2(gic_actionlist *action,gic_feature *feature,int newstate,gic_flag flag,int recnum)
{
	printf("my_action2(%s) called with newstate=0x%x,pridata=%p,flag=%x.\n",
		action->name,newstate,action->privdata,flag);
	return;
}

gic_actionlist actionmapping[]= {
	{NULL,"mynextaction",my_action2,NULL},
	{NULL,"myprevaction",my_action2,(void *)0x12345678},
	{NULL,NULL,NULL,NULL}
};

int main(void)
{
	gic_head	*head;
	gic_head	*head2;
	gic_context	*menu,*game;
	gic_control	*menu_ctrl,*bosskey;
	gic_feature	*next,*prev,*level_down,*level_up,*select,*escape;
	gic_feature	*boss;
	gic_recognizer	*keyrec;
	FILE 		*config;
	
	gic_recognizer	*trainresult;

	int error;
	struct { int x,y; } keydata = {0,0x41};
	gii_event	event;

	gicInit();

	head=gicHeadAllocate	("My first test application");
	printf("Allocated a head: %p.\n",head);

	menu=gicContextAllocate	("Menu context");
	printf("Allocated menu context: %p.\n",menu);

	game=gicContextAllocate	("Game context");
	printf("Allocated game context: %p.\n",game);

	error=gicHeadAttachContext(head,menu);
	printf("Attached menu context to head: %d.\n",error);
	error=gicHeadAttachContext(head,game);
	printf("Attached game context to head: %d.\n",error);

	menu_ctrl=gicControlAllocate("menu","menu");
	printf("Allocated menu_ctrl control: %p.\n",menu_ctrl);
	bosskey=gicControlAllocate("Boss Key","boss");
	printf("Allocated bosskey control: %p.\n",bosskey);

	error=gicContextAttachControl(menu,menu_ctrl);
	printf("Attached menu_ctrl control to menu: %d.\n",error);
	error=gicContextAttachControl(menu,bosskey);
	printf("Attached bosskey control to menu: %d.\n",error);

	next=gicFeatureAllocate("next","next");
	printf("Allocated next feature: %p.\n",next);
	prev=gicFeatureAllocate("prev","prev");
	printf("Allocated prev feature: %p.\n",prev);

	error=gicControlAttachFeature(menu_ctrl,next);
	printf("Attached next feature to menu_ctrl: %d.\n",error);
	error=gicControlAttachFeature(menu_ctrl,prev);
	printf("Attached prev feature to menu_ctrl: %d.\n",error);
	
	printf("Registered key recognizer ...: %p.\n",keyrec);
	error=gicFeatureAttachRecognizerDriver(next,keyrec,&keydata);
	printf("Attached recognizer to next with NULL: %d.\n",error);

	error=gicFeatureAttachAction(next,my_action,NULL,"mynextaction");
	printf("Attached my_action to next with NULL: %d.\n",error);
	error=gicFeatureAttachAction(next,my_action,next,"my_2nd_next_action");
	printf("Attached my_action to next with next: %d.\n",error);
	error=gicFeatureAttachAction(prev,my_action,prev,"myprevaction");
	printf("Attached my_action to prev with prev: %d.\n",error);
	
	gicFeatureActivate(next,0x1234,0,0);
	gicFeatureActivate(prev,0x5678,0,0);

	error=gicFeatureDetachAction(next,my_action,next,NULL);
	printf("Detached my_action from next with next: %d.\n",error);
	gicFeatureActivate(next,0x9abc,0,0);
	printf("Manual activation ends.\n");

	printf("(Re)mapping all events.\n");
	gicHeadMapActions(head,actionmapping);

	gicFeatureActivate(next,0x1234,0,0);
	gicFeatureActivate(prev,0x5678,0,0);

	error=gicFeatureDetachAction(next,my_action,next,NULL);
	printf("Detached my_action from next with next: %d.\n",error);
	gicFeatureActivate(next,0x9abc,0,0);
	printf("Manual activation ends.\n");

	printf("Context handling events.\n");
	event.any.type=evCommand;
	gicContextHandleEvent(menu, &event);

	event.any.type=evKeyPress;
	event.key.sym=0x41;
	event.key.label=0x40;
	gicContextHandleEvent(menu, &event);

	event.any.type=evKeyPress;
	event.key.label=0x41;
	gicContextHandleEvent(menu, &event);

	event.any.type=evKeyRelease;
	gicContextHandleEvent(menu, &event);
	
	trainresult=NULL;
	error=gicRecognizerTrainStart(&trainresult);
	printf("gicRecognizerTrain init returned: %d,%p.\n",error,trainresult);

	event.any.type=evKeyPress;
	event.key.sym=0x41;
	event.key.label=0x40;
	error=gicRecognizerTrain(&trainresult,&event);
	printf("gicRecognizerTrain event returned: %d,%p.\n",error,trainresult);

	event.any.type=evKeyRelease;
	event.key.sym=0x41;
	event.key.label=0x40;
	error=gicRecognizerTrain(&trainresult,&event);
	printf("gicRecognizerTrain event returned: %d,%p.\n",error,trainresult);

	error=gicFeatureAttachRecognizerDriver(prev,trainresult->driver,trainresult->privdata);
	printf("Attached found recognizer to prev: %d.\n",error);
	trainresult->privdata=NULL;	/* Prevent it from being free()ed. */

	error=gicRecognizerTrainStop(&trainresult);
	printf("gicRecognizerTrain exit returned: %d,%p.\n",error,trainresult);
	
	config=fopen("test.cfg","w+");
	gicHeadWrite(head,config);
	rewind(config);
	head2=gicHeadRead(config);
	gicHeadWrite(head2,stdout);
	fclose(config);

	error=gicFeatureDetachAction(next,my_action,NULL,NULL);
	printf("Detached my_action from next with NULL: %d.\n",error);
	error=gicFeatureDetachAction(prev,my_action,prev,NULL);
	printf("Detached my_action from prev with prev: %d.\n",error);

	error=gicControlDetachFeature(menu_ctrl,next);
	printf("Detached next feature from menu_ctrl: %d.\n",error);
	error=gicControlDetachFeature(menu_ctrl,prev);
	printf("Detached prev feature from menu_ctrl: %d.\n",error);

	error=gicContextDetachControl(menu,menu_ctrl);
	printf("Detached menu_ctrl control from menu: %d.\n",error);
	error=gicContextDetachControl(menu,bosskey);
	printf("Detached bosskey control from menu: %d.\n",error);

	error=gicHeadDetachContext(head,menu);
	printf("Detached menu context from head: %d.\n",error);
	error=gicHeadDetachContext(head,game);
	printf("Detached game context from head: %d.\n",error);

	gicFeatureFree(next);
	gicFeatureFree(prev);

	gicControlFree(menu_ctrl);
	gicControlFree(bosskey);

	gicContextFree(game);
	gicContextFree(menu);

	gicHeadFree(head);

	return 0;
}

