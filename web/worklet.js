// SPDX-License-Identifier: GPL-3.0-only
const COUNT=46;
class TapeDeckProcessor extends AudioWorkletProcessor {
 constructor(options){super();this.e=new WebAssembly.Instance(options.processorOptions.module,{}).exports;this.e.af_init();this.frames=0;this.port.onmessage=event=>this.command(event.data);this.port.postMessage({type:'font',data:new Uint8Array(this.e.memory.buffer,this.e.ac_display_font(),480).slice()});this.meter=0;this.port.postMessage({type:'meta',presets:Array.from({length:this.e.vf_preset_count()},(_,i)=>this.cstr(this.e.vf_preset_name(i))),labels:Array.from({length:COUNT},(_,i)=>this.label(i)),ranges:Array.from({length:COUNT},(_,i)=>[this.e.vf_meta(i,0),this.e.vf_meta(i,1),this.e.vf_meta(i,2)?1:0])});this.snapshot();}
 label(p){let a=this.e.vf_label(p),s='';const m=new Uint8Array(this.e.memory.buffer);while(m[a])s+=String.fromCharCode(m[a++]);return s;}
 automation(){
  const rows=[];
  for(let s=0;s<128;s++)for(let p=0;p<COUNT;p++){
   const code=this.e.td_lock(s,p);
   if(code)rows.push([s,p,code]);
  }
  return rows;
 }
 project(){const e=this.e;return {format:'tapedeck-project',version:3,grainBudget:e.vf_setting(7),g8:Array.from({length:68},(_,i)=>e.vf_setting(8+i)),locks:this.automation(),params:Array.from({length:COUNT},(_,i)=>e.vf_get(i)),steps:Array.from({length:128},(_,i)=>e.vf_step(i)),settings:Array.from({length:7},(_,i)=>e.vf_setting(i)>>>0),fx:Array.from({length:7},(_,i)=>e.vf_fx_get(i))};}
 validate(p){const e=this.e;if(p?.g8!==undefined&&(!Array.isArray(p.g8)||p.g8.length!==68||!Array.from(p.g8).every((v,i)=>Number.isInteger(v)&&v>=0&&v<=(i<2?1:i===2?4:i===3?100:15))))throw Error('Invalid G8 pattern');
 if(p?.grainBudget!==undefined&&![8,12,16,24].includes(p.grainBudget))throw Error('Invalid grain budget');if(p?.format!=='tapedeck-project'||![2,3].includes(p.version)||!Array.isArray(p.params)||p.params.length!==COUNT||!p.params.every((v,i)=>Number.isFinite(v)&&v>=e.vf_meta(i,0)&&v<=e.vf_meta(i,1)&&(!e.vf_meta(i,2)||Number.isInteger(v)))||!Array.isArray(p.steps)||p.steps.length!==128||!p.steps.every(v=>Number.isInteger(v)&&v>=0&&v<=128)||!Array.isArray(p.settings)||p.settings.length!==7||p.settings[6]<1||p.settings[6]>8||!p.settings.every(Number.isInteger)||p.settings[0]<30||p.settings[0]>300||p.settings[1]<0||p.settings[1]>1||!p.settings.slice(2,4).every(v=>v>=0&&v<=0xffffffff)||p.settings[4]<0||p.settings[4]>0x7fff||p.settings[5]<0||p.settings[5]>127||!Array.isArray(p.fx)||p.fx.length!==7||!p.fx.every((v,i)=>Number.isInteger(v)&&v>=(i===5?-64:0)&&v<=(i===5?63:127)))throw Error('Invalid Tape-Deck project; current sound unchanged');
  if(p.version===3){
   if(!Array.isArray(p.locks)||p.locks.length>128*COUNT)throw Error('Invalid step locks');
   const seen=new Set();
   for(const row of p.locks){
    if(!Array.isArray(row)||row.length!==3||!row.every(Number.isInteger))throw Error('Invalid lock entry');
    const [s,id,code]=row,key=s*COUNT+id;
    if(s<0||s>=128||id<0||id>=COUNT||id===6||code<1||code>65535||seen.has(key))throw Error('Invalid lock value');
    seen.add(key);
   }
  }
 }
 cstr(a){let s='';const m=new Uint8Array(this.e.memory.buffer);while(m[a])s+=String.fromCharCode(m[a++]);return s;}
 command(c){const e=this.e;try{const[type,...a]=c;if(type==='tape'){
    const data=a[0];
    if(!(data instanceof Int16Array)||data.length<128||data.length>44100)return;
    e.af_release();
    new Int16Array(e.memory.buffer,e.td_buffer(),data.length).set(data);
    e.td_commit(data.length);
   }else if(type==='setting')e.vf_set_setting(...a);else if(type==='param')e.vf_set(...a);else if(type==='preset')e.af_patch_load(a[0]);else if(type==='patch-save')e.af_patch_save(a[0]);else if(type==='patch-slots')a[0].forEach((mask,bank)=>e.af_patch_slots_bank(bank,mask));else if(type==='patch-result'){if(e.af_patch_pending()&&e.af_patch_request_id()===a[0]){const bytes=a[2];let ok=!!a[1];if(bytes){if(!(bytes instanceof Uint8Array)||bytes.length>280)ok=false;else new Uint8Array(e.memory.buffer,e.af_patch_buffer(),bytes.length).set(bytes);}e.af_patch_complete(a[0],ok?1:0,bytes?.length||0);}}else if(['button','pad','key','encoder','fader','wheel','midi'].includes(type))e['af_'+type](...a);else if(type==='sustain')e.af_midi(0xb0,64,a[0]?127:0);else if(type==='panic')e.af_release();else if(type==='save')this.port.postMessage({type:'project',data:this.project()});else if(type==='load'){if(e.af_patch_pending())throw Error('Wait for patch storage to finish before importing.');let p=a[0];
    if(p?.version===1&&Array.isArray(p.params)&&p.params.length===32&&Array.isArray(p.settings)&&p.settings.length===6){
     const params=Array.from({length:COUNT},(_,i)=>i<32?p.params[i]:e.vf_meta(i,3));
     params[35]=params[43]=0;params[38]=params[11];params[41]=params[12];
     p={...p,version:2,params,settings:[...p.settings,1]};
    }
    this.validate(p);e.af_release();e.vf_set_setting(7,p.grainBudget??12);
    (p.g8??[0,0,0,6,...Array(64).fill(15)]).forEach((v,i)=>e.vf_set_setting(i+8,v));e.td_clear_locks();if(p.version===3)for(const row of p.locks)e.td_set_lock(...row);p.params.forEach((v,i)=>e.vf_set(i,v));p.steps.forEach((v,i)=>e.vf_set_step(i,v));p.settings.forEach((v,i)=>e.vf_set_setting(i,v));p.fx.forEach((v,i)=>e.vf_fx_set(i,v));}this.snapshot();}catch(error){this.port.postMessage({type:'error',error:String(error)});}}
 snapshot(){const e=this.e;this.patchRequest();e.af_draw();const view=e.af_control_get(0);
 const ids=[0,1,2,3].map(k=>e.af_control_get(10+k));
 const faders=ids.map(id=>{
  if(id>=COUNT)return 0;
  const lo=e.vf_meta(id,0),hi=e.vf_meta(id,1);
  const x=(e.td_display(id)-lo)/(hi-lo);
  return 127*(this.label(id).endsWith(' MS')&&this.label(id)!=='SIZE MS'?Math.cbrt(x):x);
 });
 const labels=[0,2,7,8].includes(view)?Array.from({length:8},(_,i)=>this.label(e.vf_knob(i))):view===12?['G8','RATE X','SMOOTH MS','STEP','GAIN']:view===4?['DISTORTION','CHORUS','DELAY SEND','REVERB SEND','LEVEL','PAN','GLIDE']:view===6?['LEVEL','PAN']:view===1?['NOTE','PARAM','VALUE','CLEAR ONE','CLEAR STEP']:view===3?[['MASTER','POLYPHONY','GRAIN BUDGET','G8 POSITION'],['TEMPO'],['HOLD'],[]][e.af_control_get(6)]:[];
 this.port.postMessage({type:'state',state:{sim:{recording:!!e.af_control_get(7),patchDirty:e.af_patch_dirty(),patchStatus:e.af_patch_status(),patchSelection:e.af_patch_selection(),master:e.vf_setting(5),hold:e.vf_setting(1),preset:e.vf_preset_loaded(),params:Array.from({length:COUNT},(_,i)=>e.vf_get(i))},ui:{view,step_page:e.af_control_get(2),shift:e.af_control_get(3),lane:0},playing:!!e.af_control_get(4),position:e.af_control_get(5),display:new Uint8Array(e.memory.buffer,e.ac_display_data(),e.ac_display_count()*56).slice(),padLights:e.af_pad_lights(0),buttonLights:e.af_button_lights(),visual:new Int16Array(e.memory.buffer,e.af_visual_data(),256).slice(),spectrum:new Uint16Array(e.memory.buffer,e.af_visual_bins(),32).slice(),knobLabels:labels,faderLabels:view===0||view===7||(view===1&&ids[0]<COUNT)?ids.map(id=>this.label(id)):view===6?['LEVEL','Inactive','Inactive','Inactive']:['Inactive','Inactive','Inactive','Inactive'],faderValues:view===6?[e.vf_fx_get(4),0,0,0]:faders,fadersEnabled:[0,6,7].includes(view)||(view===1&&ids[0]<COUNT)}});}
 patchRequest(){
  const e=this.e,op=e.af_patch_pending(),id=e.af_patch_request_id();
  if(!op||id===this.patchRequestId)return;
  this.patchRequestId=id;
  this.port.postMessage({type:'patch-storage',id,op,slot:e.af_patch_slot(),data:op===2?new Uint8Array(e.memory.buffer,e.af_patch_buffer(),e.af_patch_bytes()).slice():null});
 }
 process(_in,outputs){const out=outputs[0];this.e.af_render(out[0].length);const data=new Float32Array(this.e.memory.buffer,this.e.af_output(),out[0].length*2);for(let i=0;i<out[0].length;i++){out[0][i]=data[i*2];if(out[1])out[1][i]=data[i*2+1];}for(let i=0;i<out[0].length*2;i++)this.meter+=data[i]*data[i];this.frames+=out[0].length;if(this.frames>=2205){this.port.postMessage({type:'meter',rms:Math.sqrt(this.meter/(this.frames*2))});this.meter=0;this.frames=0;this.snapshot();}return true;}
}
registerProcessor('tapedeck',TapeDeckProcessor);
