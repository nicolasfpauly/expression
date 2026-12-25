/* R246 classic DrumSampler, NFP490 only. GPL-3.0-or-later. */
#include "classic_choke.h"
#ifndef KC_TEST
#define LAST_DRUM (*(volatile int *)0xFF801044)
#define MODE_WORD(s,p) (((volatile int16_t *)(0x01AAADB4+(s)*0x180))[(p)*8+3])
#define DIRTY_DRUM(s) ((void (*)(void *))0x019FFC50)((void *)(0x01DDD9A8+(s)*0x38))
extern uint32_t op1_drum_synth_patch_busy(void);
#endif
static int drum_page(int mode,int screen,int shift){
 int s=KC_SLOT;
 return mode==1&&screen==0x17&&shift&&!kn_kbarea_shown&&
   (unsigned)s<8&&s==(KV_DRUM_SLOT&7)&&!op1_drum_synth_patch_busy()&&
   KC_OBJ(s)&&KC_V(0)[0]==0x0190FAC4u;
}
static int bounded(int x,int hi){return x<0?0:x>hi?hi:x;}
static int drum_input(const op1_input *e){
 static int prev=-1,residue[4];
 static unsigned held;
 int push=e->type==OP1_IN_KEY;
 int k=e->code-(push?0x3b:0);
 if((!push&&e->type!=OP1_IN_KNOB)||(unsigned)k>=4)return 0;
 if(push&&!e->pressed){
  int mine=(held>>k)&1;held&=~(1u<<k);return mine;
 }
 if(!drum_page(e->mode,e->screen,e->shift))return 0;
 int s=KC_SLOT,p=LAST_DRUM;
 if(push)held|=1u<<k;
 if((unsigned)p>=24||(unsigned)s>=8)return 1;
 if(prev!=s*24+p){
  prev=s*24+p;
  for(int i=0;i<4;i++)residue[i]=0;
 }
 int d=1;
 if(!push){
  if((residue[k]>0&&e->delta<0)||(residue[k]<0&&e->delta>0))residue[k]=0;
  residue[k]+=e->delta;d=residue[k]/1024;residue[k]%=1024;
  if(!d)return 1;
 }else residue[k]=0;
 if(k==0){
  int old=bounded(MODE_WORD(s,p)>>13,2);
  int m=push?(old+1)%3:bounded(old+d,2);
  if(old!=m){
   MODE_WORD(s,p)=m==0?4096:m==1?8192:16384;
   DIRTY_DRUM(s);
  }
 }else if(kc_ready){
  int g=kc_groups[s][p];
  if(k==1)set_extra(s,p,push?!mono[s][p]:d>0,ms[s][p]);
  if(k==2)kc_group(s,p,push?(g+1)%5:bounded(g+d,4));
  if(k==3)set_extra(s,p,mono[s][p],push?0:ms[s][p]+d);
 }
 op1_screen_redraw();return 1;
}
static void dbox_key(void *r,int x,int y,int w,int h,int rad,const uint8_t *c,const uint8_t *bg){
 kb_rrect(r,kb_dx(x<<10),kb_dy(y<<10),kb_dx((x+w)<<10),kb_dy((y+h)<<10),kb_dx(rad<<10)-kb_dx(0),c,bg);
}
static void drum_draw(void *r){
 static const char *const modes[]={"GATE","ONE SHOT","LOOP"};
 static const char *const names[]={"MODE","POLYPHONY","CHOKE","CHOKE TIME"};
 int s=KC_SLOT,p=LAST_DRUM;
 if((unsigned)p>=24||(unsigned)s>=8)return;
 int g=kc_ready?kc_groups[s][p]:0;
 char group[5],time[8];
 digits3(time,ms[s][p]);int n=ms[s][p]>=100?3:ms[s][p]>=10?2:1;
 time[n++]=' ';time[n++]='M';time[n++]='S';time[n]=0;
 const char *vals[]={modes[bounded(MODE_WORD(s,p)>>13,2)],mono[s][p]?"MONO":"POLY",
   g?digits3(group,g):"OFF",time};
 kb_cover(r);
 for(int i=0;i<4;i++){
  kb_tset(&tx[i],14,names[i],kb_lane[i]);
  kb_tset(&tx[i+4],14,i&&!kc_ready?"N/A":vals[i],kb_lane[i]);
  kb_tdraw(r,&tx[i],21<<10,(5+i*20)<<10);
  kb_tdraw(r,&tx[i+4],202<<10,(5+i*20)<<10);
 }
 /* Qatsi art/source.json, paths 5..52, revision 2e71e51d.
    Outer bounds and black-key centres in hundredths, original 5-unit lift.
    Native roundrect primitives keep all three panel sizes in the same layout. */
 static const int16_t keys[24][3]={
  {1150,2962,0},
  {1150,4038,3311},
  {3302,5114,0},
  {4377,6190,5463},
  {5453,7266,0},
  {6529,9417,7256},
  {7605,9417,0},
  {9720,11533,0},
  {9720,12608,11880},
  {11870,13682,0},
  {12940,15828,13667},
  {14020,15832,0},
  {16133,17946,0},
  {16133,19022,18294},
  {18280,20093,0},
  {19360,21173,20446},
  {20440,22253,0},
  {21510,24398,22237},
  {22590,24403,0},
  {24700,26512,0},
  {24700,27588,26860},
  {26850,28662,0},
  {27930,30818,28657},
  {29000,30812,0}
 };
 static const uint8_t dim[]={76,73,96,255};
 for(int i=0;i<24;i++){
  int x=(keys[i][0]+50)/100,w=(keys[i][1]+50)/100-x;
  int black=keys[i][2]!=0,mid=black?(keys[i][2]+50)/100:x+w/2;
  int y=black?84:105,h=black?18:40;
  int peer=g&&kc_groups[s][i]==g;
  const uint8_t *ink=peer?kb_green:i==p?kb_blue:dim;
  int edge=i==p?2:1;
  const uint8_t *rim=i==p?kb_white:ink;
  dbox_key(r,x,y,w,h,2,rim,kb_black);
  dbox_key(r,x+edge,y+edge,w-2*edge,h-2*edge,1,kb_black,rim);
  if(black){
   dbox_key(r,mid-6,87,12,12,6,ink,kb_black);
   if(peer)dbox_key(r,mid-2,91,4,4,2,kb_black,ink);
  }else{
   dbox_key(r,mid-6,108,12,34,6,ink,kb_black);
   if(!peer&&i!=p)dbox_key(r,mid-5,109,10,32,5,kb_black,ink);
   if(peer)dbox_key(r,mid-2,123,4,4,2,kb_black,ink);
  }
 }
}
