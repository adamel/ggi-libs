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
	return 1;
}

static struct trainingstate {
	int label,button,sym;
} trainingstate;

static int    key_train(gic_recognizer **ctrl,gii_event *event)
{
	struct keypress kp;
	int rc;

	DPRINT_LIBS("Keys: Training with %p,%p.\n",ctrl,event);

	rc=0;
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
				if (trainingstate.label == event->key.label &&
				    trainingstate.label != GIIK_VOID) {
					kp.mode=LABEL;
					kp.value=event->key.label;
					rc+=keys_register(ctrl,&kp,GIC_STATE_MAX);
					DPRINT_LIBS("Keys: Would register label mode ...\n");
				}
				if (trainingstate.sym == event->key.sym &&
				    trainingstate.sym != GIIK_VOID) {
					kp.mode=SYMBOL;
					kp.value=event->key.sym;
					rc+=keys_register(ctrl,&kp,GIC_STATE_MAX-1);
					DPRINT_LIBS("Keys: Would register symbol mode ...\n");
				}
				if (trainingstate.button == event->key.button &&
				    trainingstate.button != GIIK_VOID) {
					kp.mode=BUTTON;
					kp.value=event->key.button;
					rc+=keys_register(ctrl,&kp,GIC_STATE_MAX-2);
					DPRINT_LIBS("Keys: Would register button mode ...\n");
				}
		}
	} else {
		trainingstate.sym=
		trainingstate.label=
		trainingstate.button=GIIK_VOID;
		DPRINT_LIBS("Keys: Initialized training state.\n");
	}
	return rc;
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
	{ case LABEL :	*hlpstr='L';break;
	  case BUTTON:	*hlpstr='B';break;
	  case SYMBOL:	*hlpstr='S';break;
	  default:	break;
	}
	if (GII_KTYP(keyp->value)==GII_KT_LATIN1) {
		sprintf(hlpstr+1," %c",GII_KVAL(keyp->value));
		if (GII_KVAL(keyp->value)<32) {
			sprintf(hlpstr+1,"^%c",GII_KVAL(keyp->value)+64);
		}
		switch(keyp->value) {
			case GIIUC_BackSpace	: strcpy(hlpstr+1,"<--");break;
			case GIIUC_Tab		: strcpy(hlpstr+1,"<->");break;
			case GIIUC_Linefeed	: strcpy(hlpstr+1,"<LF>");break;
			case GIIUC_Return	: strcpy(hlpstr+1,"<CR>");break;
			case GIIUC_Escape	: strcpy(hlpstr+1,"<Esc>");break;
			case GIIUC_Delete	: strcpy(hlpstr+1,"<Del>");break;
		}
	} else if (GII_KTYP(keyp->value)==GII_KT_FN) {
		sprintf(hlpstr+1,"<F%d>",GII_KVAL(keyp->value));
	} else {
		sprintf(hlpstr+1,"%4x",keyp->value);
		switch(keyp->value) {
			case GIIUC_BackSpace	: strcpy(hlpstr+1,"<--");break;
			case GIIK_CapsLock	: strcpy(hlpstr+1,"<Caps>");break;
			case GIIK_NumLock	: strcpy(hlpstr+1,"<NumLock>");break;
			case GIIK_ScrollLock	: strcpy(hlpstr+1,"<ScrLock>");break;
			case GIIK_ScrollForw	: strcpy(hlpstr+1,"<ScrForward>");break;
			case GIIK_ScrollBack	: strcpy(hlpstr+1,"<ScrBack>");break;

			case GIIK_Undo		: strcpy(hlpstr+1,"<Undo>");break;
			case GIIK_Redo		: strcpy(hlpstr+1,"<Redo>");break;
			case GIIK_Menu		: strcpy(hlpstr+1,"<Menu>");break;
			case GIIK_Cancel	: strcpy(hlpstr+1,"<Cancel>");break;
			case GIIK_PrintScreen	: strcpy(hlpstr+1,"<PrtScr>");break;
			case GIIK_Execute	: strcpy(hlpstr+1,"<Exec>");break;
			case GIIK_Find		: strcpy(hlpstr+1,"<Find>");break;
			case GIIK_Begin		: strcpy(hlpstr+1,"<Begin>");break;
			case GIIK_Clear		: strcpy(hlpstr+1,"<Clear>");break;
			case GIIK_Insert	: strcpy(hlpstr+1,"<Insert>");break;
			case GIIK_Select	: strcpy(hlpstr+1,"<Select>");break;
			case GIIK_Macro		: strcpy(hlpstr+1,"<Macro>");break;
			case GIIK_Help		: strcpy(hlpstr+1,"<Help>");break;
			case GIIK_Do		: strcpy(hlpstr+1,"<Do>");break;
			case GIIK_Pause		: strcpy(hlpstr+1,"<Stop>");break;
			case GIIK_ModeSwitch	: strcpy(hlpstr+1,"<ModeSwitch>");break;

			case GIIK_Up		: strcpy(hlpstr+1,"<Up>");break;
			case GIIK_Down		: strcpy(hlpstr+1,"<Down>");break;
			case GIIK_Left		: strcpy(hlpstr+1,"<Left>");break;
			case GIIK_Right		: strcpy(hlpstr+1,"<Right>");break;
			case GIIK_PageUp	: strcpy(hlpstr+1,"<PageUp>");break;
			case GIIK_PageDown	: strcpy(hlpstr+1,"<PageDown>");break;
			case GIIK_Home		: strcpy(hlpstr+1,"<Home>");break;
			case GIIK_End		: strcpy(hlpstr+1,"<End>");break;

			case GIIK_P0		: strcpy(hlpstr+1,"<KP0>");break;
			case GIIK_P1		: strcpy(hlpstr+1,"<KP1>");break;
			case GIIK_P2		: strcpy(hlpstr+1,"<KP2>");break;
			case GIIK_P3		: strcpy(hlpstr+1,"<KP3>");break;
			case GIIK_P4		: strcpy(hlpstr+1,"<KP4>");break;
			case GIIK_P5		: strcpy(hlpstr+1,"<KP5>");break;
			case GIIK_P6		: strcpy(hlpstr+1,"<KP6>");break;
			case GIIK_P7		: strcpy(hlpstr+1,"<KP7>");break;
			case GIIK_P8		: strcpy(hlpstr+1,"<KP8>");break;
			case GIIK_P9		: strcpy(hlpstr+1,"<KP9>");break;
			case GIIK_PA		: strcpy(hlpstr+1,"<KPA>");break;
			case GIIK_PB		: strcpy(hlpstr+1,"<KPB>");break;
			case GIIK_PC		: strcpy(hlpstr+1,"<KPC>");break;
			case GIIK_PD		: strcpy(hlpstr+1,"<KPD>");break;
			case GIIK_PE		: strcpy(hlpstr+1,"<KPE>");break;
			case GIIK_PF		: strcpy(hlpstr+1,"<KPF>");break;

			case GIIK_PPlus		: strcpy(hlpstr+1,"<KP+>");break;
			case GIIK_PMinus	: strcpy(hlpstr+1,"<KP->");break;
			case GIIK_PStar		: strcpy(hlpstr+1,"<KP*>");break;
			case GIIK_PSlash	: strcpy(hlpstr+1,"<KP/>");break;
			case GIIK_PEnter	: strcpy(hlpstr+1,"<KP Enter>");break;
			case GIIK_PComma	: strcpy(hlpstr+1,"<KP,>");break;
			case GIIK_PDot		: strcpy(hlpstr+1,"<KP.>");break;
			case GIIK_PPlusMinus	: strcpy(hlpstr+1,"<KP+/->");break;
			case GIIK_PParenLeft	: strcpy(hlpstr+1,"<KP(>");break;
			case GIIK_PParenRight	: strcpy(hlpstr+1,"<KP)>");break;
			case GIIK_PSpace	: strcpy(hlpstr+1,"<KP Space>");break;
			case GIIK_PTab		: strcpy(hlpstr+1,"<KP Tab>");break;
			case GIIK_PBegin	: strcpy(hlpstr+1,"<KP Begin>");break;
			case GIIK_PInsert	: strcpy(hlpstr+1,"<KP Insert>");break;
			case GIIK_PEqual	: strcpy(hlpstr+1,"<KP=>");break;
			case GIIK_PSeparator	: strcpy(hlpstr+1,"<KP Sep>");break;
			case GIIK_PHash		: strcpy(hlpstr+1,"<KP#>");break;

			case GIIK_PF0		: strcpy(hlpstr+1,"<KPF0>");break;
			case GIIK_PF1		: strcpy(hlpstr+1,"<KPF1>");break;
			case GIIK_PF2		: strcpy(hlpstr+1,"<KPF2>");break;
			case GIIK_PF3		: strcpy(hlpstr+1,"<KPF3>");break;
			case GIIK_PF4		: strcpy(hlpstr+1,"<KPF4>");break;
			case GIIK_PF5		: strcpy(hlpstr+1,"<KPF6>");break;
			case GIIK_PF6		: strcpy(hlpstr+1,"<KPF6>");break;
			case GIIK_PF7		: strcpy(hlpstr+1,"<KPF7>");break;
			case GIIK_PF8		: strcpy(hlpstr+1,"<KPF8>");break;
			case GIIK_PF9		: strcpy(hlpstr+1,"<KPF9>");break;

#if 0	/* We will need to differentiate labe/symbol here */
			case GIIK_Shift		: strcpy(hlpstr+1,"<Shift>");break;
			case GIIK_Ctrl		: strcpy(hlpstr+1,"<Ctrl>");break;
			case GIIK_Alt		: strcpy(hlpstr+1,"<Alt>");break;
			case GIIK_Meta		: strcpy(hlpstr+1,"<Meta>");break;
			case GIIK_Super		: strcpy(hlpstr+1,"<Super>");break;
			case GIIK_Hyper		: strcpy(hlpstr+1,"<Hyper>");break;
			case GIIK_Top		: strcpy(hlpstr+1,"<Top>");break;
			case GIIK_Front		: strcpy(hlpstr+1,"<Front>");break;
#endif

			case GIIK_ShiftL	: strcpy(hlpstr+1,"<ShiftLeft>");break;
			case GIIK_ShiftR	: strcpy(hlpstr+1,"<ShiftRight>");break;
			case GIIK_CtrlL		: strcpy(hlpstr+1,"<CtrlLeft>");break;
			case GIIK_CtrlR		: strcpy(hlpstr+1,"<CtrlRight>");break;
			case GIIK_AltL		: strcpy(hlpstr+1,"<AltLeft>");break;
			case GIIK_AltR		: strcpy(hlpstr+1,"<AltRight>");break;
			case GIIK_MetaL		: strcpy(hlpstr+1,"<MetaLeft>");break;
			case GIIK_MetaR		: strcpy(hlpstr+1,"<MetaRight>");break;
			case GIIK_SuperL	: strcpy(hlpstr+1,"<SuperLeft>");break;
			case GIIK_SuperR	: strcpy(hlpstr+1,"<SuperRight>");break;
			case GIIK_HyperL	: strcpy(hlpstr+1,"<HyperLeft>");break;
			case GIIK_HyperR	: strcpy(hlpstr+1,"<HyperRight>");break;
			case GIIK_TopL		: strcpy(hlpstr+1,"<TopLeft>");break;
			case GIIK_TopR		: strcpy(hlpstr+1,"<TopRight>");break;
			case GIIK_FrontL	: strcpy(hlpstr+1,"<FrontLeft>");break;
			case GIIK_FrontR	: strcpy(hlpstr+1,"<FrontRight>");break;
		}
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

int	key_get_opposite (gic_recognizer *recognizer,gic_recognizer **opposite)
{
	return -1;	/* FIXME */
}

static gic_recognizerdriver mycontrols= {
	"Key",
	key_check,
	key_get_name,
	key_write_pvtdata,
	key_read_pvtdata,
	key_free_pvtdata,
	key_train,
	key_check_conflict,
	key_get_opposite,
};

int key_init(void)
{
	return gicRecognizerDriverRegister(&mycontrols);
}
