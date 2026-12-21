/* SPDX-License-Identifier: GPL-3.0-only */
#include "engine.h"
#define CAP 44100u
#define BUS 16384u
static int16_t tape[CAP] __attribute__((section(".pool")));
static int16_t capture[BUS] __attribute__((section(".pool")));
static unsigned length,armed,written,generation;
const me_param me_params[FE_COUNT]={
 {"SPEED",-4,4,1,0},{"ROTATE",0,1,0,0},{"TRIGGER",0,1,0,0},{"LOOP START",0,1,0,0},
 {"LENGTH",.01f,1,1,0},{"GLIDE",0,1,0,0},{"OVERDUB",0,1,0,0},{"EDGE MS",0,50,3,0},
 {"MODE",0,4,0,1},{"REVERSE",0,1,0,1},{"FREEZE",0,1,0,1},{"ATTACK MS",1,500,3,0},
 {"RELEASE MS",2,2000,90,0},{"ROOT",24,96,60,1},{"LEVEL",0,1,.72f,0},{"PROB %",0,100,100,1},
 {"PITCH",-36,36,0,0},{"RATE HZ",1,64,24,0},{"SIZE MS",8,450,120,0},{"CONTOUR",0,1,.7f,0},
 {"WARP",-1,1,0,0},{"SPRAY",0,1,.08f,0},{"PATTERN",0,1,0,0},{"DETUNE",0,2,.12f,0},
 {"RATE RAND",0,.9f,0,0},{"SIZE RAND",0,.9f,0,0},{"SPACE",0,1,.8f,0},{"FEEDBACK",0,.95f,0,0},
 {"MIX",0,1,.5f,0},{"SOURCE",0,1,0,1},{"HOLD BUS",0,1,0,1},{"SYNC",0,3,0,1},
 {"T DECAY MS",1,2000,120,0},{"T SUSTAIN",0,1,1,0},{"T AMNT",0,1,1,0},
 {"T FILTER",0,4,1,1},{"T CUT HZ",20,18000,18000,0},{"T RES",0,1,0,0},
 {"G ATTACK MS",1,500,3,0},{"G DECAY MS",1,2000,120,0},{"G SUSTAIN",0,1,1,0},
 {"G RELEASE MS",2,2000,90,0},{"G AMNT",0,1,1,0},
 {"G FILTER",0,4,1,1},{"G CUT HZ",20,18000,18000,0},{"G RES",0,1,0,0}
};
static float clip(float x){return x>32767?32767:x< -32767?-32767:x;}
static float random_bi(fe_engine*e){
 e->rng=e->rng*1664525u+1013904223u;
 return (e->rng>>8)*(1.f/8388608)-1;
}
static float wrap(float x,float span){
 if(x>=span||x<0){x-=(int)(x/span)*span;if(x<0)x+=span;}
 return x>=span?0:x;
}
static float ratio(float semis){
 float x=semis/12;
 if(x>4)x=4;
 if(x< -5)x=-5;
 int oct=(int)x;
 if(x<oct)oct--;
 x-=oct;
 return (float)(1u<<(oct+5))*(1.f/32)*(1+x*(.693147f+x*(.240227f+x*(.055504f+x*.011122f))));
}
int16_t *td_buffer(void){return tape;}
void td_commit(unsigned n){
 if(n>=128&&n<=CAP){length=n;generation++;}
 armed=written=0;
}
unsigned td_recording(void){return armed;}
unsigned td_peak(unsigned bin){
 unsigned peak=0;
 for(unsigned i=bin*length/32;i<(bin+1)*length/32;i+=13){
  int x=tape[i];
  unsigned a=x<0?(unsigned)-x:(unsigned)x;
  if(a>peak)peak=a;
 }
 return peak/1600;
}
unsigned td_cursor(const fe_engine*e){
 if(armed)return written*32/CAP;
 return (unsigned)(32*wrap(e->param[LOOP]+e->param[ROTATE]+e->voices[e->cursor].head/length,1));
}
void td_arm(void){
 if(armed)td_commit(written);
 else{written=0;armed=1;}
}
void td_record(const int32_t*in,unsigned frames,float sos){
 if(!armed)return;
 for(unsigned i=0;i+1<frames;i+=2){
  float x=(in[i*2]+in[i*2+1]+in[i*2+2]+in[i*2+3])*.25f;
  if(!written&&x<4&&x> -4)continue;
  static int16_t lead[128];
  int16_t next=(int16_t)clip(x+sos*tape[written]);
  if(written<128){
   lead[written]=next;
   if(written==127)for(unsigned j=0;j<128;j++)tape[j]=lead[j];
  }else tape[written]=next;
  if(++written==CAP){td_commit(CAP);break;}
 }
}
static void seed(void){
 static const unsigned hz[]={131,196,311,392,262,196,233,147};
 for(unsigned i=0;i<CAP;i++){
  unsigned j=i*8/CAP,t=i-j*CAP/8;
  float x=wrap(t*hz[j]/22050.f,1);
  float y=wrap(t*hz[(j+1)%8]/22050.f,1);
  float env=(1-t/5513.f)*(t<50?t/50.f:1);
  tape[i]=(int16_t)(env*((x<.5f?4*x-1:3-4*x)*14000+(2*y-1)*5000));
 }
 length=CAP;
}
#if AF_HARDWARE
extern int af_audio_read(unsigned slot,unsigned offset,void *dst,unsigned n);
/* Called with audio paused. Commit also resets recording and invalidates
 * the previous tape heads and grain history on the next render. */
