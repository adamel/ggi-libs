
#include <ggi/gic.h>
#include <ggi/internal/gic_debug.h>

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

int		gicFeatureAttachRecognizerlist(gic_feature *feature, gic_recognizerlist *reclist)
{
	reclist->next=feature->recognizers;
	feature->recognizers=reclist;
	return 0;
}

int		gicFeatureAttachRecognizer(gic_feature *feature, gic_recognizer *recognizer,void *privdata)
{
	gic_recognizerlist *listitem;

	if (NULL==(listitem=malloc(sizeof(gic_recognizerlist))))
		return -1;	/* NOMEM */
	listitem->recognizer=recognizer;
	listitem->privdata  =privdata;
	return gicFeatureAttachRecognizerlist(feature,listitem);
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

int		gicFeatureAttachAction	  (gic_feature *feature, void (*action)(gic_actionlist *action,gic_feature *feature,int newstate), void *privdata, char *name)
{
	gic_actionlist *listitem;

	if (NULL==(listitem=malloc(sizeof(gic_actionlist))))
		return -1;	/* NOMEM */
	listitem->next=feature->actions;
	listitem->action=action;
	listitem->privdata=privdata;
	listitem->name=name;
	feature->actions=listitem;

	return 0;
}

int		gicFeatureDetachAction	  (gic_feature *feature, void (*action)(gic_actionlist *action,gic_feature *feature,int newstate), void *privdata, char *name)
{
	gic_actionlist *listitem,**last;

	for(listitem=*(last=&feature->actions);
		listitem!=NULL;listitem=*(last=&listitem->next))
	{
		if (listitem->action==action && listitem->privdata==privdata &&
			(listitem->name==name || name==NULL || 
				strcmp(listitem->name,name)==0 ) ) {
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
		listitem->action(listitem,feature,newstate);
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
	gic_actionlist     *listitem2;

	fprintf(where,"gic:      Feature \"%s\" \"%s\"\n",
		feature->name,feature->shortname);

	for(listitem=feature->recognizers;listitem!=NULL;listitem=listitem->next)
	{
		gicRecognizerWrite(listitem,where);
	}

	for(listitem2=feature->actions;listitem2!=NULL;listitem2=listitem2->next)
	{
		gicActionWrite(listitem2,where);
	}

	fprintf(where,"gic:      Feature END\n");

	return 0;
}

gic_feature	*gicFeatureRead(FILE *where)
{
	gic_feature		*feature;
	char buffer[1024],*hlp,*hlp2;

	fgets(buffer, sizeof(buffer), where);
	feature=NULL;

	if ( 0==strncmp("gic:      Feature \"",buffer,19) && 
	     (hlp=strchr(buffer+19,'"')) ) {
		*hlp='\0';	/* Terminate string */
		if ( (hlp =strchr(hlp+1,'"')) &&
		     (hlp2=strchr(hlp+1,'"')) ) {
			*hlp2='\0';
			feature=gicFeatureAllocate(buffer+19,hlp+1);
		} 
		if (NULL==feature) return NULL;

		/* Attention: The last gicContextRead will fail, as it reads
		 * the gic:Head END. This is intended behaviour. It detects
		 * the end of the contexts.
		 */
		fgets(buffer, sizeof(buffer), where);
		while(0==strncmp("gic:        Recognizer \"",buffer,24) &&
		     ( hlp=strchr(buffer+24,'"')) ) {
		     	gic_recognizerlist *reclist;
		     	gic_recognizer	*rc;
		     	*hlp='\0';

		     	rc=gicRecognizerLookup(buffer+24);
		     	reclist=NULL;
		     	if (rc) {
				if ((reclist=malloc(sizeof(gic_recognizerlist)))) {
					reclist->recognizer=rc;
					reclist->privdata  =NULL;
				     	gicFeatureAttachRecognizerlist(feature,reclist);
			     	}
			} else {
				DPRINT_CORE("Warning: unknown recognizer %s. Discarded.\n",buffer+24);
			}
			
			fgets(buffer, sizeof(buffer), where);
			if ( reclist &&
			     0==strncmp("gic:          \"",buffer,15) && 
	     		     (hlp=strchr(buffer+15,'"')) ) {
				*hlp='\0';	/* Terminate string */
				rc->read_pvtdata(reclist,buffer+15);
			}

			fgets(buffer, sizeof(buffer), where);	/* Skip Recognizer END */
			fgets(buffer, sizeof(buffer), where);	/* Read next entry */
		}
		while(0==strncmp("gic:        Action \"",buffer,20) && 
		     ( hlp=strchr(buffer+20,'"')) ) {
			*hlp='\0';	/* Terminate string */
			gicFeatureAttachAction(feature,NULL,NULL,strdup(buffer+20));

			fgets(buffer, sizeof(buffer), where);	/* Skip Action END */
			fgets(buffer, sizeof(buffer), where);	/* Read next entry */
		}

		return feature;
	}
	return NULL;
}

int	gicFeatureMapActions	(gic_feature *feature,gic_actionlist *actions)
{
	gic_actionlist *listitem;

	for(listitem=feature->actions;listitem!=NULL;listitem=listitem->next)
	{
		gicActionMapActions(listitem,actions);
	}

	return 0;
}
