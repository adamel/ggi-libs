/*
 * (c) 1998 Andreas Beck for The GGI project
 * 
 * This LibGIC module is a very simple parser for KeyPress Events.
 *
 */

#include <ggi/gic.h>

struct keypress
{ enum mode { LABEL, BUTTON, SYMBOL, NUM_MODES} mode;
  int value;
};

static char modemap[NUM_MODES]="LBS";

static int chkkey(struct keypress *kp,gii_event *event)
{
	switch(kp->mode) {
		case LABEL:
			return event->key.label==kp->value;
		case BUTTON:
			return event->key.button==kp->value;
		case SYMBOL:
			return event->key.sym==kp->value;
		default:
			return 0;
	}
	return 0;
}

static gic_state key_check(gic_recognizerlist *ctrl,gii_event *event)
{
	printf("Keys: Check with %p,%p.\n",ctrl,event);

	switch(event->any.type) {
		case evKeyPress:
		case evKeyRepeat:
			return chkkey(ctrl->privdata,event) ? 
				GIC_STATE_MAX : GIC_NOACTION;
		case evKeyRelease:
			return chkkey(ctrl->privdata,event) ? 
				GIC_STATE_MIN : GIC_NOACTION;
	}
	return GIC_NOACTION;
}

int    key_detect(gic_recognizerlist *ctrl,gii_event *event)
{
	return 42;
}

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
	sprintf(string,"%c %04x",modemap[keyp->mode],keyp->value);

	return 0;
}

int    key_read_pvtdata(gic_recognizerlist *ctrl,const char *string)
{
	struct keypress *keyp=ctrl->privdata;
	char hlp;
	int x;

	sscanf(string,"%c %x",&hlp,&keyp->value);
	for(x=0;x<NUM_MODES;x++)
	{
		if (hlp==modemap[0]) {
			keyp->mode=x;
			break;
		}
	}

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
	  case BUTTON:	sprintf(hlpstr,"B%4x",keyp->value);break;
	  case SYMBOL:	sprintf(hlpstr,"S%4x",keyp->value);break;
	  default:	break;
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

gic_recognizer *key_init(void)
{
	return gicRecognizerRegister(&mycontrols);
}
