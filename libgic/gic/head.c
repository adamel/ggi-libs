
#include <ggi/gic.h>


gic_head *gicHeadAllocate	(char *name)
{
	gic_head *ret;
	
	if ((ret=malloc(sizeof(gic_head)))) {
		strcpy(ret->name,name);
		ret->contexts=NULL;
	}
	return ret;
}

void	  gicHeadFree		(gic_head *head)
{
	free(head);
}

int	  gicHeadAttachContext	(gic_head *head,gic_context *context)
{
	gic_contextlist *listitem;

	if (NULL==(listitem=malloc(sizeof(gic_contextlist))))
		return -1;	/* NOMEM */
	listitem->next=head->contexts;
	listitem->context=context;
	head->contexts=listitem;

	return 0;
}

int	  gicHeadDetachContext	(gic_head *head,gic_context *context)
{
	gic_contextlist *listitem,**last;

	for(listitem=head->contexts,last=&head->contexts;
		listitem!=NULL;listitem=*(last=&listitem->next))
	{
		if (listitem->context==context) {
			*last=listitem->next;
			free(listitem);
			return 0;
		}
	}
	return -1;
}

gic_context  *gicHeadLookupContext	(gic_head *head,const char *name)
{
	gic_contextlist *listitem;

	for(listitem=head->contexts;
		listitem!=NULL;listitem=listitem->next)
	{
		if (0==strcmp(listitem->context->name,name)) {
			return listitem->context;
		}
	}
	return NULL;
}

int	gicHeadWrite	(gic_head *head,FILE *where)
{
	gic_contextlist *listitem;

	fprintf(where,"gic:Head \"%s\"\n",head->name);
	for(listitem=head->contexts;listitem!=NULL;listitem=listitem->next)
	{
		gicContextWrite(listitem->context,where);
	}
	fprintf(where,"gic:Head END\n");

	return 0;
}

gic_head	*gicHeadRead(FILE *where)
{
	gic_context	*context;
	gic_head	*head;
	char buffer[1024],*hlp;

	fgets(buffer, sizeof(buffer), where);
	if ( 0==strncmp("gic:Head \"",buffer,10) && 
	     (hlp=strchr(buffer+10,'"'))) {
		*hlp='\0';	/* Terminate string */
		head=gicHeadAllocate(buffer+10);
		if (head==NULL) return NULL;

		/* Attention: The last gicContextRead will fail, as it reads
		 * the gic:Head END. This is intended behaviour. It detects
		 * the end of the contexts.
		 */
		while( (context=gicContextRead(where)) )
			gicHeadAttachContext(head,context);

		return head;
	}
	return NULL;
}

int	gicHeadMapActions	(gic_head *head,gic_actionlist *actions)
{
	gic_contextlist *listitem;

	for(listitem=head->contexts;listitem!=NULL;listitem=listitem->next)
	{
		gicContextMapActions(listitem->context,actions);
	}

	return 0;
}
