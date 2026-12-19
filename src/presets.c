/* SPDX-License-Identifier: GPL-3.0-only */
#include "presets.h"
#include "effects.h"

const char*const fp_names[FP_COUNT]={
 "Pocket Gamelan","VHS Honeymoon","Shrimp Radio","Inside Out",
 "Rubber Stair","Morse Orchard","Doppler Birds","Bad Splice",
 "Under Ice","Toy Funeral","Tape Gecko","Halfway Home",
 "Polaroid Jam","Inchworm Choir","Radar Love","End Of Reel",
 "Cold Press","Arc Welder","Cargo Cult","Cage Elevator",
 "Factory Teeth","Gas Mask","Dead Relay","Piston Chapel",
 "Breaker Trip","Oil Slick","Steel Rain","Null Cathedral",
 "Rat King","Cut The Feed","Red Concrete","Heat Death",
 "Salt Planet","Pollen Drift","Slow Eclipse","Porcelain Sky",
 "Moth Language","Signal In Snow","Folded Light","Tide Table",
 "Lunar Dial","Ash Choir","Before Dawn","Sunken Arcade",
 "Glacier Radio","Birds At 3AM","Paper Aurora","Last Window",
 "Acid Transit","Tunnel Runner","Blue Hour 303","Prism Gate",
 "Afterburn","Ice Laser","Neon Dive","Glass Motor",
 "Mirage Stack","Dub Lattice","Helix Rise","Bass Cabinet",
 "Solar Flare","Reverse Grid","Eel Circuit","Exit Velocity",
};

enum gesture {Bell,Melt,Ratchet,Rewind,Acid,Pluck,Orbit,Chop,Glass,Dust,
 Bounce,Bloom,Funk,Choir,Echo,Brake,Press,Drum,Saw,Breath};
