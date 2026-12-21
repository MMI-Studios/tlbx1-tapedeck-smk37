/* SPDX-License-Identifier: GPL-3.0-only */
#include "patch.h"
#include "runtime.h"
#include "control.h"
#define PARAMS FE_COUNT
#define ENGINE_ID 6u
#define PAYLOAD (52u + PARAMS*4u + 28u + 16u)
typedef char payload_fits[(PAYLOAD<=AF_PATCH_BYTES)?1:-1];
static unsigned char data[AF_PATCH_BYTES];
static unsigned selection,current,pending,request_id,slot,bytes,status,occupancy[4],confirm,save_destination;
static uint32_t word_at(const uint8_t *data,unsigned at){return (uint32_t)data[at]|(uint32_t)data[at+1]<<8|(uint32_t)data[at+2]<<16|(uint32_t)data[at+3]<<24;}
static uint32_t read32(unsigned at){return word_at(data,at);}
static void put32(unsigned at,uint32_t v){for(unsigned j=0;j<4;j++)data[at+j]=(unsigned char)(v>>(j*8));}
static uint32_t hash_of(const uint8_t *data,unsigned bytes){uint32_t h=2166136261u;for(unsigned i=0;i<bytes-4;i++)h=(h^data[i])*16777619u;return h;}
static uint32_t hash(unsigned n){return hash_of(data,n);}
static float getfloat(unsigned i){union {uint32_t u;float f;} v;v.u=read32(12+i*4);return v.f;}
static unsigned gate_byte(unsigned i){
 if(i<4)return vf_setting(8+i);
 unsigned s=12+(i-4)*2;
 return vf_setting(s)|(vf_setting(s+1)<<4);
}
static void capture(void){
 put32(0,0x31505354u);put32(4,ENGINE_ID);put32(8,PARAMS);
 for(unsigned i=0;i<PARAMS;i++){union{uint32_t u;float f;}v;v.f=vf_get(i);put32(12+i*4,v.u);}
 for(unsigned i=0;i<7;i++)put32(12+PARAMS*4+i*4,(uint32_t)vf_fx_get(i));
 for(unsigned i=0;i<3;i++)put32(12+PARAMS*4+28+i*4,vf_setting(i+2));
 for(unsigned i=0;i<36;i++)data[PAYLOAD-40+i]=gate_byte(i);
 put32(PAYLOAD-4,hash(PAYLOAD));bytes=PAYLOAD;
}
int td_patch_valid(const uint8_t *data,unsigned n){
 if(n!=PAYLOAD&&n!=244u&&n!=188u)return 0;
 unsigned count=word_at(data,8);
 if((count!=32&&count!=PARAMS)||n!=60+count*4+(n==PAYLOAD?36:0)||word_at(data,0)!=0x31505354u||
    word_at(data,4)!=ENGINE_ID||word_at(data,n-4)!=hash_of(data,n))return 0;
 for(unsigned i=0;i<count;i++){union{uint32_t u;float f;}bits={word_at(data,12+i*4)};float v=bits.f;if(!(v>=me_params[i].lo&&v<=me_params[i].hi))return 0;}
 for(unsigned i=0;i<7;i++){int32_t v=(int32_t)word_at(data,12+count*4+i*4);if(v<(i==5?-64:0)||v>(i==5?63:127))return 0;}
 if(word_at(data,12+count*4+36)>0x7fff)return 0;
 
 const uint8_t *gate=n==PAYLOAD?data+PAYLOAD-40:data;
 if(n==PAYLOAD&&(gate[0]>1||gate[1]>1||gate[2]>4||gate[3]>100))return 0;
 return 1;
}
static int restore(unsigned n){
 if(!td_patch_valid(data,n))return 0;
 unsigned count=read32(8);
 const uint8_t *gate=data+PAYLOAD-40;
 for(unsigned i=0;i<4;i++)vf_set_setting(8+i,n==PAYLOAD?gate[i]:i==3?6:0);
 for(unsigned i=0;i<64;i++)vf_set_setting(12+i,n==PAYLOAD?(gate[4+i/2]>>(4*(i%2)))&15:15);
 for(unsigned i=0;i<count;i++)vf_set(i,getfloat(i));
 if(count==32){
  for(unsigned i=32;i<PARAMS;i++)vf_set(i,me_params[i].initial);
  vf_set(T_FILTER,0);vf_set(G_FILTER,0);
  vf_set(G_ATK,vf_get(ATTACK));vf_set(G_REL,vf_get(RELEASE));
 }
 for(unsigned i=0;i<7;i++)vf_fx_set(i,(int32_t)read32(12+count*4+i*4));
 for(unsigned i=0;i<3;i++)vf_set_setting(i+2,read32(12+count*4+28+i*4));
 return 1;
}
void af_patch_reset(void){selection=current=pending=slot=bytes=status=confirm=save_destination=0;request_id++;for(unsigned i=0;i<4;i++)occupancy[i]=0;}
void af_patch_origin(unsigned i){current=selection=i;status=AF_PATCH_LOADED;}
unsigned af_patch_selection(void){return selection;}unsigned af_patch_current(void){return current;}
unsigned af_patch_status(void){return status;}unsigned af_patch_dirty(void){return af_patch_sound_dirty();}
unsigned af_patch_pending(void){return pending;}unsigned af_patch_request_id(void){return request_id;}
unsigned af_patch_slot(void){return slot;}unsigned af_patch_bytes(void){return bytes;}
unsigned char *af_patch_buffer(void){return data;}
void af_patch_slots_bank(unsigned bank,unsigned mask){if(bank<4)occupancy[bank]=mask&65535u;}
void af_patch_slots(unsigned mask){af_patch_slots_bank(0,mask);}
unsigned af_patch_occupied(void){return occupancy[selection>=64?(selection-64)/16:0];}
int af_patch_select(unsigned i){if(i>=128||pending)return 0;selection=i;status=AF_PATCH_READY;return 1;}
int af_patch_load(unsigned i){
 if(i>=128||pending)return 0;
 selection=i;
 if(i<64){if(!af_patch_factory_load(i)){status=AF_PATCH_ERROR;return 0;}af_patch_origin(i);return 1;}
 slot=i-64;bytes=0;pending=AF_PATCH_LOAD;request_id++;status=AF_PATCH_BUSY;return 1;
}
int af_patch_save(unsigned s){if(s>=64||pending)return 0;slot=s;capture();pending=AF_PATCH_SAVE;request_id++;status=AF_PATCH_BUSY;return 1;}
int af_patch_complete(unsigned id,int success,unsigned n){
 if(!pending||id!=request_id)return 0;
 unsigned op=pending;pending=0;
 if(!success||(op==AF_PATCH_LOAD&&!restore(n))){status=AF_PATCH_ERROR;return 0;}
 occupancy[slot/16]|=1u<<(slot%16);current=selection=64+slot;
 status=op==AF_PATCH_SAVE?AF_PATCH_SAVED:AF_PATCH_LOADED;
 int clean=1;
 if(op==AF_PATCH_SAVE){
  for(unsigned i=0;i<36;i++)if(gate_byte(i)!=data[PAYLOAD-40+i])clean=0;
  for(unsigned i=0;i<PARAMS;i++)if(vf_get(i)!=getfloat(i))clean=0;
  for(unsigned i=0;i<7;i++)if(vf_fx_get(i)!=(int32_t)read32(12+PARAMS*4+i*4))clean=0;
  for(unsigned i=0;i<3;i++)if(vf_setting(i+2)!=read32(12+PARAMS*4+28+i*4))clean=0;
 }
 af_patch_sound_loaded(current,clean);return 1;
}
static void browse(int d){int n=(int)(selection%16)+d;selection=(selection/16)*16+(unsigned)(n<0?0:n>15?15:n);status=AF_PATCH_READY;}
static void ask(unsigned*view,unsigned kind){if(pending)return;confirm=kind;*view=10;}
static void execute(unsigned*view){if(confirm==AF_PATCH_SAVE)af_patch_save(selection-64);else af_patch_load(selection);*view=9;confirm=0;}
int af_patch_button(unsigned*view,unsigned b,unsigned shift){
 /* Do not let the retired factory-only confirmation handler consume a shifted
  * PARA/Left press while a banked confirmation is open. */
 if(shift)return *view==10&&(b==AC_PARA||b==AC_LEFT);
 if(b==AC_PATCH){if(*view==9)ask(view,AF_PATCH_LOAD);else if(*view!=10){*view=9;selection=current;save_destination=0;}return 1;}
 if(*view==10&&(b==AC_PARA||b==AC_LEFT)){if(b==AC_PARA)execute(view);else{confirm=0;*view=9;}return 1;}
 if(*view==11&&(b==AC_LEFT||b==AC_PARA)){*view=9;save_destination=0;return 1;}
 if(*view==9&&(b==AC_LEFT||b==AC_RIGHT)){if(!pending)browse(b==AC_RIGHT?1:-1);return 1;}return 0;
}
int af_patch_pad(unsigned*view,unsigned p){
 if(*view==11){unsigned b=p<4?p:p>=8&&p<12?p-4:8;if(b<8&&(!save_destination||b>=4)){selection=b*16;*view=9;save_destination=0;status=AF_PATCH_READY;}return 1;}
 if(*view==10){if(p==0)execute(view);else if(p==1){confirm=0;*view=9;}return 1;}
 if(*view!=9)return 0;
 if(pending)return 1;
 if(p==0)ask(view,AF_PATCH_LOAD);else if(p==1)*view=V_HOME;
 else if(p==2){if(selection<64){save_destination=1;*view=11;}else ask(view,AF_PATCH_SAVE);}
 else if(p==3){save_destination=0;*view=11;}
 return 1;
}
int af_patch_encoder(unsigned view,unsigned k,int d){if(view!=9)return 0;if(!k&&!pending)browse(d);return 1;}
int af_patch_lights(unsigned view,unsigned ms,unsigned*out){if(view==11){unsigned b=selection/16,p=b<4?b:b+4;*out=save_destination?0x0f00u:0x0f0fu;if((ms/250)%2)*out&=~(1u<<p);return 1;}if(view==9||view==10){*out=view==9?15u:3u;return 1;}return 0;}
int af_patch_draw(unsigned view,unsigned playing){
 if(view<9||view>11)return 0;
 ui_begin();ui_header(view==11?"BANK SELECT":view==10?"CONFIRM":"PATCHES",UI_INK,-1,-1);
 if(view==11){ui_text(8,40,224,UI_INK,save_destination?"SAVE: CHOOSE USER BANK":"FACTORY: PADS 1-4");ui_text(8,64,224,UI_INK,"USER: PADS 9-12");static const char*genres[4]={"F1 ORIGINALS","F2 INDUSTRIAL","F3 AMBIENT","F4 TECHNO-TRANCE"};for(unsigned i=0;i<4;i++)ui_text(8,96+i*20,224,UI_MUTED,genres[i]);ui_text(8,186,224,UI_MUTED,"LEFT / PARA: CANCEL");}
 else {char label[40],n[12];unsigned b=selection/16;label[0]=b<4?'F':'U';label[1]=(char)('1'+b%4);label[2]=' ';label[3]='#';label[4]=(char)('0'+(selection%16+1)/10);label[5]=(char)('0'+(selection%16+1)%10);label[6]=0;
 ui_text(8,34,224,UI_ORANGE,label);ui_text(8,62,224,UI_INK,selection<64?af_patch_factory_name(selection):(occupancy[(selection-64)/16]&(1u<<(selection%16)))?"USER PATCH":"EMPTY USER PATCH");(void)n;
 ui_text(8,100,224,UI_MUTED,view==10?(confirm==AF_PATCH_SAVE?"SAVE USER PATCH?":selection<64&&af_patch_factory_sequence(selection)?"LOAD SOUND + SEQ?":"LOAD SOUND?"):"ARROWS / K1: PATCH");
 ui_text(8,130,224,UI_INK,view==10?"P1 CONFIRM / P2 CANCEL":"P1 LOAD / P2 HOME");
 if(view!=10)ui_text(8,156,224,UI_INK,"P3 SAVE / P4 BANKS");
 #ifdef TD_BOARD
 if(selection>=64)ui_text(8,205,224,UI_ORANGE,"USER / FLASH");
#endif
 ui_text(8,185,224,status==AF_PATCH_ERROR?UI_ORANGE:UI_MUTED,status==AF_PATCH_BUSY?"STORAGE BUSY":status==AF_PATCH_ERROR?"STORAGE FAILED / EMPTY":status==AF_PATCH_SAVED?"SAVED":status==AF_PATCH_LOADED?"LOADED":"");
 }ui_text(8,UI_FOOT,224,playing?UI_ORANGE:UI_MUTED,playing?"PLAY":"STOP");return 1;
}