void af_audio_load(unsigned slot,unsigned bytes){
 if(slot)return;
 if(bytes<256||bytes>sizeof tape||(bytes&1u)||af_audio_read(slot,0,tape,bytes)){
  seed();
  td_commit(CAP);
 }else td_commit(bytes/sizeof tape[0]);
}
#endif
void fe_init(fe_engine*e){
 unsigned char*b=(unsigned char*)e;
 for(unsigned i=0;i<sizeof *e;i++)b[i]=0;
 for(unsigned i=0;i<FE_COUNT;i++)e->param[i]=me_params[i].initial;
 if(!length)seed();
 e->grain_budget=12;e->limit=4;e->tempo=120;e->rng=0x91f33;e->generation=generation;
}
int fe_set(fe_engine*e,unsigned p,float v){if(p>=FE_COUNT||!(v>=me_params[p].lo&&v<=me_params[p].hi))return 0;e->param[p]=me_params[p].discrete?(float)(unsigned)v:v;
 for(unsigned i=0;i<e->limit;i++){
  td_voice*voice=e->voices+i;
  if(voice->active&&voice->owner==256&&!voice->locked[p])voice->sound[p]=e->param[p];
 }
 return 1;
}
void fe_off(fe_engine*e,unsigned owner){
 for(unsigned i=0;i<e->limit;i++)if(e->voices[i].owner==owner)e->voices[i].down=0;
}
unsigned fe_count(const fe_engine*e){
 unsigned count=0;
 for(unsigned i=0;i<e->limit;i++)count+=e->voices[i].active;
 return count;
}
void fe_worker_hooks(int (*s)(void (*)(void*),void*),int (*j)(void)){(void)s;(void)j;}
unsigned fe_worker_stats(unsigned i){(void)i;return 0;}
void fe_release(fe_engine*e){
 for(unsigned i=0;i<FE_VOICES;i++)e->voices[i].active=e->voices[i].down=0;

}
static unsigned bus_size(const fe_engine*e){
 return e->limit<=2?8192:e->limit<=4?4096:2048;
}
static void reset_capture(fe_engine*e){
 for(unsigned i=0;i<FE_VOICES;i++){
  td_voice*v=e->voices+i;
  v->filled=v->write=0;v->last=0;
  for(unsigned j=0;j<FE_GRAINS;j++)if(v->grains[j].bus)v->grains[j].inc=0;
 }
}
void fe_limit(fe_engine*e,unsigned limit){
 if(limit<1||limit>FE_VOICES)return;
 unsigned old=bus_size(e);
 e->limit=limit;
 for(unsigned i=limit;i<FE_VOICES;i++)e->voices[i].active=e->voices[i].down=0;
 if(old!=bus_size(e))reset_capture(e);
}
void fe_on(fe_engine*e,unsigned owner,unsigned note){
 fe_trigger(e,owner,note,0);
}
// Zero means unlocked. Codes 1..65535 span both endpoints.
float fe_decode(unsigned id,unsigned code){
 const me_param*m=me_params+id;
 float value=m->lo+(m->hi-m->lo)*((code-1)*(1.f/65534));
 return m->discrete?(float)(unsigned)(value+.5f):value;
}
void fe_locks(fe_engine*e,td_voice*v,const uint16_t*row){
 for(unsigned p=0;p<FE_COUNT;p++){
  unsigned code=row?row[p]:0;
  v->locked[p]=code!=0;
  v->sound[p]=code?fe_decode(p,code):e->param[p];
 }
}
void fe_trigger(fe_engine*e,unsigned owner,unsigned note,const uint16_t*row){
 unsigned slot=0;
 for(unsigned i=0;i<e->limit;i++){
  td_voice*a=e->voices+i,*b=e->voices+slot;
  if(owner!=256&&a->active&&a->owner==owner){slot=i;break;}
  if((!a->active&&b->active)||(b->active&&a->active&&(a->down<b->down||(a->down==b->down&&a->age<b->age))))slot=i;
 }
 td_voice*v=e->voices+slot;
 if(owner==256)fe_locks(e,v,row);
 float*p=owner==256?v->sound:e->param;
 v->wet=p[MIX];
 if(!v->active)v->speed=ratio(note-p[ROOT]+e->bend*.01f)*.5f;
 if(!p[HOLD_BUS]){v->filled=v->write=0;v->last=0;}
 e->cursor=slot;v->age=++e->age;
 v->owner=owner;v->key=note;v->down=1;v->ended=v->back=0;
 float span=p[LENGTH]*length;
 if(span<32)span=32;
 v->head=(p[MODE]==3?.5f+.5f*random_bi(e):p[START])*span;
 if((p[REVERSE]!=0)!=(p[SPEED]<0))v->head=span-1-v->head;
 for(unsigned i=0;i<FE_GRAINS;i++)v->grains[i].inc=0;
 for(unsigned i=0;i<3;i++)v->filters[i]=(filter_state){0};
 v->amp[0]=v->amp[1]=(envelope){0};
 v->until=0;v->active=1;
}
static float read_audio(const int16_t*buf,float pos,unsigned n){
 pos=wrap(pos,(float)n);
 unsigned i=(unsigned)pos,j=i+1==n?0:i+1;
 return buf[i]+(buf[j]-buf[i])*(pos-i);
}
static unsigned spawn(fe_engine*e,td_voice*v,unsigned capacity,unsigned size,float span,float speed){
 float*p=v->owner==256?v->sound:e->param,rate=p[RATE];
 if(p[SYNC])rate=(1+(unsigned)(rate/4))*e->tempo/60*(p[SYNC]==2?.666667f:p[SYNC]==3?1.5f:1);
 v->until=FE_RATE/rate*(1+p[JITTER]*random_bi(e));
 unsigned slot=0;
 for(;slot<capacity;slot++)if(!v->grains[slot].inc)break;
 if(slot==capacity)return capacity;
 grain*g=v->grains+slot;
 float spread=p[SPRAY]*random_bi(e)+p[PATTERN]*((v->serial++%8)*.125f);
 g->bus=(unsigned)p[SOURCE];
 g->pos=g->bus?wrap(v->write-size*.25f+spread*size,size):wrap(v->head+spread*span,span);
 g->step=(g->bus?1:speed)*ratio(p[PITCH]+p[DETUNE]*random_bi(e));
 float pan=p[SPACE]*random_bi(e);
 g->left=1-pan;g->right=1+pan;g->phase=0;
 g->inc=1/(44.1f*p[SIZE]*(1+p[VARIATION]*random_bi(e)));
 return slot;

}

