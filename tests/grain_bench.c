/* Standalone host comparison. Build with src/engine.c and -Isrc. */
#include "engine.h"
#include <stdio.h>
#include <time.h>
static fe_engine engine;
int main(void){
 for(unsigned voices=1;voices<=4;voices*=4)for(unsigned dense=0;dense<=1;dense++){
  fe_init(&engine);
  for(unsigned i=0;i<8192;i++)td_buffer()[i]=(int16_t)(i*139u);
  td_commit(8192);
  engine.grain_budget=24;
  fe_set(&engine,MIX,1);
  fe_set(&engine,RATE,dense?me_params[RATE].hi:8);
  fe_set(&engine,SIZE,dense?me_params[SIZE].hi:80);
  for(unsigned v=0;v<voices;v++)fe_on(&engine,60+v,110);
  unsigned hash=0;
  clock_t start=clock();
  for(unsigned b=0;b<60000;b++){
   int32_t out[64];
   if(b==30000)engine.grain_budget=8;
   fe_render(&engine,out,32);
   for(unsigned i=0;i<64;i++)hash=hash*33u+(unsigned)out[i];
  }
  printf("%u voices dense=%u %08x %.3fs\n",voices,dense,hash,(double)(clock()-start)/CLOCKS_PER_SEC);
  if(!hash)return 1;
 }
}
