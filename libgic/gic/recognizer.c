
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
