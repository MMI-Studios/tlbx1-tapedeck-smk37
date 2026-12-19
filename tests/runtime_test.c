#include "runtime.h"
#include "control.h"
#include "patch.h"
#include <assert.h>
#include <stdio.h>
static int32_t out[256];
static void press(unsigned b){af_button(b,1,0);af_button(b,0,0);}
static void isolation(unsigned wet,unsigned bus){
 fe_engine a,b;
 fe_init(&a);fe_init(&b);
 fe_set(&a,MIX,wet);fe_set(&b,MIX,wet);
 fe_set(&a,SOURCE,bus);fe_set(&b,SOURCE,bus);
 fe_set(&b,wet?T_FILTER:G_FILTER,2);
 fe_set(&b,wet?ATTACK:G_ATK,500);
 fe_set(&b,wet?T_SUS:G_SUS,0);
 fe_on(&a,1,60);fe_on(&b,1,60);
 int32_t ref[256];unsigned audible=0;
 for(unsigned j=0;j<50;j++){
  fe_render(&a,ref,128);fe_render(&b,out,128);
  for(unsigned i=0;i<256;i++){assert(out[i]==ref[i]);audible|=out[i]!=0;}
 }
 assert(audible);
 fe_set(&b,wet?G_FILTER:T_FILTER,1);
 fe_set(&b,wet?G_CUT:T_CUT,120);
 fe_render(&a,ref,128);fe_render(&b,out,128);
 unsigned changed=0;
 for(unsigned i=0;i<256;i++)changed|=ref[i]!=out[i];
 assert(changed);
}
static void poly_test(void){
 af_init();assert(vf_setting(6)==4&&vf_get(MIX)==.5f);
 press(AC_GLOBE);assert(vf_setting(7)==12);
 af_encoder(2,-1);assert(vf_setting(7)==8);
 af_encoder(2,2);assert(vf_setting(7)==16);
 af_encoder(2,1);assert(vf_setting(7)==24);
 assert(!vf_set_setting(7,20));
 af_encoder(1,20);assert(vf_setting(6)==8);
 for(unsigned i=0;i<8;i++)af_key(60+i,100);
 assert(af_voice_count()==8);
 af_midi(0x90,72,100);assert(af_voice_count()==8);
 for(unsigned i=0;i<8;i++)af_key(60+i,0);
 for(unsigned i=0;i<40;i++)af_render_q15(out,128);
 assert(af_voice_count()==1);
 af_midi(0x80,72,0);
 for(unsigned i=0;i<40;i++)af_render_q15(out,128);
 assert(!af_voice_count());
 af_encoder(1,-20);assert(vf_setting(6)==1);
 press(AC_PARA);press(AC_LEFT);assert(vf_knob(4)==T_AMT);
 af_fader(2,0);assert(vf_get(T_SUS)==0&&vf_get(G_SUS)==1);
 af_button(AC_SHIFT,1,0);press(AC_PARA);af_button(AC_SHIFT,0,0);
 press(AC_LEFT);assert(vf_knob(4)==G_AMT);
 assert(vf_knob(5)==G_FILTER);
}
static void shape_test(void){
 fe_engine e;
 fe_init(&e);
 fe_set(&e,RATE,64);fe_set(&e,SIZE,450);
 fe_on(&e,0,60);
 for(unsigned b=0;b<75;b++)fe_render(&e,out,128);
 assert(e.grain_budget==12);
 for(unsigned j=0;j<12;j++)assert(e.voices[0].grains[j].inc);
 fe_on(&e,1,64);
 fe_render(&e,out,128);
 assert(e.voices[0].grains[11].inc);
 for(unsigned b=0;b<170;b++)fe_render(&e,out,128);
 for(unsigned v=0;v<2;v++)
  for(unsigned j=0;j<12;j++)assert((e.voices[v].grains[j].inc!=0)==(j<6));
 fe_init(&e);
 fe_set(&e,RATE,64);fe_set(&e,SIZE,450);
 e.grain_budget=24;fe_on(&e,0,60);
 for(unsigned b=0;b<145;b++)fe_render(&e,out,128);
 assert(e.voices[0].grains[23].inc);
 e.grain_budget=8;
 for(unsigned b=0;b<170;b++)fe_render(&e,out,128);
 for(unsigned j=0;j<24;j++)assert((e.voices[0].grains[j].inc!=0)==(j<8));
 fe_init(&e);
 fe_set(&e,ATTACK,1);fe_set(&e,T_DEC,2);fe_set(&e,T_SUS,.25f);
 fe_set(&e,G_ATK,100);fe_set(&e,G_REL,150);
 fe_set(&e,RELEASE,2);
 fe_on(&e,0,60);
 td_voice*v=e.voices+e.cursor;
 fe_render(&e,out,128);fe_render(&e,out,128);
 assert(v->amp[0].level==.25f&&v->amp[1].level<.06f);
 fe_off(&e,0);fe_render(&e,out,128);
 assert(!v->amp[0].level&&v->amp[1].level>0&&fe_count(&e)==1);
 for(unsigned i=0;i<53;i++)fe_render(&e,out,128);
 assert(!fe_count(&e));
 for(unsigned mode=1;mode<=4;mode++){
  fe_init(&e);fe_limit(&e,8);
  fe_set(&e,T_FILTER,mode);fe_set(&e,G_FILTER,mode);
  fe_set(&e,T_RES,1);fe_set(&e,G_RES,1);
  fe_set(&e,T_CUT,18000);fe_set(&e,G_CUT,20);
  for(unsigned i=0;i<8;i++)fe_on(&e,i,48+i);
  for(unsigned j=0;j<100;j++){
   fe_render(&e,out,128);
   for(unsigned i=0;i<8;i++)for(unsigned k=0;k<3;k++){
    float x=e.voices[i].filters[k].a;
    assert(x<1000000&&x> -1000000);
   }
  }
 }
}
static void mix_controls(void){
 af_init();
 af_wheel(1,0);
 assert(vf_get(T_CUT)==20&&vf_get(G_CUT)==18000);
 const unsigned targets[2][3][4]={
  {{SPEED,LENGTH,ROTATE,START},{ATTACK,RELEASE,ME_LEVEL,ME_PROB},{ATTACK,T_DEC,T_SUS,RELEASE}},
  {{PITCH,RATE,SIZE,CONTOUR},{JITTER,VARIATION,SPACE,FEEDBACK},{G_ATK,G_DEC,G_SUS,G_REL}}
 };
 for(unsigned section=0;section<2;section++){
  if(section)af_button(AC_SHIFT,1,0);
  press(AC_PARA);af_button(AC_SHIFT,0,0);
  for(unsigned page=0;page<3;page++){
   for(unsigned k=0;k<4;k++){
    unsigned id=targets[section][page][k];
    assert(af_control_get(10+k)==id);
    af_fader(k,0);assert(vf_get(id)==me_params[id].lo);
    af_fader(k,127);assert(vf_get(id)==me_params[id].hi);
   }
   af_midi(0xb0,1,0);assert(vf_get(section?G_CUT:T_CUT)==20);
   af_wheel(1,127);assert(vf_get(section?G_CUT:T_CUT)==18000);
   assert(vf_get(MIX)==.5f);
   if(section&&page==1){
    af_encoder(4,50);
    for(unsigned v=9;v<=12;v++){af_wheel(1,v);af_fader(3,v);}
    assert(vf_get(MIX)==1);
    af_encoder(4,-50);
   }
   press(AC_RIGHT);
  }
 }
 assert(td_analog_motion(12,9)<0&&td_analog_motion(124,120)==127);
}
static void lock_test(void){
 af_init();press(AC_SEQ);
 af_pad(0,1);af_pad(0,0);
 assert(vf_step(0)==49);
 af_pad(0,1);af_encoder(1,MIX);af_encoder(2,50);af_pad(0,0);
 assert(vf_step(0)==49&&td_lock(0,MIX)==65535&&vf_get(MIX)==.5f);
 af_pad(1,1);af_fader(0,127);af_pad(1,0);
 assert(!vf_step(1)&&td_lock(1,G_ATK)==65535);
 assert(!td_set_lock(128,MIX,1)&&!td_set_lock(1,SOS,1));
 assert(td_set_lock(0,ME_LEVEL,1));
 press(AC_PLAY);af_render_q15(out,128);
 for(unsigned i=0;i<256;i++)assert(!out[i]);
 af_pad(0,1);af_encoder(4,-1);af_pad(0,0);
 assert(!td_lock(0,MIX)&&!td_lock(0,ME_LEVEL)&&vf_step(0)==49);
 af_render_q15(out,128);
 unsigned audible=0;
 for(unsigned i=0;i<256;i++)audible|=out[i]!=0;
 assert(audible);
 press(AC_REC);press(AC_PARA);af_encoder(0,2);
 assert(td_lock(0,SPEED)&&vf_get(SPEED)==1);
 for(unsigned i=0;i<45;i++)af_render_q15(out,128);
 assert(td_lock(1,SPEED)==td_lock(0,SPEED)&&td_lock(1,G_ATK));
 press(AC_REC);
 for(unsigned i=0;i<45;i++)af_render_q15(out,128);
 assert(!td_lock(2,SPEED));
 assert(af_patch_factory_load(1)&&!td_lock(0,SPEED));
 fe_engine e;fe_init(&e);
 uint16_t row[FE_COUNT]={0};row[MIX]=65535;
 fe_trigger(&e,256,60,row);td_voice*tail=e.voices+e.cursor;
 fe_render(&e,out,128);fe_off(&e,256);
 row[MIX]=1;fe_trigger(&e,256,64,row);
 assert(tail->sound[MIX]==1&&e.voices[e.cursor].sound[MIX]==0);
 fe_set(&e,MIX,.75f);fe_set(&e,RATE,15);
 assert(tail->sound[MIX]==1&&tail->sound[RATE]==15&&e.param[MIX]==.75f);
}
static void check_gate(void){
 af_init();press(AC_FX);press(AC_RIGHT);press(AC_PLAY);
 af_encoder(0,1);af_encoder(1,2);af_encoder(2,-6);
 press(AC_RIGHT);af_pad(3,1);af_pad(3,0);af_encoder(4,7);
 assert(vf_setting(8)&&vf_setting(10)==2&&vf_setting(31)==7);
 af_draw();press(AC_GLOBE);af_encoder(3,1);
 assert(vf_setting(9)&&af_control_get(4));
 assert(af_patch_save(0));unsigned n=af_patch_bytes();
 assert(af_patch_complete(af_patch_request_id(),1,n));
 af_encoder(3,-1);vf_set_setting(31,0);
 assert(af_patch_load(64)&&af_patch_complete(af_patch_request_id(),1,n));
 assert(vf_setting(9)&&vf_setting(31)==7);
 vf_fx_set(VF_REVERB,110);vf_fx_set(VF_DELAY,105);af_key(60,100);
 for(unsigned i=0;i<160;i++)af_render_q15(out,128);
 for(unsigned i=12;i<76;i++)vf_set_setting(i,0);
 af_render_q15(out,128);
 for(unsigned i=0;i<256;i++)assert(out[i]==0);
 af_encoder(3,-1);
 int tail=0;
 for(unsigned i=0;i<32;i++){
  af_render_q15(out,128);
  for(unsigned j=0;j<256;j++)tail|=out[j];
 }
 assert(tail&&af_control_get(4));
}
int main(void){
 check_gate();
 lock_test();
 mix_controls();
 shape_test();
 isolation(0,0);isolation(1,0);isolation(1,1);
 poly_test();
 fe_engine e;
 for(unsigned mode=0;mode<5;mode++)for(unsigned bus=0;bus<2;bus++){
  fe_init(&e);
  fe_set(&e,MODE,mode);fe_set(&e,SOURCE,bus);fe_set(&e,MIX,1);
  fe_set(&e,REVERSE,1);fe_set(&e,FEEDBACK,.85f);
  fe_on(&e,1,60);
  unsigned stereo=0;
  for(unsigned j=0;j<800;j++){
   fe_render(&e,out,128);
   for(unsigned i=0;i<256;i++){
    assert(out[i]>=-32767&&out[i]<=32767);
    stereo|=out[i]!=out[i^1];
   }
  }
  assert(stereo);
  fe_off(&e,1);
  for(unsigned j=0;j<50;j++)fe_render(&e,out,128);
  assert(!fe_count(&e));
 }
 af_init();press(AC_PARA);assert(vf_knob(0)==SPEED);
 press(AC_RIGHT);assert(vf_knob(0)==MODE);
 af_button(AC_SHIFT,1,0);press(AC_PARA);af_button(AC_SHIFT,0,0);
 assert(vf_knob(0)==PITCH);
 press(AC_RIGHT);assert(vf_knob(4)==MIX);
 for(unsigned i=0;i<64;i++){
  assert(af_patch_factory_load(i));af_key(60,1);af_draw();af_render_q15(out,128);
  for(unsigned k=0;k<FE_COUNT;k++)assert(fe_set(&e,k,vf_get(k)));
 }
 td_arm();for(unsigned i=0;i<256;i++)out[i]=1000;
 td_record(out,128,0);td_record(out,128,0);td_arm();
 assert(td_buffer()[127]==1000&&!td_recording());
 fe_init(&e);fe_on(&e,2,60);
 fe_set(&e,MIX,0);e.voices[e.cursor].wet=0;
 fe_render(&e,out,128);
 assert(out[64]>0&&out[64]==out[65]);
 fe_set(&e,T_AMT,0);fe_set(&e,G_AMT,0);
 fe_off(&e,2);fe_render(&e,out,128);
 for(unsigned i=0;i<256;i++)assert(!out[i]);
 fe_on(&e,2,60);fe_render(&e,out,128);
 float pos=e.voices[e.cursor].head;
 fe_set(&e,FREEZE,1);fe_render(&e,out,128);
 assert(e.voices[e.cursor].head==pos);
 fe_set(&e,FREEZE,0);fe_set(&e,REVERSE,1);
 fe_render(&e,out,16);assert(e.voices[e.cursor].head<pos);
 td_arm();td_record(out,128,.5f);td_record(out,128,.5f);td_arm();
 assert(td_buffer()[0]>=500);
 assert(vf_set(MIX,.25f)&&af_patch_save(63));
 unsigned n=af_patch_bytes();
 assert(n<=AF_PATCH_BYTES&&af_patch_complete(af_patch_request_id(),1,n));
 assert(vf_set(MIX,.75f)&&af_patch_load(127));
 assert(af_patch_complete(af_patch_request_id(),1,n)&&vf_get(MIX)==.25f);
 puts("Tape-Deck DSP, USB capture, presets and navigation passed");
}
