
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
