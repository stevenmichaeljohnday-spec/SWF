#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
static uint32_t u32(const unsigned char *p) {
 return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;
}
int main(int argc,char **argv) {
 if(argc!=3) {fprintf(stderr,"Usage: %s data.win layers.csv\n",argv[0]);return 2;}
 FILE *bin=fopen(argv[1],"rb"), *tab=fopen(argv[2],"r");
 if(!bin||!tab){perror("source");return 2;}
 char line[32768];if(!fgets(line,sizeof(line),tab)) return 2;
 unsigned count=0;int err=0;
 while(fgets(line,sizeof(line),tab)){
  char *field[12]={0},*next=line;int n=0;
  while(next && n<12){field[n++]=next;char *comma=strchr(next,',');if(comma){*comma=0;next=comma+1;}else next=NULL;}
  if(n<11){err=1;break;}
  int typ=atoi(field[4]);if(typ!=1)continue;
  long off=strtol(field[8],NULL,10);long size=strtol(field[9],NULL,10);
  if(off<0||size!=88||fseek(bin,off+48,SEEK_SET)){err=1;break;}
  unsigned char raw[40];if(fread(raw,1,40,bin)!=40){err=1;break;}
  char expected[81];for(int j=0;j<40;j++)sprintf(expected+j*2,"%02x",raw[j]);
  field[10][strcspn(field[10],"\r\n")]=0;
  if(strcmp(expected,field[10])!=0){fprintf(stderr,"mismatch offset %ld\n",off);err=1;break;}
  if(u32(raw)!=1){err=1;break;}
  count++;
 }
 fclose(tab);fclose(bin);
 if(err||count!=945){fprintf(stderr,"CP498 FAIL count=%u\n",count);return 1;}
 printf("CP498 PASS: %u original background layer payloads verified byte-for-byte\n",count);
 return 0;
}
