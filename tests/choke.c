#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#define KC_TEST
static int slot,pads[12],db[2][8][8],vel[12];
static uint32_t voices[12][5];
#define KC_SLOT slot
#define KV_DRUM_SLOT slot
#define KC_OBJ(s) (100u+(s))
#define KC_V(i) voices[i]
#define KC_PAD(i) pads[i]
static int op1_setting_get(char *f,char *k,int d){return db[k[0]=='d'][k[2]-48][k[3]-48];}
static void op1_setting_set_later(char *f,char *k,int d){db[k[0]=='d'][k[2]-48][k[3]-48]=d;}
#define KC_ACTIVE(i) 1
#define KC_VEL(i) vel[i]
#include "plugins/expression/classic_choke.h"
static void voice(int i,int p,int blocks){
 vel[i]=32000;pads[i]=p;voices[i][0]=0x0190FAC4;voices[i][1]=KC_OBJ(slot);voices[i][3]=2;voices[i][4]=blocks;
}
int main(void){
 kc_ready=1;
 for(slot=0;slot<8;slot++){
  voice(0,0,2);
  for(int p=0;p<24;p++)assert(kc_group(slot,p,(slot+p)%5)==(slot+p)%5);
 }
 memset((void*)kc_groups,0,sizeof kc_groups);kc_load();
 for(slot=0;slot<8;slot++){
  voice(0,0,2);
  for(int p=0;p<24;p++)assert(kc_group(slot,p,-1)==(slot+p)%5);
 }
 slot=3;
 for(int a=0;a<5;a++)for(int b=0;b<5;b++){
  voice(0,0,7);voice(1,1,1);voice(2,1,9);voice(3,0,12);voices[3][1]++;
  voice(4,0,9);voices[4][0]=0;voice(5,25,1);voice(6,0,1);voices[6][3]=0;
  kc_group(slot,0,a);kc_group(slot,1,b);
  kc_bus(0,64);
  assert(voices[0][3]==(a&&a==b?0:2));
  for(int i=1;i<=5;i++)assert(voices[i][3]==2);
 }
 voice(0,0,1);voice(1,1,1);kc_bus(0,64);assert(!voices[0][3]&&voices[1][3]);
 memset(voices,0,sizeof voices);
 set_extra(slot,0,1,0);voice(0,0,4);voice(1,0,1);kc_bus(0,64);
 assert(!voices[0][3]&&voices[1][3]);
 for(int t=1;t<=100;t++){
  set_extra(slot,0,0,t);kc_load();assert(ms[slot][0]==t);
  voice(0,0,7);voice(1,1,1);
  int blocks=0,last=32000;
  while(voices[0][3]&&blocks<100){
   kc_bus(0,64);assert(vel[0]<=last&&vel[0]>=0);last=vel[0];
   blocks++;voices[0][4]++;voices[1][4]++;
  }
  int want=(t*441+320)/640-1;
  assert(blocks==(want>1?want:1));
 }
 voice(0,0,7);voice(1,1,1);kc_bus(0,64);assert(vel[0]<32000);
 voice(0,2,1);voices[1][4]++;kc_bus(0,64);assert(vel[0]==32000);
 kc_ready=0;voice(0,0,9);kc_bus(0,64);assert(voices[0][3]==2);
 puts("PASS 192 assignments, 25 group pairs, same pad, slot isolation, non-sampler, simultaneous hits, disabled hook, mono, 100 fade times, steal");
}
