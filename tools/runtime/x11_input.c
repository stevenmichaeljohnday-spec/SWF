/* CP437 reproducible virtual-controller key emitter, for an isolated Xvfb session.
 * Does not change game bytes, machine memory, ROM, or input mappings.
 */
#define _POSIX_C_SOURCE 200809L
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
extern int XTestFakeKeyEvent(Display*, unsigned int, int, unsigned long);
static int wait_ms(long ms){ struct timespec t={ms/1000,(ms%1000)*1000000L};while(nanosleep(&t,&t)==-1 && errno==EINTR){}return 0;}
int main(int argc,char **argv){
    if(argc!=3){fprintf(stderr,"usage: %s KEY HOLD_MS\n",argv[0]);return 2;}
    char *end=NULL;
    errno=0;long delay=strtol(argv[2],&end,10);
    if(errno||!end||*end||delay<1||delay>2000){fputs("invalid hold_ms\n",stderr);return 2;}
    KeySym sym=XStringToKeysym(argv[1]);
    if(sym==NoSymbol){fprintf(stderr,"unknown key: %s\n",argv[1]);return 2;}
    Display *d=XOpenDisplay(NULL);if(!d){fputs("XOpenDisplay failed\n",stderr);return 3;}
    KeyCode key=XKeysymToKeycode(d,sym);
    if(!key){fputs("keysym has no keycode\n",stderr);XCloseDisplay(d);return 4;}
    if(!XTestFakeKeyEvent(d,key,True,0)){fputs("key press failed\n",stderr);XCloseDisplay(d);return 5;}
    XSync(d,False);wait_ms(delay);
    if(!XTestFakeKeyEvent(d,key,False,0)){fputs("key release failed\n",stderr);XCloseDisplay(d);return 6;}
    XSync(d,False);XCloseDisplay(d);
    fprintf(stdout,"key %s hold %ldms emitted\n",argv[1],delay);
    return 0;
}
