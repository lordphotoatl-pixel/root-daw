#include "mda.h"
namespace mda_SubSynth
{
#include "src/mdaSubSynth.cpp"
}
AudioEffectX* makeMdaSubSynth()    { return new mda_SubSynth::mdaSubSynth (nullptr); }