typedef struct {float attack,decay,sustain,release,amount;} shape;
static shape adsr(float a,float d,float s,float r,float amount){
 return (shape){1/(44.1f*a),(1-s)/(44.1f*d),s,1/(44.1f*r),amount};
}
static float amp(envelope*env,const shape*c,unsigned gate){
 if(!gate){
  if(env->stage!=3){env->release=env->level*c->release;env->stage=3;}
  env->level-=env->release;
  if(env->level<0)env->level=0;
 }else if(!env->stage){
  env->level+=c->attack;
  if(env->level>=1){env->level=1;env->stage=1;}
 }else{
  env->level-=c->decay;
  if(env->level<=c->sustain||env->stage==2){env->level=c->sustain;env->stage=2;}
 }
 return (gate?1-c->amount:0)+c->amount*env->level;
}
// Trapezoidal state-variable filter. Approximate tan(pi*f/fs) without libm.
typedef struct {float a,b,c,k;unsigned mode;} coeff;
static coeff cutoff(const float*p){
 float x=p[1]*(3.14159265f/FE_RATE),z=x*x;
 float g=x*(105-10*z)/(105-45*z+z*z);
 float k=2-1.85f*p[2],a=1/(1+g*(g+k));
 return (coeff){a,g*a,g*g*a,k,(unsigned)p[0]};
}
static float filter(filter_state*s,const coeff*c,float input){
 if(!c->mode){s->a=s->b=0;return input;}
 float x=input-s->b;
 float band=c->a*s->a+c->b*x,low=s->b+c->b*s->a+c->c*x;
 s->a=2*band-s->a;s->b=2*low-s->b;
 float notch=input-c->k*band;
 return c->mode==1?low:c->mode==2?notch-low:c->mode==3?band:notch;
}
static void render_block(fe_engine*e,int32_t*out,unsigned frames){
 if(e->generation!=generation){
  e->generation=generation;reset_capture(e);
  for(unsigned j=0;j<FE_VOICES;j++)
   for(unsigned k=0;k<FE_GRAINS;k++)e->voices[j].grains[k].inc=0;
 }
 float left[32]={0},right[32]={0};
 unsigned size=bus_size(e),count=fe_count(e);
 unsigned capacity=count>1?e->grain_budget/count:e->grain_budget;
 if(capacity<2)capacity=2;
 for(unsigned slot=0;slot<e->limit;slot++){
  td_voice*v=e->voices+slot;
  if(!v->active)continue;
  float*p=v->owner==256?v->sound:e->param;
  float span=p[LENGTH]*length,start=(p[LOOP]+p[ROTATE])*length;
  if(span<32)span=32;
  float glide=1/(1+4410*(p[GLIDE]+e->glide));
  float fade=22.05f*p[FADE];
  if(fade>span*.5f)fade=span*.5f;
  const shape tape_amp=adsr(p[ATTACK],p[T_DEC],p[T_SUS],p[RELEASE],p[T_AMT]);
  const shape grain_amp=adsr(p[G_ATK],p[G_DEC],p[G_SUS],p[G_REL],p[G_AMT]);
  const coeff tf=cutoff(p+T_FILTER),gf=cutoff(p+G_FILTER);
  float target=.5f*ratio(v->key-p[ROOT]+e->bend*.01f);
  int16_t*ring=capture+slot*size;
  // Let existing windows finish when a chord reduces the spawn budget.
  unsigned windows=FE_GRAINS;
  while(windows&&!v->grains[windows-1].inc)windows--;
  for(unsigned i=0;i<frames;i++){
   unsigned gate=v->down&&!v->ended;
   float dry_amp=amp(v->amp,&tape_amp,gate),grain_gain=amp(v->amp+1,&grain_amp,gate);
   if(!gate&&!dry_amp&&!grain_gain){v->active=0;break;}
   v->speed+=(target-v->speed)*glide;
   float speed=v->speed*p[SPEED]*(p[REVERSE]?-1:1)*(v->back?-1:1);
   v->head=wrap(v->head,span);
   float dry=read_audio(tape,start+v->head,length);
   float edge=v->head<span*.5f?v->head:span-v->head;
   if(edge<fade)dry*=edge/fade;
   if(p[FREEZE]||v->ended||!speed)dry=0;
   if(!p[HOLD_BUS]){
    ring[v->write]=(int16_t)clip(dry+p[FEEDBACK]*v->last);
    v->write=(v->write+1)&(size-1);
    if(v->filled<size)v->filled++;
   }
   if(v->until--<=0){
    unsigned s=spawn(e,v,capacity,size,span,speed?speed:v->speed);
    if(s<capacity&&s>=windows)windows=s+1;
   }
   float l=0,r=0;
   for(unsigned j=0;j<windows;j++){
    grain*g=v->grains+j;
    if(!g->inc)continue;
    float x=g->phase,w=4*x*(1-x);
    w*=1+p[CONTOUR]*(w-1);
    float sample;
    if(g->bus){
     g->pos=wrap(g->pos,size);
     sample=g->pos+1<v->filled||v->filled==size?read_audio(ring,g->pos,size):0;
    }else{
     g->pos=wrap(g->pos,span);
     sample=read_audio(tape,start+g->pos,length);
    }
    sample*=w*.32f;
    l+=sample*g->left;r+=sample*g->right;
    g->pos+=g->step*(1+p[WARP]*(2*x-1));
    g->phase+=g->inc;
    if(g->phase>=1)g->inc=0;
   }
   v->last=(l+r)*.5f;
   // The recorder and feedback bus always see the ungated, unfiltered head.
   float d=p[MIX]-v->wet;
   v->wet+=d>.005f?.005f:d<-.005f?-.005f:d;
   float direct=filter(v->filters,&tf,dry)*dry_amp*(1-v->wet);
   left[i]+=(direct+filter(v->filters+1,&gf,l)*grain_gain*v->wet)*p[ME_LEVEL];
   right[i]+=(direct+filter(v->filters+2,&gf,r)*grain_gain*v->wet)*p[ME_LEVEL];
   if(!p[FREEZE]&&!v->ended){
    v->head+=speed;
    if(v->head<0||v->head>=span){
     if(p[MODE]==1){v->back^=1;v->head=v->head<0?0:span-.01f;}
     else if(p[MODE]==2)v->ended=1;
     else if(p[MODE]==4)v->head=(.5f+.5f*random_bi(e))*span;
    }
   }
  }
 }
 for(unsigned i=0;i<frames;i++){
  // Fixed headroom for the chosen limit avoids gain changes as notes release.
  static const float trim[]={1,1,.71f,.58f,.5f,.45f,.41f,.38f,.35f};
  float gain=trim[e->limit];
  out[2*i]=(int32_t)clip(left[i]*gain);
  out[2*i+1]=(int32_t)clip(right[i]*gain);
 }
}
void fe_render(fe_engine*e,int32_t*out,unsigned frames){
 while(frames){
  unsigned n=frames>32?32:frames;
  render_block(e,out,n);
  out+=2*n;frames-=n;
 }
}
