
#include <ggi/gic.h>

static gic_recognizerlist *all_recognizers=NULL;

gic_recognizer *gicRecognizerRegister  (gic_recognizer *recognizer)
{
	gic_recognizerlist *listitem;

	if (NULL==(listitem=malloc(sizeof(gic_recognizerlist))))
		return NULL;	/* NOMEM */
	listitem->next=all_recognizers;
	listitem->recognizer=recognizer;
	all_recognizers=listitem;
	return recognizer;
}

int		gicRecognizerUnregister(gic_recognizer *recognizer)
{
	gic_recognizerlist *listitem,**last;

	for(listitem=*(last=&all_recognizers);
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

gic_recognizer	*gicRecognizerLookup(const char *name)
{
	gic_recognizerlist *listitem;

	for(listitem=all_recognizers;
		listitem!=NULL;listitem=listitem->next)
	{
		if (0==strcmp(listitem->recognizer->drivername,name)) {
			return listitem->recognizer;
		}
	}
	return NULL;
}

int	gicRecognizerWrite (gic_recognizerlist *recognizerlist,FILE *where)
{
	char buffer[1024];
	fprintf(where,"gic:        Recognizer \"%s\"\n",recognizerlist->recognizer->drivername);
	recognizerlist->recognizer->
		write_pvtdata(recognizerlist,buffer,sizeof(buffer));
	fprintf(where,"gic:          \"%s\"\n",buffer);
	fprintf(where,"gic:        Recognizer END\n");

	return 0;
}

int	gicRecognizerTrain(gic_recognizerlist **recognizerlist,gii_event *event)
{
	gic_recognizerlist *listitem,*lastitem;

	if (event==NULL) {	/* Start a new training sequence. */

		for(listitem=*recognizerlist;listitem!=NULL;)
		{
			if (listitem->privdata) free(listitem->privdata);
			lastitem=listitem;
			listitem=listitem->next;
			free(lastitem);
		}
		*recognizerlist=NULL;
	}
	for(listitem=all_recognizers;listitem!=NULL;listitem=listitem->next)
	{
		listitem->recognizer->
			train(recognizerlist,event);
	}
	return 0;
}

int	gicRecognizerTrainAdd(gic_recognizerlist **recognizerlist,gic_recognizerlist *newone)
{
	gic_recognizerlist *listitem,**last;

	for(listitem=*(last=recognizerlist);
		listitem!=NULL;listitem=*(last=&listitem->next))
	{
		if (listitem->confidence<newone->confidence) {
			*last=newone;
			newone->next=listitem;
			return 0;
		}
	}
	*last=newone;
	newone->next=NULL;
	return 0;
}