typedef struct {
 unsigned char bpm,key,gesture;
 float speed;
 int pitch,rate,ms,mix,spray,cut;
 unsigned char drive,chorus,delay,verb,level;
 // Two bars of scale degrees followed by the path across eight tape slices.
 char call[17],answer[17],slices[9];
} score;
static const score book[FP_COUNT]={
 // Originals
 {106,60,Bell,1.00f,12,38,74,56,4,5100,0,16,31,29,123, "0..4.7.2..4.1.5.", "0.4..2..76.4..1.", "04217365"}, // Pocket Gamelan
 {82,55,Melt,0.75f,7,26,184,42,12,1850,4,48,22,58,109, "0.....4.2....7..", "5...3..4....1..2", "50621437"}, // VHS Honeymoon
 {137,67,Ratchet,1.50f,19,61,22,72,28,7300,12,8,46,12,108, "0.0.400...87.0..", ".3.3..339...74.1", "72315046"}, // Shrimp Radio
 {96,58,Rewind,-1.00f,-12,29,112,49,5,3300,0,35,53,32,110, "...40..7..3.2...", "..14.5..7.4...20", "40162537"}, // Inside Out
 {118,48,Acid,0.50f,12,35,68,28,2,760,18,25,12,7,111, "0.7..06.5..2.30.", "0.7..01.23.4.6.7", "03074126"}, // Rubber Stair
 {112,63,Pluck,1.00f,24,47,34,61,8,4000,0,5,62,34,116, "04..4..07...27..", "3..38.3..51.0...", "36140275"}, // Morse Orchard
 {93,64,Orbit,1.33f,5,44,143,87,25,4800,0,30,37,64,108, "0....76....3..4.", ".2...43..8..1...", "25361740"}, // Doppler Birds
 {126,54,Chop,0.92f,-5,54,49,46,3,2250,28,6,17,14,102, "0..02.40.0..40.5", "0...2710..3.2410", "07412036"}, // Bad Splice
 {68,50,Glass,0.67f,19,32,268,83,19,970,0,49,14,81,126, "0.........4.....", "2......7.....6..", "64531207"}, // Under Ice
 {74,59,Dust,1.00f,-12,15,96,39,36,1490,14,39,23,48,111, "7...6.5.4.....2.", "3...1..20.......", "07261543"}, // Toy Funeral
 {123,61,Bounce,1.50f,7,58,53,51,6,3100,7,0,36,25,102, ".0.4..0.73.0...2", ".0.4.20.854..3..", "14730256"}, // Tape Gecko
 {88,57,Bloom,0.80f,12,24,320,63,7,1620,0,61,33,57,105, "0....2..4......7", "5...4.....32....", "45271036"}, // Halfway Home
 {102,53,Funk,1.00f,7,27,84,25,5,1400,15,24,19,9,103, "0..7..0..3.40..2", ".5..0.3..07.24..", "35062174"}, // Polaroid Jam
 {79,62,Choir,0.60f,12,51,210,91,42,2400,0,56,26,71,116, "0...4......8....", ".6....2.1......4", "26407351"}, // Inchworm Choir
 {120,60,Echo,1.00f,-7,42,117,67,10,3180,5,14,68,22,110, "0.....4....7..9.", "..8....6.4..2...", "76140325"}, // Radar Love
 {100,52,Brake,1.12f,-12,36,138,45,12,2100,21,34,42,43,103, "0.0.4..3..0.72..", "5..4..3.2.1.0...", "57231064"}, // End Of Reel
 // Industrial
 {100,60,Press,0.50f,-12,52,61,33,2,920,43,2,10,19,112, "0..21.20.02.1.23", "00..1.2.30.21..2", "04270513"}, // Cold Press
 {148,54,Ratchet,1.25f,13,64,19,72,16,6100,51,0,22,12,102, "0.2221.2.32.2111", "0.222..23202....", "27160345"}, // Arc Welder
 {112,54,Drum,0.72f,7,40,57,28,6,1860,26,14,16,24,115, "0..2.13.0.2.1...", "0.2.3.1..020.132", "70416023"}, // Cargo Cult
 {85,53,Brake,-0.68f,-19,23,172,63,14,1180,35,35,42,56,122, "0.....1...0.4...", "0..0...4...31.0.", "17035624"}, // Cage Elevator
 {135,49,Saw,0.89f,6,62,32,52,4,2420,57,9,11,6,95, "0.001.04001.0.11", "0.301.040.1.3210", "64012537"}, // Factory Teeth
 {96,41,Breath,0.58f,24,55,86,82,49,3040,20,39,12,61,126, "0....1..0..2...1", "0...1.1...02.3..", "37125046"}, // Gas Mask
 {122,56,Chop,1.00f,-11,49,46,52,9,3280,34,0,37,13,102, "00.0..1.000..4..", "00..1.00..41.106", "61073425"}, // Dead Relay
 {116,48,Bell,0.80f,18,43,131,56,3,1810,31,18,39,70,122, "0.3..2..0.12..4.", "0.3..2..1.11.10.", "32450617"}, // Piston Chapel
 {154,50,Press,1.80f,-24,61,28,39,11,3700,59,0,0,6,95, "002012.200201322", "002.1.2...301...", "61004275"}, // Breaker Trip
 {93,44,Acid,0.52f,-7,25,113,36,8,890,36,32,25,23,114, "0..1.00.4.31..00", "0..14001.....3.1", "41576203"}, // Oil Slick
 {132,61,Dust,1.62f,23,59,38,77,62,6100,22,7,31,45,117, ".2.2222.1.232.2.", ".2.12.22.3.21.22", "27364510"}, // Steel Rain
 {73,46,Choir,0.49f,6,38,385,78,23,1220,29,51,15,82,126, "0.......1.....4.", ".0....0....61...", "13602547"}, // Null Cathedral
 {144,56,Bounce,-1.25f,1,56,64,42,6,2520,42,14,28,14,96, "0.1.301.0301.4.1", "0.130.10.4...111", "56413027"}, // Rat King
 {128,52,Rewind,1.00f,-17,45,92,66,24,4300,24,26,43,18,119, "0...210.0..13.2.", ".01.210....10321", "34021765"}, // Cut The Feed
 {108,61,Drum,0.45f,19,39,42,23,3,1200,53,2,13,36,112, "0...1.2..0.31.22", "0..01...0.2..311", "02473165"}, // Red Concrete
 {64,50,Melt,0.58f,-12,60,285,88,53,1670,38,50,38,74,114, "0.....1.......6.", "0.......43......", "62075314"}, // Heat Death
 // Ambient
 {58,55,Bloom,0.50f,19,32,350,78,12,1780,0,50,23,80,104, "0.........4.....", "2.......7......6", "01426735"}, // Salt Planet
 {76,64,Dust,1.22f,12,52,47,86,55,4390,0,16,47,68,109, "..7..4.....2..6.", ".8..5....3.....4", "36721405"}, // Pollen Drift
 {49,48,Melt,0.37f,-7,21,420,74,17,1060,0,73,12,88,108, "0...............", "4..........1....", "05214673"}, // Slow Eclipse
 {86,67,Bell,0.94f,24,28,126,56,4,5700,0,25,37,72,115, "7......4..2.....", "6.....8.....3...", "34165720"}, // Porcelain Sky
 {72,57,Breath,0.86f,16,47,114,95,45,2990,0,51,45,69,105, "0.....4..1......", ".3......7.....2.", "46035172"}, // Moth Language
 {81,58,Echo,1.00f,7,36,175,65,15,2150,0,24,76,51,102, "0......7......2.", ".....4....1....5", "26071453"}, // Signal In Snow
 {65,61,Glass,-0.74f,12,26,314,94,9,3020,0,63,24,70,111, "0...2.......4...", "..7......8......", "52014673"}, // Folded Light
 {62,53,Orbit,0.64f,-12,23,363,59,21,1720,0,48,39,63,102, "0........4...5..", "..6...4.....1...", "76325014"}, // Tide Table
 {98,63,Pluck,0.88f,19,41,82,58,3,3510,0,10,64,55,117, "4..2....7.....0.", "..8....7..5....4", "02643175"}, // Lunar Dial
 {54,50,Choir,0.55f,7,42,429,89,25,1350,2,69,14,81,118, "0.......4.......", "5..........2...1", "62134705"}, // Ash Choir
 {71,59,Rewind,-0.96f,12,29,223,61,14,2380,0,34,49,67,104, "...0.......2..4.", "......7....6...2", "17462035"}, // Before Dawn
 {90,51,Bounce,0.70f,24,56,66,54,13,1200,7,31,54,58,106, "0....7....2....4", "5......2.6..4...", "51240367"}, // Sunken Arcade
 {47,52,Brake,0.42f,-5,18,450,68,23,800,0,58,33,82,105, "0.............2.", "....4...........", "73024165"}, // Glacier Radio
 {83,70,Orbit,1.00f,14,43,79,80,31,6110,0,14,47,49,100, "..47..2.......5.", "....85.....41...", "24137605"}, // Birds At 3AM
 {68,60,Bloom,0.82f,12,46,241,71,6,3600,0,64,48,74,102, "0......2..4...7.", "8.........6..4..", "41652370"}, // Paper Aurora
 {60,56,Glass,0.50f,24,33,410,99,7,2100,0,43,31,86,116, "0...........7...", "..4.....2.......", "50426173"}, // Last Window
 // Techno / Trance
 {132,45,Acid,1.00f,12,35,72,24,1,690,29,8,15,6,102, "0.07.00.30.0.170", "0.070040.0307104", "04173256"}, // Acid Transit
 {146,50,Saw,0.75f,7,53,64,49,4,2550,21,23,25,15,104, ".000.070.003.040", ".000.070.430.140", "02416735"}, // Tunnel Runner
 {126,54,Funk,0.94f,-12,44,88,32,3,1200,13,25,27,16,103, "0..4.07...307.4.", "0.7..40.3..4.175", "35146027"}, // Blue Hour 303
 {140,60,Chop,1.00f,12,56,107,62,8,3210,7,38,39,33,105, ".4.7.2.7.4.8.2.7", ".3.7.1.6.3.7.5.8", "70352614"}, // Prism Gate
 {152,55,Drum,0.68f,19,51,37,26,5,1520,42,0,10,15,103, "0.220.210.220122", "0.2201220.2.0312", "37021546"}, // Afterburn
 {138,62,Ratchet,1.50f,12,63,28,76,13,6500,9,21,52,31,109, "0.479..74.278.74", "0.479.74028.96.2", "14607325"}, // Ice Laser
 {134,52,Brake,0.90f,7,34,125,44,6,1780,23,18,32,18,102, "0.7.6.5.4..230.0", "0.7.6.5.4310.0.4", "32176054"}, // Neon Dive
 {125,57,Bell,1.00f,19,47,95,47,3,3210,4,12,43,33,121, ".0.47..0.4.7..2.", ".0.47.02.4.7.65.", "67102435"}, // Glass Motor
 {142,58,Choir,1.00f,7,43,200,65,6,3840,9,65,23,48,107, "0.4.7.2.4.7.2.4.", "1.5.8.3.5.8.3.5.", "03641572"}, // Mirage Stack
 {119,49,Echo,0.67f,12,21,163,49,5,970,14,38,74,40,112, "..0...3....0..4.", "..0...3..1....70", "01734265"}, // Dub Lattice
 {144,61,Orbit,1.12f,7,60,119,69,19,3680,7,31,38,30,105, "0247248702472489", "1358358913589753", "41076352"}, // Helix Rise
 {128,51,Press,0.80f,-12,47,64,31,1,1100,31,7,12,8,108, "0.2.1.200.231.2.", "0.2.10200.221302", "04631752"}, // Bass Cabinet
 {139,64,Bloom,0.95f,12,40,208,54,8,4900,0,52,43,50,100, ".7..42.7.9..74.2", ".8..53.8.9.87543", "27364150"}, // Solar Flare
 {136,52,Rewind,-1.00f,5,51,83,40,3,2480,24,18,42,16,110, "..0.7.0...0.4.05", "..0.7.04.30.4.07", "52340176"}, // Reverse Grid
 {147,46,Acid,0.92f,19,58,46,34,8,930,28,5,23,10,103, "0010.0407100.031", "0010.07043010741", "40761253"}, // Eel Circuit
 {150,57,Saw,1.00f,12,54,128,57,7,4600,18,45,41,38,99, "0.470.472.592.59", "3.583.581.479741", "01354267"}, // Exit Velocity
};

