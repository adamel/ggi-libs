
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

