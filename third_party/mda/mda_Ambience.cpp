#include "mda.h"
namespace mda_Ambience
{
#include "src/mdaAmbience.cpp"
}
AudioEffectX* makeMdaAmbience()    { return new mda_Ambience::mdaAmbience (nullptr); }