unsigned fp_tempo(unsigned id){return id<FP_COUNT?book[id].bpm:120;}

void fp_load(fe_engine*e,unsigned id){
 if(id>=FP_COUNT)return;
 unsigned limit=e->limit,budget=e->grain_budget;
 fe_init(e);fe_limit(e,limit);e->grain_budget=budget;
 const score*s=book+id;
 unsigned g=s->gesture,bank=id/16;
 float*p=e->param;
 p[SPEED]=s->speed;p[PITCH]=s->pitch;p[RATE]=s->rate;p[SIZE]=s->ms;
 p[MIX]=s->mix*.01f;p[SPRAY]=s->spray*.01f;
 p[T_CUT]=s->cut;p[G_CUT]=1200+s->cut*1.7f;
 p[LOOP]=(s->slices[0]-'0')*.125f;
 p[LENGTH]=.125f;p[START]=s->speed<0?.55f:.035f;
 p[FADE]=2;p[SPACE]=bank==2?.96f:.64f;
 p[ME_LEVEL]=.78f;
 p[T_DEC]=90;p[T_SUS]=.62f;p[RELEASE]=110;
 p[G_ATK]=8;p[G_DEC]=180;p[G_SUS]=.78f;p[G_REL]=280;
 p[T_RES]=.28f;p[G_RES]=.32f;
 if(bank==2){
  p[ATTACK]=48;p[RELEASE]=1300;p[G_ATK]=74;p[G_REL]=1900;
  p[VARIATION]=.26f;p[DETUNE]=.22f;p[LENGTH]=.25f;
 }else if(bank==1){
  p[T_DEC]=40;p[T_SUS]=.4f;p[RELEASE]=48;p[G_REL]=116;p[DETUNE]=.85f;
 }else if(bank==3){
  p[T_DEC]=63;p[T_SUS]=.54f;p[RELEASE]=62;p[G_REL]=130;p[SYNC]=1;
 }
 switch(g){
 case Bell: p[T_DEC]=26;p[T_SUS]=.13f;p[G_ATK]=2;p[G_REL]=630;p[G_FILTER]=3;p[G_CUT]=1950;p[G_RES]=.62f;break;
 case Melt: p[MODE]=1;p[WARP]=-.38f;p[DETUNE]=.47f;p[ATTACK]=44;p[G_REL]=1700;p[T_FILTER]=4;break;
 case Ratchet: p[LENGTH]=.021f;p[WARP]=.82f;p[CONTOUR]=1;p[G_ATK]=1;p[G_REL]=40;p[T_SUS]=.21f;p[SYNC]=0;break;
 case Rewind: p[ATTACK]=25;p[MODE]=1;p[G_FILTER]=2;p[G_CUT]=420;p[WARP]=-.24f;break;
 case Acid: p[T_RES]=.83f;p[T_DEC]=48;p[T_SUS]=.24f;p[G_FILTER]=3;p[G_CUT]=1250;p[G_RES]=.65f;p[RELEASE]=29;break;
 case Pluck: p[ATTACK]=1;p[T_DEC]=31;p[T_SUS]=.06f;p[G_DEC]=56;p[G_SUS]=.14f;p[G_ATK]=1;p[CONTOUR]=.12f;break;
 case Orbit: p[PATTERN]=.72f;p[SPACE]=1;p[WARP]=.4f;p[G_FILTER]=4;p[JITTER]=.14f;break;
 case Chop: p[T_AMT]=0;p[G_AMT]=.36f;p[G_REL]=55;p[LENGTH]=.046f;p[MODE]=4;p[FADE]=1;break;
 case Glass: p[FREEZE]=1;p[MIX]=1;p[G_FILTER]=3;p[G_CUT]=1300;p[G_RES]=.72f;p[START]=.14f;p[G_REL]=1850;break;
 case Dust: p[MODE]=3;p[JITTER]=.66f;p[VARIATION]=.64f;p[DETUNE]=1.1f;p[G_FILTER]=2;p[G_CUT]=1200;break;
 case Bounce: p[MODE]=1;p[LENGTH]=.034f;p[WARP]=.21f;p[CONTOUR]=.15f;p[RELEASE]=81;break;
 case Bloom: p[T_DEC]=80;p[T_SUS]=.27f;p[G_ATK]=bank==2?130:40;p[G_REL]=1450;p[DETUNE]=.29f;break;
 case Funk: p[T_RES]=.67f;p[T_DEC]=55;p[T_SUS]=.32f;p[RELEASE]=22;p[G_REL]=70;p[SPACE]=.32f;break;
 case Choir: p[DETUNE]=.38f;p[SPACE]=1;p[ATTACK]=34;p[G_ATK]=38;p[G_REL]=bank==3?420:1600;p[G_FILTER]=3;p[G_CUT]=870;p[G_RES]=.58f;break;
 case Echo: p[SOURCE]=1;p[FEEDBACK]=.52f;p[SYNC]=2;p[G_ATK]=15;p[G_REL]=840;p[SPACE]=.9f;break;
 case Brake: p[WARP]=-.95f;p[G_REL]=540;p[MODE]=1;p[DETUNE]=.46f;break;
 case Press: case Drum: p[ATTACK]=1;p[T_DEC]=43;p[T_SUS]=.12f;p[RELEASE]=38;p[G_ATK]=1;p[G_REL]=55;p[SPACE]=.18f;p[SYNC]=0;break;
 case Saw: p[MODE]=1;p[DETUNE]=.34f;p[T_RES]=.58f;p[G_FILTER]=4;p[G_CUT]=940;p[CONTOUR]=.18f;break;
 case Breath: p[G_FILTER]=2;p[G_CUT]=620;p[PATTERN]=.83f;p[WARP]=.58f;p[JITTER]=.45f;p[G_ATK]=50;p[G_REL]=1130;break;
 }
 vf_fx_set(VF_DIST,s->drive);vf_fx_set(VF_CHORUS,s->chorus);
 vf_fx_set(VF_DELAY,s->delay);vf_fx_set(VF_REVERB,s->verb);
 vf_fx_set(VF_LEVEL,s->level);vf_fx_set(VF_PAN,0);vf_fx_set(VF_GLIDE,0);
}

