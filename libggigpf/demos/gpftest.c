/*
******************************************************************************

   Demo of the GPF library.

   Authors:	2001 Christoph Egger	[Christoph_Egger@t-online.de]
  
   This code is placed in the public domain and may be used freely for any
   purpose.

   THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
   IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
   FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL
   THE AUTHOR(S) BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
   IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
   CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

******************************************************************************
*/

#include <stdio.h>
#include <stdlib.h>

#include <ggi/ggi.h>
#include <ggi/gpf.h>


static int do_demo(ggi_visual_t vis)
{
	gpf_handle_t handle;
	ggi_visual_t vis2 = NULL;
	ggi_mode mode;
	ggi_color color = { 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF };

	handle = gpfOpen("libggi","%p", 
			"libggi", "%p", vis, vis2);

	if (!handle) gpfPanic("Couldn't create handle\n");

	vis2 = ggiOpen("memory");

	ggiGetMode(vis, &mode);
	ggiSetMode(vis2, &mode);

	/* draw a white rectangle to the memory visual */
	ggiSetGCForeground(vis2, ggiMapColor(vis2, &color));
	ggiDrawBox(vis2, 0,0, 200,200);

	gpfSetFlags(handle, GPF_FIRST_IMAGE);
	gpfStartStream(handle);

	while (!gpfIsStopped(handle)) {
		/* do nothing currently */
		break;
	}	/* while */

	ggiFlush(vis);


        /* Wait for any keypress.
         * This is a blocking call which returns a 16 bit wide unicode
         * character
         */
        (void) ggiGetc(vis);


	ggiClose(vis2);

	gpfClose(handle);

	return 0;
}	/* do_demo */



int main(void)
{
	ggi_visual_t vis;

	/* Initialize LibGGI */
	if (ggiInit() != 0) {
		fprintf(stderr, "Unable to initialize LibGGI\n");
		exit(1);
	}	/* if */
	
	/* Initialize libGPF */
	if (gpfInit() != 0) {
		ggiPanic("Unable to initialize LibGPF\n");
	}	/* if */

	/* Open the default visual */
	if ((vis = ggiOpen(NULL)) == NULL) {
		ggiPanic("Unable to open default visual\n");
	}	/* if */
	
	/* Turn on asynchronous mode (which should always be used) */
	ggiSetFlags(vis, GGIFLAG_ASYNC);
	

	/* Try the API functions */
	do_demo(vis);


	/* Close visual */
	ggiClose(vis);

	/* Deinitialize libGPF */
	gpfExit();

	/* Deinitialize LibGGI */
	ggiExit();

	return 0;
}	/* main */
