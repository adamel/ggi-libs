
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
