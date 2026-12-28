#include "mda.h"
namespace mda_RingMod
{
#include "src/mdaRingMod.cpp"
}
AudioEffectX* makeMdaRingMod()    { return new mda_RingMod::mdaRingMod (nullptr); }
