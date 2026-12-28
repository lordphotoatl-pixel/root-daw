#include "mda.h"
namespace mda_Loudness
{
#include "src/mdaLoudness.cpp"
}
AudioEffectX* makeMdaLoudness()    { return new mda_Loudness::mdaLoudness (nullptr); }
