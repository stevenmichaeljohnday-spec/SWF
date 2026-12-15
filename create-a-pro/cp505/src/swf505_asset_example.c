/* Minimal independent-engine integration example: no gameplay assumptions. */
#include "swf505_bank.h"
#include <stdio.h>
int main(int argc,char **argv){
 if(argc!=2)return 2;
 swf505_bank *bank=swf505_asset_open(argv[1]);if(!bank)return 3;
 uint32_t sprite=0U,frames=0U;unsigned char rgba[140U*140U*4U];
 const int ok=swf505_asset_query(bank,0U,0U,&sprite,&frames)
     && frames>0U && swf505_asset_frame(bank,0U,0U,0U,rgba,(uint32_t)sizeof(rgba));
 if(ok)printf("SWF505_EXAMPLE_NATIVE_FRAME_LOADED sprite_id=%u frame_count=%u rgba_bytes=%zu\n",sprite,frames,sizeof(rgba));
 swf505_asset_close(bank);return ok?0:4;
}
