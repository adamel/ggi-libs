
#include <ggi/gic.h>

gic_feature    *gicFeatureAllocate	  (char *name,char *shortname)
{
	gic_feature *ret;

	if ((ret=malloc(sizeof(gic_feature)))) {
		strcpy(ret->name,name);
		strcpy(ret->shortname,shortname);
		ret->recognizers=NULL;
		ret->actions=NULL;
	}
	return ret;
}

void		gicFeatureFree		  (gic_feature *feature)
{
	free(feature);
}

int		gicFeatureAttachRecognizer(gic_feature *feature, gic_recognizer *recognizer)
{
	gic_recognizerlist *listitem;

	if (NULL==(listitem=malloc(sizeof(gic_recognizerlist))))
		return -1;	/* NOMEM */
	listitem->next=feature->recognizers;
	listitem->recognizer=recognizer;
	feature->recognizers=listitem;

	return 0;
}

int		gicFeatureDetachRecognizer(gic_feature *feature, gic_recognizer *recognizer)
{
	gic_recognizerlist *listitem,**last;

	for(listitem=*(last=&feature->recognizers);
		listitem!=NULL;listitem=*(last=&listitem->next))
	{
		if (listitem->recognizer==recognizer) {
			*last=listitem->next;
			free(listitem);
			return 0;
		}
	}
	return -1;
}

int		gicFeatureAttachAction	  (gic_feature *feature, void (*action)(gic_feature *feature,int newstate,void *privdata), void *privdata)
{
	gic_actionlist *listitem;

	if (NULL==(listitem=malloc(sizeof(gic_actionlist))))
		return -1;	/* NOMEM */
	listitem->next=feature->actions;
	listitem->action=action;
	listitem->privdata=privdata;
	feature->actions=listitem;

	return 0;
}

int		gicFeatureDetachAction	  (gic_feature *feature, void (*action)(gic_feature *feature,int newstate,void *privdata), void *privdata)
{
	gic_actionlist *listitem,**last;

	for(listitem=*(last=&feature->actions);
		listitem!=NULL;listitem=*(last=&listitem->next))
	{
		if (listitem->action==action && listitem->privdata==privdata) {
			*last=listitem->next;
			free(listitem);
			return 0;
		}
	}
	return -1;
}

int             gicFeatureActivate        (gic_feature *feature, int newstate)
{
	gic_actionlist *listitem;

	/* Call all actions ... */
	for(listitem=feature->actions;listitem!=NULL;
		listitem=listitem->next) {
		listitem->action(feature,newstate,listitem->privdata);
	}
	feature->state=newstate;
	return 0;
}

int             gicFeatureHandleEvent(gic_feature *feature, gii_event *event)
{
	gic_recognizerlist *listitem;
	int rc=0;
	int hlp;

	/* Call all recognizers, and if they return >=0 the actions ... */
	for(listitem=feature->recognizers;listitem!=NULL;
		listitem=listitem->next) {
		if ( 0 <= (hlp=listitem->recognizer->
				check(listitem,event))) {
			gicFeatureActivate(feature,hlp);
			rc++;
		}
	}
	return rc;
}

gic_control    *gicControlAllocate	(char *name,char *shortname)
{
	gic_control *ret;

	if ((ret=malloc(sizeof(gic_control)))) {
		strcpy(ret->name,name);
		strcpy(ret->shortname,shortname);
		ret->features=NULL;
	}
	return ret;
}

void		gicControlFree		(gic_control *control)
{
	free(control);
}

int		gicControlAttachFeature	(gic_control *control,gic_feature *feature)
{
	gic_featurelist *listitem;

	if (NULL==(listitem=malloc(sizeof(gic_featurelist))))
		return -1;	/* NOMEM */
	listitem->next=control->features;
	listitem->feature=feature;
	control->features=listitem;

	return 0;
}

int		gicControlDetachFeature	(gic_control *control,gic_feature *feature)
{
	gic_featurelist *listitem,**last;

	for(listitem=*(last=&control->features);
		listitem!=NULL;listitem=*(last=&listitem->next))
	{
		if (listitem->feature==feature) {
			*last=listitem->next;
			free(listitem);
			return 0;
		}
	}
	return -1;
}

int             gicControlHandleEvent(gic_control *control, gii_event *event)
{
	gic_featurelist *listitem;
	int rc=0;

	/* Check all features ... */
	for(listitem=control->features;listitem!=NULL;
		listitem=listitem->next) {
			rc+=gicFeatureHandleEvent(listitem->feature,event);
	}
	return rc;
}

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
