// SPDX-License-Identifier: GPL-3.0-only
// Run after tools/build.py wasm. Each song starts with clean FX and the demo reel.
import {readFile} from 'node:fs/promises';
import assert from 'node:assert/strict';
const mod=await WebAssembly.compile(await readFile(new URL('../web/tapedeck.wasm',import.meta.url)));
const names=new Set(),phrases=new Set();
const db=x=>Math.round(100*Math.log10(Math.max(x,1e-12)))/10;
for(let id=0;id<64;id++){
 const e=new WebAssembly.Instance(mod).exports;
 e.af_init();
 assert(e.vf_preset_load(id));
 const bytes=new Uint8Array(e.memory.buffer),ptr=e.vf_preset_name(id);
 const name=new TextDecoder().decode(bytes.subarray(ptr,bytes.indexOf(0,ptr)));
 assert(name.length&&name.length<=18&&!names.has(name),name);
 names.add(name);
 const notes=Array.from({length:128},(_,i)=>e.vf_step(i));
 assert(!phrases.has(notes.join()),name);
 phrases.add(notes.join());
 let count=0;
 for(let step=0;step<128;step++){
  let locks=0;
  for(let p=0;p<46;p++)if(e.td_lock(step,p))locks++;
  if(notes[step])assert(locks>=2,name);
  count+=locks;
 }
 e.af_button(1,1,0);e.af_button(1,0,0);
 const signal=new Float32Array(e.memory.buffer,e.af_output(),512);
 const bar=16*Math.floor(44100*15/e.vf_setting(0));
 let sum=0,peak=0,hits=0,delta=0,last=0,side=0;
 for(let b=0;b<8;b++){
  let power=0;
  for(let start=0;start<bar;start+=256){
   const frames=Math.min(256,bar-start);
   e.af_render(frames);
   for(let i=0;i<frames*2;i+=2){
    const l=signal[i],r=signal[i+1];
    power+=l*l+r*r;
    side+=(l-r)**2;
    delta+=(l-last)**2;last=l;
    peak=Math.max(peak,Math.abs(l),Math.abs(r));
    if(Math.abs(l)>=.53149||Math.abs(r)>=.53149)hits++;
   }
  }
  assert(power/bar>1e-9,name+' quiet bar '+b);
  sum+=power;
 }
 assert.equal(e.af_control_get(5),0,name);
 assert.equal(hits,0,name+' output ceiling');
 const solo=new WebAssembly.Instance(mod).exports;
 solo.af_init();
 assert(solo.vf_preset_load(id));
 solo.af_key(60,100);
 const key=new Float32Array(solo.memory.buffer,solo.af_output(),512);
 let keyPeak=0;
 for(let block=0;block<128;block++){
  solo.af_render(256);
  for(const x of key)keyPeak=Math.max(keyPeak,Math.abs(x));
 }
 assert(keyPeak>.0001&&keyPeak<.53149,name+' key peak '+keyPeak);
 console.log(id,name.replaceAll(' ','_'),count,db(sum/(bar*16)),db(peak*peak),hits,db(2*delta/sum),db(side/sum),db(keyPeak*keyPeak));
}
