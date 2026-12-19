/* SPDX-License-Identifier: GPL-3.0-only */
#ifndef TAPEDECK_PRESETS_H
#define TAPEDECK_PRESETS_H
#include "engine.h"
#define FP_COUNT 64
extern const char*const fp_names[FP_COUNT];
void fp_load(fe_engine*,unsigned);
/* Factory sequences use MIDI note + 1. */
void fp_score(unsigned,unsigned*,void (*)(unsigned,unsigned,float));
unsigned fp_tempo(unsigned);
#endif
