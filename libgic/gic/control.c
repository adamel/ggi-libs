
#include <ggi/gic.h>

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

gic_feature  *gicControlLookupFeature	(gic_control *control,const char *name)
{
	gic_featurelist *listitem;

	for(listitem=control->features;
		listitem!=NULL;listitem=listitem->next)
	{
		if (0==strcmp(listitem->feature->name,name)) {
			return listitem->feature;
		}
	}
	return NULL;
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

int	gicControlWrite	(gic_control *control,FILE *where)
{
	gic_featurelist *listitem;

	fprintf(where,"gic:    Control \"%s\" \"%s\"\n",
		control->name,control->shortname);
	for(listitem=control->features;listitem!=NULL;listitem=listitem->next)
	{
		gicFeatureWrite(listitem->feature,where);
	}
	fprintf(where,"gic:    Control END\n");

	return 0;
}

gic_control	*gicControlRead(FILE *where)
{
	gic_control	*control;
	gic_feature	*feature;
	char buffer[1024],*hlp,*hlp2;

	fgets(buffer, sizeof(buffer), where);
	control=NULL;

	if ( 0==strncmp("gic:    Control \"",buffer,17) && 
	     (hlp=strchr(buffer+17,'"')) ) {
		*hlp='\0';	/* Terminate string */
		if ( (hlp =strchr(hlp+1,'"')) &&
		     (hlp2=strchr(hlp+1,'"')) ) {
			*hlp2='\0';
			control=gicControlAllocate(buffer+17,hlp+1);
		} 
		if (NULL==control) return NULL;

		/* Attention: The last gicContextRead will fail, as it reads
		 * the gic:Head END. This is intended behaviour. It detects
		 * the end of the contexts.
		 */
		while( (feature=gicFeatureRead(where)) )
			gicControlAttachFeature(control,feature);

		return control;
	}
	return NULL;
}

int	gicControlMapActions	(gic_control *control,gic_actionlist *actions)
{
	gic_featurelist *listitem;

	for(listitem=control->features;listitem!=NULL;listitem=listitem->next)
	{
		gicFeatureMapActions(listitem->feature,actions);
	}

	return 0;
}

int		gicControlFindConflict	  (gic_control *control, gic_recognizer *rec,gic_recognizer **start_and_return,gic_feature **optional)
{
	gic_featurelist *listitem;
	int rc;

	for(listitem=control->features;listitem!=NULL;listitem=listitem->next)
	{
		if ((rc=gicFeatureFindConflict(listitem->feature,rec,start_and_return))) {
			if (optional)
				*optional=listitem->feature;
			return rc;
		}
	}
	return 0;
}
