/*
 * (c) 1998 Andreas Beck for The GGI project
 * 
 * This LibGIC module is a very simple parser for KeyPress Events.
 *
 */

#include <ggi/gic.h>

struct keypress
{ enum mode { LABEL, CODE, SYMBOL } mode;
  int value;
};

int key_check(gic_recognizerlist *ctrl,gii_event *event)
{
	return 99;
}

int    key_detect(gic_recognizerlist *ctrl,gii_event *event)
{}

/*
 * Privatedata format is :
 * mode (0-2)  value (hex, 4 digits)
 * modes are : KeyLabel (0), Keycode (1), KeySymbol (2)
 * value is the appropriate value of the corresponding field.
 */
 
int    key_write_pvtdata(gic_recognizerlist *ctrl,char *string,int maxlen)
{
	struct keypress *keyp=ctrl->privdata;

	if (maxlen<7) {
		*string='\0';return -1;
	}
	sprintf(string,"%c %4x",'0'+keyp->mode,keyp->value);

	return 0;
}

int    key_read_pvtdata(gic_recognizerlist *ctrl,const char *string)
{
	struct keypress *keyp=ctrl->privdata;
	char hlp;

	sscanf(string,"%c %x",&hlp,&keyp->value);
	keyp->mode=hlp-'0';

	return 0;
}

void   key_free_pvtdata(gic_recognizerlist *ctrl)
{
	struct keypress *keyp=ctrl->privdata;

	free(keyp);ctrl->privdata=NULL;
	
	return;
}

int    key_get_name(gic_recognizerlist *ctrl,char *string,int maxlen)
{
	struct keypress *keyp=ctrl->privdata;
	char hlpstr[30];

	switch(keyp->mode)
	{ case LABEL :	sprintf(hlpstr,"L%4x",keyp->value);break;
	  case CODE  :	sprintf(hlpstr,"C%4x",keyp->value);break;
	  case SYMBOL:	sprintf(hlpstr,"S%4x",keyp->value);break;
	}
	strncpy(string,hlpstr,maxlen);
	return 0;
}


static gic_recognizer mycontrols= {
	"Key",
	key_check,
	key_get_name,
	key_write_pvtdata,
	key_read_pvtdata,
	key_free_pvtdata,
	key_detect
};
