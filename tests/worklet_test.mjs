import assert from 'node:assert/strict';
import {readFile} from 'node:fs/promises';
let Processor, state, meta;
globalThis.AudioWorkletProcessor=class {
 port={postMessage(m){
  if(m.type==='error')throw Error(m.error);
  if(m.type==='state')state=m.state;
  if(m.type==='meta')meta=m;
 }};
};
globalThis.registerProcessor=(name,impl)=>{assert.equal(name,'tapedeck');Processor=impl;};
await import('../web/worklet.js');
const module=await WebAssembly.compile(await readFile(new URL('../web/tapedeck.wasm',import.meta.url)));
const instrument=new Processor({processorOptions:{module}});
assert.equal(meta.labels.length,46);
assert.equal(state.sim.params.length,46);
assert.equal(meta.presets.length,64);
const project=instrument.project();
instrument.validate(project);
assert.equal(project.settings[6],4);
assert.equal(project.grainBudget,12);
assert.throws(()=>instrument.validate({...project,g8:[1]}));
const gate=[1,1,4,30,...Array.from({length:64},(_,i)=>i%16)];
instrument.command(['load',{...project,g8:gate}]);
assert.deepEqual(instrument.project().g8,gate);
instrument.command(['load',{...project,g8:undefined}]);
assert.equal(instrument.project().g8[0],0);
// Recreate the previous sound payload from the unchanged prefix.
{
 const e=instrument.e;
 assert.equal(e.af_patch_save(0),1);
 const bytes=new Uint8Array(e.memory.buffer,e.af_patch_buffer(),e.af_patch_bytes());
 assert.equal(bytes.length,280);
 e.af_patch_complete(e.af_patch_request_id(),1,bytes.length);
 let hash=2166136261;
 for(const x of bytes.subarray(0,240))hash=Math.imul(hash^x,16777619);
 new DataView(bytes.buffer,bytes.byteOffset).setUint32(240,hash,true);
 e.vf_set_setting(8,1);
 assert.equal(e.af_patch_load(64),1);
 assert.equal(e.af_patch_complete(e.af_patch_request_id(),1,244),1);
 assert.equal(e.vf_setting(8),0);
}
assert.throws(()=>instrument.validate({...project,grainBudget:17}));
instrument.command(['load',{...project,grainBudget:24}]);
assert.equal(instrument.project().grainBudget,24);
instrument.e.vf_preset_load(0);
assert.equal(instrument.project().grainBudget,24);
instrument.command(['load',{...project,grainBudget:undefined}]);
assert.equal(instrument.project().grainBudget,12);
assert.equal(project.params[28],.5);
instrument.command(['load',{...project,version:1,params:project.params.slice(0,32),settings:project.settings.slice(0,6)}]);
assert.equal(instrument.project().settings[6],1);
assert.equal(instrument.project().params[35],0);
instrument.command(['button',0,1,0]);
instrument.command(['button',9,1,0]);
instrument.command(['button',9,0,0]);
instrument.command(['button',0,0,0]);
instrument.command(['button',15,1,0]);
instrument.command(['button',15,0,0]);
assert.equal(state.fadersEnabled,true);
assert.equal(state.faderLabels[3],'FEEDBACK');
instrument.command(['fader',3,127]);
instrument.command(['wheel',1,0]);
assert.equal(state.sim.params[44],20);
assert.equal(state.sim.params[28],.5);
instrument.command(['load',project]);
const channels=[new Float32Array(128),new Float32Array(128)];
function play(){
 instrument.command(['key',60,100]);
 let stereo=false,peak=0;
 for(let k=0;k<90;k++){
  instrument.process([], [channels]);
  for(let i=0;i<128;i++){
   const l=channels[0][i],r=channels[1][i];
   peak=Math.max(peak,Math.abs(l),Math.abs(r));
   if(l!==r)stereo=true;
  }
 }
 assert(peak>0&&peak<=1);
 assert(stereo);
 instrument.command(['key',60,0]);
}
play();
instrument.command(['tape',Int16Array.from({length:22050},(_,i)=>12000*Math.sin(i*.03))]);
assert.equal(new Int16Array(instrument.e.memory.buffer,instrument.e.td_buffer(),10)[3],Math.trunc(12000*Math.sin(.09)));
instrument.command(['param',28,1]);
play();
const press=id=>{instrument.command(['button',id,1,0]);instrument.command(['button',id,0,0]);};
press(11);
instrument.command(['pad',0,1]);
instrument.command(['encoder',1,28]);
instrument.command(['encoder',2,50]);
instrument.command(['pad',0,0]);
const saved=instrument.project();
assert.deepEqual(saved.locks,[[0,28,65535]]);
assert.equal(saved.steps[0],0);
assert.throws(()=>instrument.validate({...saved,locks:[[128,28,1]]}));
assert.throws(()=>instrument.validate({...saved,locks:[[0,6,1]]}));
instrument.command(['load',{...saved,version:2}]);
assert.equal(instrument.project().locks.length,0);
instrument.command(['load',saved]);
assert.deepEqual(instrument.project().locks,saved.locks);
press(2);press(1);press(9);
instrument.command(['encoder',0,1]);
assert(state.sim.recording);
assert(instrument.e.td_lock(0,0)>0);
instrument.command(['button',0,1,0]);
instrument.command(['pad',4,1]);
instrument.command(['pad',4,0]);
instrument.command(['button',0,0,0]);
assert.equal(instrument.e.af_control_get(0),0);
assert.equal(instrument.e.af_control_get(1),2);
console.log('WASM worklet audio, step edit, motion, envelope shortcut and project round trip passed');