// The demo reel contains C G Eb G C G Bb D at these offsets from C3.
// Compensating the key per slice lets the melody survive timbre changes.
static const int tuning[8]={0,7,15,19,12,7,10,2};
static const int scale[4][10]={
 {0,2,3,5,7,9,10,12,14,19},{0,1,3,6,7,8,10,12,13,18},
 {0,2,4,7,9,11,12,14,16,19},{0,2,3,5,7,8,10,12,15,19}
};
static const int changes[4][8]={
 {0,0,-5,0,3,-2,0,0},{0,0,0,1,-6,-6,0,0},
 {0,0,-5,-5,-3,-3,0,0},{0,0,-4,-4,-2,-2,-5,0}
};
static float clamp(float x,float lo,float hi){return x<lo?lo:x>hi?hi:x;}

// Expand only on confirmed load. The result is ordinary editable sequencer data.
void fp_score(unsigned id,unsigned*steps,void (*lock)(unsigned,unsigned,float)){
 if(id>=FP_COUNT)return;
 const score*s=book+id;
 unsigned bank=id/16,g=s->gesture;
 for(unsigned bar=0;bar<8;bar++){
  const char*line=(bar==1||bar==3||bar==6||bar==7)?s->answer:s->call;
  unsigned hit=0;
  for(unsigned k=0;k<16;k++){
   unsigned t=16*bar+k;
   steps[t]=0;
   // Break down in bar five, trade halves in bar seven, then a pickup.
   char c=bar==6&&k>=8?s->call[k]:line[k];
   if(bar==4&&bank!=2&&k>=8)c='.';
   if(bar==3&&k==15&&bank!=2&&c=='.')c=bank==1?'2':'7';
   if(bar==7&&k>=12){
    const char*ending=bank==2?"...0":bank==1?"3210":bank==3?"741.":"42.0";
    c=ending[k-12];
   }
   if(c=='.')continue;
   unsigned d=(unsigned)(c-'0');
   unsigned slice=(unsigned)(s->slices[(bar+hit)%8]-'0');
   int accent=!hit||!(k%4),fill=bar==7&&k>=12;
   float rise=(bar*16+k)/127.f,beat=k/15.f;
   int note=s->key+scale[bank][d]+changes[bank][bar]-tuning[slice];
   if(bar==2&&hit==1&&bank!=1)note+=12;
   if(bar==5&&bank!=2&&k%4==2)note-=12;
   lock(t,LOOP,slice*.125f);
   if(!accent)lock(t,ME_LEVEL,(k&1)?.51f:.66f);
   if(bar==4&&g!=Glass)lock(t,MIX,.14f);
   if(fill)lock(t,G_REL,k==15?780:64);
   switch(g){
   case Bell:
    lock(t,G_CUT,650+235*d+85*bar);lock(t,PITCH,k&1?7:s->pitch);
    if(!accent)lock(t,REVERSE,1);
    break;
   case Melt:
    lock(t,WARP,.65f-1.55f*rise);lock(t,DETUNE,.04f+beat*.94f);
    lock(t,START,.1f+.28f*rise);if(bar==5)lock(t,SPEED,.25f);
    break;
   case Ratchet:
    lock(t,LENGTH,.011f+.003f*(d%5));lock(t,SIZE,10+4*(k%4));
    lock(t,WARP,(k&1)?-.9f:.88f);if(hit%3==2)lock(t,MODE,1);
    break;
   case Rewind:
    lock(t,REVERSE,(bar+hit)%2);lock(t,START,.12f+.52f*beat);
    lock(t,ATTACK,accent?2:48);if(k>10)lock(t,PITCH,12);
    break;
   case Acid:
    lock(t,T_CUT,380+rise*1900+(accent?1300:0)+d*125);
    lock(t,T_RES,.54f+.37f*beat);lock(t,T_DEC,accent?110:32);
    if(k%4==3){lock(t,MIX,.65f);lock(t,REVERSE,1);}
    break;
   case Pluck:
    lock(t,SIZE,17+5*d);lock(t,G_REL,accent?520:49);
    lock(t,PITCH,hit%3==1?-12:s->pitch);lock(t,T_CUT,950+530*d);
    break;
   case Orbit:
    lock(t,PATTERN,beat);lock(t,WARP,(bar%2?1:-1)*(.12f+.8f*beat));
    lock(t,SPACE,accent?.12f:1);if(hit%3==2)lock(t,REVERSE,1);
    break;
   case Chop:
    lock(t,LENGTH,.014f+.013f*(k%4));lock(t,REVERSE,k&1);
    lock(t,T_AMT,accent?0:1);lock(t,MIX,k%3?.33f:.92f);
    break;
   case Glass:
    lock(t,START,.04f+.23f*beat);lock(t,G_CUT,610+rise*2250);
    lock(t,PITCH,hit&1?7:s->pitch);lock(t,SPRAY,.014f+.14f*rise);
    break;
   case Dust:
    lock(t,JITTER,.1f+.75f*beat);lock(t,SPRAY,.15f+.75f*rise);
    lock(t,G_CUT,300+420*d);if(!accent)lock(t,ME_PROB,84);
    break;
   case Bounce:
    lock(t,LENGTH,.012f+.008f*(d%6));lock(t,SPEED,s->speed*(k&1?.5f:1));
    lock(t,PITCH,d>4?12:-5);if(bar==3)lock(t,SYNC,3);
    break;
   case Bloom:
    lock(t,G_ATK,8+64*beat);lock(t,G_REL,620+1250*rise);
    lock(t,MIX,.25f+.7f*rise);lock(t,PITCH,bar==5?19:s->pitch);
    break;
   case Funk:
    lock(t,T_CUT,accent?2850:510+180*d);lock(t,T_DEC,k&1?24:96);
    lock(t,T_SUS,accent?.62f:.09f);if(k%4==3)lock(t,SPEED,1.5f);
    break;
   case Choir:
    lock(t,G_CUT,520+105*d+340*rise);lock(t,PITCH,hit&1?12:7);
    lock(t,DETUNE,.11f+.36f*beat);if(bar==6)lock(t,FREEZE,1);
    break;
   case Echo:
    lock(t,FEEDBACK,.28f+.54f*rise);lock(t,SYNC,k&1?3:2);
    lock(t,G_REL,accent?1040:380);if(hit%3==2)lock(t,PITCH,-12);
    break;
   case Brake:
    lock(t,SPEED,s->speed*(1.25f-beat));lock(t,REVERSE,bar==3||fill);
    lock(t,WARP,.22f-1.2f*beat);lock(t,SIZE,60+350*beat);
    break;
   case Press: case Drum:
    // 0 = body, 1 = sheet metal, 2 = spray hat, 3 = tom.
    note=s->key-tuning[slice]+(d==1?18:d==2?31:d==3?7:0);
    lock(t,MIX,d==0?.09f:d==2?.94f:.56f);
    lock(t,T_CUT,d?3500:480);lock(t,G_FILTER,d==2?2:3);
    lock(t,G_CUT,d==2?4200:d==1?1840:360);
    lock(t,PITCH,d==0?-12:d==2?24:6);
    lock(t,SPRAY,d==2?.82f:.04f);lock(t,SIZE,d==2?22:65);
    lock(t,G_REL,d==1?210:d==2&&k%4==2?105:25);
    if(g==Press&&d==1)lock(t,WARP,-.93f);
    break;
   case Saw:
    lock(t,T_CUT,550+4200*rise+150*d);lock(t,DETUNE,.13f+beat*.52f);
    lock(t,PITCH,accent?12:7);if(bar==3)lock(t,MODE,4);
    break;
   case Breath:
    lock(t,G_CUT,210+beat*2100);lock(t,SPRAY,.28f+rise*.67f);
    lock(t,G_ATK,accent?15:80);lock(t,REVERSE,hit%2);
    break;
   }
   steps[t]=(unsigned)clamp((float)note,0,127)+1;
   hit++;
  }
 }
}
