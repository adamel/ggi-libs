
#include <ggi/gic.h>

int	gicActionWrite (gic_actionlist *aclist,FILE *where)
{
	fprintf(where,"gic:        Action \"%s\"\n",aclist->name);
	fprintf(where,"gic:        Action END\n");
	return 0;
}

int	gicActionMapActions	(gic_actionlist *myact,gic_actionlist *actions)
{
	for(;actions->name;actions++)
	{
		if ( actions->name==myact->name || 
			strcmp(actions->name,myact->name)==0 ) {
			myact->action  =actions->action;
			myact->privdata=actions->privdata;
			return 0;
		}
	}
	return -1;
}
