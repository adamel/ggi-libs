/*
 * (c) 1998 Andreas Beck for The GGI project
 * 
 * This LibGIC module is a very simple parser for KeyPress Events.
 *
 */

#include <ggi/gic.h>
#include <ggi/internal/gic_debug.h>

struct keypress
{ enum mode { LABEL, BUTTON, SYMBOL, NUM_MODES} mode;
  int value;
};

static char modemap[NUM_MODES]="LBS";

static gic_recognizerdriver mycontrols;

static int chkkey(struct keypress *kp,gii_event *event)
{
	DPRINT_LIBS("Keys: keyEvent L%04x,B%04xS%04x [want %c,%04x].\n",
		event->key.label,event->key.button,event->key.sym,
		modemap[kp->mode],kp->value);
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

static gic_state key_check(gic_recognizer *ctrl,gii_event *event)
{
	DPRINT_LIBS("Keys: Check with %p,%p.\n",ctrl,event);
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

static int keys_register(gic_recognizer **ctrl,struct keypress *kp,gic_state state)
{
	gic_recognizer *rl;
	struct keypress *mkp;
	
	if (NULL==(rl =malloc(sizeof(gic_recognizer)))) return -1;
	if (NULL==(mkp=malloc(sizeof(struct keypress   )))) { free(rl); return -1;}
	
	memcpy(mkp,kp,sizeof(struct keypress));
	rl->driver=&mycontrols;
	rl->confidence=state;
	rl->privdata=mkp;
	gicRecognizerTrainAdd(ctrl,rl);
	return 0;
}

static struct trainingstate {
	int label,button,sym;
} trainingstate;

static int    key_train(gic_recognizer **ctrl,gii_event *event)
{
	struct keypress kp;

	DPRINT_LIBS("Keys: Training with %p,%p.\n",ctrl,event);

	if (event) {
		DPRINT_LIBS("Keys: Analyzing event ...\n");
		switch(event->any.type) {
			case evKeyPress:	/* O.K. remember the press */
				trainingstate.label =event->key.label;
				trainingstate.button=event->key.button;
				trainingstate.sym   =event->key.sym;
				DPRINT_LIBS("Keys: Remembering last pressed key ...\n");
				return 0;
			case evKeyRelease:
				DPRINT_LIBS("Keys: Checking released key ...\n");
				if (trainingstate.label ==event->key.label) {
					kp.mode=LABEL;
					kp.value=event->key.label;
					keys_register(ctrl,&kp,GIC_STATE_MAX);
					DPRINT_LIBS("Keys: Would register label mode ...\n");
				}
				if (trainingstate.sym ==event->key.sym) {
					kp.mode=SYMBOL;
					kp.value=event->key.sym;
					keys_register(ctrl,&kp,GIC_STATE_MAX-1);
					DPRINT_LIBS("Keys: Would register symbol mode ...\n");
				}
				if (trainingstate.button ==event->key.button) {
					kp.mode=BUTTON;
					kp.value=event->key.button;
					keys_register(ctrl,&kp,GIC_STATE_MAX-2);
					DPRINT_LIBS("Keys: Would register button mode ...\n");
				}
		}
	} else {
		trainingstate.sym=
		trainingstate.label=
		trainingstate.button=GIIK_VOID;
		DPRINT_LIBS("Keys: Initialized training state.\n");
	}
	return 0;
}

/*
 * Privatedata format is :
 * mode (0-2)  value (hex, 4 digits)
 * modes are : KeyLabel (0), Keycode (1), KeySymbol (2)
 * value is the appropriate value of the corresponding field.
 */
 
static int    key_write_pvtdata(gic_recognizer *ctrl,char *string,int maxlen)
{
	struct keypress *keyp=ctrl->privdata;

	if (maxlen<7) {
		*string='\0';return -1;
	}
	sprintf(string,"%c %04x",modemap[keyp->mode],keyp->value);

	return 0;
}

static int    key_read_pvtdata(gic_recognizer *ctrl,const char *string)
{
	struct keypress *keyp;
	char hlp;
	int x;

	keyp=ctrl->privdata=malloc(sizeof(struct keypress));
	sscanf(string,"%c %x",&hlp,&keyp->value);
	for(x=0;x<NUM_MODES;x++)
	{
		if (hlp==modemap[x]) {
			keyp->mode=x;
			break;
		}
	}

	return 0;
}

static void   key_free_pvtdata(gic_recognizer *ctrl)
{
	struct keypress *keyp=ctrl->privdata;

	free(keyp);ctrl->privdata=NULL;
	
	return;
}

static int    key_get_name(gic_recognizer *ctrl,char *string,int maxlen)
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

static int    key_check_conflict(gic_recognizer *ctrl,gic_recognizer *ctrl2)
{
	struct keypress *keyp =ctrl ->privdata;
	struct keypress *keyp2=ctrl2->privdata;

	if (ctrl==ctrl2) return GIC_C_ISSAME;
	if (ctrl->driver!=ctrl2->driver) return GIC_C_NOCONFLICT;

	if ( keyp->mode==keyp2->mode && keyp->value==keyp2->value )
		return GIC_C_ISSAME;

	return GIC_C_NOCONFLICT;
}

static gic_recognizerdriver mycontrols= {
	"Key",
	key_check,
	key_get_name,
	key_write_pvtdata,
	key_read_pvtdata,
	key_free_pvtdata,
	key_train,
	key_check_conflict
};

int key_init(void)
{
	return gicRecognizerDriverRegister(&mycontrols);
}
