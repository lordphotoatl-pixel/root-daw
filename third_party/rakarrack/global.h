// What Rakarrack's effects need from the rest of it. Written for Root, in place of its global.h.
#pragma once

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "src/constants.h"

#define DATADIR ""

extern thread_local unsigned int SAMPLE_RATE;
extern thread_local float fSAMPLE_RATE, cSAMPLE_RATE;
constexpr int PERIOD = 32;
constexpr float fPERIOD = 32.0f;
constexpr int Wave_res_amount = 1, Wave_up_q = 0, Wave_down_q = 0;
extern int error_num, pdata[50];

class FPreset
{
public:
    void ReadPreset (int, int) {}
};
