#include "mda.h"
namespace mda_Stereo
{
#include "src/mdaStereo.cpp"
}
AudioEffectX* makeMdaStereo()    { return new mda_Stereo::mdaStereo (nullptr); }
