/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef TAPEDECK_ENGINE_H
#define TAPEDECK_ENGINE_H
#include <stdint.h>
#define FE_RATE 44100
#define FE_VOICES 8
#define FE_GRAINS 24
enum {
 SPEED,ROTATE,START,LOOP,LENGTH,GLIDE,SOS,FADE,
 MODE,REVERSE,FREEZE,ATTACK,RELEASE,ROOT,ME_LEVEL,ME_PROB,
 PITCH,RATE,SIZE,CONTOUR,WARP,SPRAY,PATTERN,DETUNE,
 JITTER,VARIATION,SPACE,FEEDBACK,MIX,SOURCE,HOLD_BUS,SYNC,
 T_DEC,T_SUS,T_AMT,T_FILTER,T_CUT,T_RES,
 G_ATK,G_DEC,G_SUS,G_REL,G_AMT,G_FILTER,G_CUT,G_RES,FE_COUNT
};
typedef struct {const char *label;float lo,hi,initial;unsigned discrete;} me_param;
extern const me_param me_params[FE_COUNT];
typedef struct {float pos,step,phase,inc,left,right;unsigned bus;} grain;
typedef struct {float level,release;unsigned stage;} envelope;
typedef struct {float a,b;} filter_state;
typedef struct {
 float sound[FE_COUNT],wet;
 uint8_t locked[FE_COUNT];
 float head,speed,until,last;
 unsigned down,active,owner,key,back,serial,write,filled,ended,age;
 envelope amp[2];
 filter_state filters[3];
 grain grains[FE_GRAINS];
} td_voice;
typedef struct {
 float param[FE_COUNT],bend,glide,tempo;
 unsigned rng,generation,limit,grain_budget,age,cursor;
 td_voice voices[FE_VOICES];
} fe_engine;
void fe_limit(fe_engine*,unsigned);
int16_t *td_buffer(void);
void td_commit(unsigned);
void td_arm(void);
unsigned td_recording(void);
unsigned td_peak(unsigned bin);
unsigned td_cursor(const fe_engine*);
void td_record(const int32_t*,unsigned,float);
void fe_init(fe_engine*);
int fe_set(fe_engine*,unsigned,float);
void fe_trigger(fe_engine*,unsigned,unsigned,const uint16_t*);
void fe_locks(fe_engine*,td_voice*,const uint16_t*);
float fe_decode(unsigned,unsigned);
void fe_on(fe_engine*,unsigned,unsigned);
void fe_off(fe_engine*,unsigned);
void fe_release(fe_engine*);
void fe_render(fe_engine*,int32_t*,unsigned);
unsigned fe_count(const fe_engine*);
void fe_worker_hooks(int (*)(void (*)(void*),void*),int (*)(void));
unsigned fe_worker_stats(unsigned);
#endif
