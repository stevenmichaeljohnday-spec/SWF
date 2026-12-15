#include "swf_factory_audit.h"
#include <stdio.h>
int main(int argc,char **argv) {
    if (argc!=2) {fprintf(stderr,"usage: wf_factory_cli DIR\n");return 2;}
    return swf_factory_audit(argv[1]);
}
