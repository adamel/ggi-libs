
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

int		gicFeatureAttachRecognizer(gic_feature *feature, gic_recognizer *recognizer,void *privdata)
{
	gic_recognizerlist *listitem;

	if (NULL==(listitem=malloc(sizeof(gic_recognizerlist))))
		return -1;	/* NOMEM */
	listitem->next=feature->recognizers;
	listitem->recognizer=recognizer;
	listitem->privdata  =privdata;
	feature->recognizers=listitem;

	return 0;
}

int		gicFeatureDetachRecognizer(gic_feature *feature, gic_recognizer *recognizer,void *privdata)
{
	gic_recognizerlist *listitem,**last;

	for(listitem=*(last=&feature->recognizers);
		listitem!=NULL;listitem=*(last=&listitem->next))
	{
		if (listitem->recognizer==recognizer &&
		    listitem->privdata  ==privdata     ) {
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

int	gicFeatureWrite	(gic_feature *feature,FILE *where)
{
	gic_recognizerlist *listitem;

	fprintf(where,"gic:      Feature \"%s\" \"%s\"\n",
		feature->name,feature->shortname);
	for(listitem=feature->recognizers;listitem!=NULL;listitem=listitem->next)
	{
		gicRecognizerWrite(listitem,where);
	}
	fprintf(where,"gic:      Feature END\n");

	return 0;
}
