
#include <ggi/gic.h>

gic_context    *gicContextAllocate	(char *name)
{
	gic_context *ret;
	
	if ((ret=malloc(sizeof(gic_context)))) {
		strcpy(ret->name,name);
		ret->controls=NULL;
	}
	return ret;
}

void		gicContextFree		(gic_context *context)
{
	free(context);
}

int		gicContextAttachControl	(gic_context *context,gic_control *control)
{
	gic_controllist *listitem;

	if (NULL==(listitem=malloc(sizeof(gic_controllist))))
		return -1;	/* NOMEM */
	listitem->next=context->controls;
	listitem->control=control;
	context->controls=listitem;

	return 0;
}
int		gicContextDetachControl	(gic_context *context,gic_control *control)
{
	gic_controllist *listitem,**last;

	for(listitem=*(last=&context->controls);
		listitem!=NULL;listitem=*(last=&listitem->next))
	{
		if (listitem->control==control) {
			*last=listitem->next;
			free(listitem);
			return 0;
		}
	}
	return -1;
}

gic_control  *gicContextLookupControl	(gic_context *context,const char *name)
{
	gic_controllist *listitem;

	for(listitem=context->controls;
		listitem!=NULL;listitem=listitem->next)
	{
		if (0==strcmp(listitem->control->name,name)) {
			return listitem->control;
		}
	}
	return NULL;
}

int             gicContextHandleEvent(gic_context *context, gii_event *event)
{
	gic_controllist *listitem;
	int rc=0;

	/* Check all features ... */
	for(listitem=context->controls;listitem!=NULL;
		listitem=listitem->next) {
			rc+=gicControlHandleEvent(listitem->control,event);
	}
	return rc;
}

int	gicContextWrite	(gic_context *context,FILE *where)
{
	gic_controllist *listitem;

	fprintf(where,"gic:  Context \"%s\"\n",context->name);
	for(listitem=context->controls;listitem!=NULL;listitem=listitem->next)
	{
		gicControlWrite(listitem->control,where);
	}
	fprintf(where,"gic:  Context END\n");

	return 0;
}

gic_context	*gicContextRead(FILE *where)
{
	gic_context	*context;
	gic_control	*control;
	char buffer[1024],*hlp;

	fgets(buffer, sizeof(buffer), where);
	if ( 0==strncmp("gic:  Context \"",buffer,15) && 
	     (hlp=strchr(buffer+15,'"')) ) {
		*hlp='\0';	/* Terminate string */
		context=gicContextAllocate(buffer+15);
		if (NULL==context) return NULL;

		/* Attention: The last gicControlRead will fail, as it reads
		 * the gic:  Context END. This is intended behaviour. It detects
		 * the end of the controls.
		 */
		while( (control=gicControlRead(where)) )
			gicContextAttachControl(context,control);

		return context;
	}
	return NULL;
}

int	gicContextMapActions	(gic_context *context,gic_actionlist *actions)
{
	gic_controllist *listitem;

	for(listitem=context->controls;listitem!=NULL;listitem=listitem->next)
	{
		gicControlMapActions(listitem->control,actions);
	}

	return 0;
}

int		gicContextFindConflict	  (gic_context *context, gic_recognizer *rec,gic_recognizer **start_and_return,gic_feature **optional)
{
	int rc;
	gic_controllist *listitem;

	for(listitem=context->controls;listitem!=NULL;listitem=listitem->next)
	{
		if ((rc=gicControlFindConflict(listitem->control,rec,start_and_return,optional))) {
			return rc;
		}
	}
	return 0;
}
