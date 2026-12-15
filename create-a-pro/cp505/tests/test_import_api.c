#include "swf505_bank.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char **argv){
 if(argc!=4){fprintf(stderr,"usage: %s bank candidates frames\n",argv[0]);return 2;}
 uint32_t candidates=(uint32_t)strtoul(argv[2],NULL,10),expected=(uint32_t)strtoul(argv[3],NULL,10);
 swf505_bank *b=swf505_asset_open(argv[1]);if(!b)return 3;
 unsigned char *canvas=malloc(78400U);if(!canvas){swf505_asset_close(b);return 4;}
 uint32_t references=0U,clips=0U;
 for(uint32_t i=0U;i<candidates;i++)for(uint32_t r=0U;r<2U;r++){
  uint32_t sprite=0U,n=0U;
  if(!swf505_asset_query(b,i,r,&sprite,&n) || !sprite || !n)return 5;
  if(!swf505_asset_frame(b,i,r,0U,canvas,78400U))return 6;
  if(!swf505_asset_frame(b,i,r,n/2U,canvas,78400U))return 7;
  if(!swf505_asset_frame(b,i,r,n-1U,canvas,78400U))return 8;
  if(swf505_asset_frame(b,i,r,n,canvas,78400U))return 9;
  if(swf505_asset_frame(b,i,r,0U,canvas,78399U))return 10;
  references+=n;clips++;
 }
 uint32_t s=0U,n=0U;
 if(swf505_asset_query(b,candidates,0U,&s,&n) || swf505_asset_query(b,0U,2U,&s,&n))return 11;
 if(swf505_asset_frame(b,0U,0U,0U,NULL,78400U))return 12;
 if(references!=expected)return 13;
 free(canvas);swf505_asset_close(b);
 printf("SWF505_NATIVE_IMPORT_API_PASS clips=%u frame_refs=%u sample_extracts=%u\n",clips,references,clips*3U);
 return 0;
}
