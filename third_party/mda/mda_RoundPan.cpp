#include "mda.h"
namespace mda_RoundPan
{
#include "src/mdaRoundPan.cpp"
}
AudioEffectX* makeMdaRoundPan()    { return new mda_RoundPan::mdaRoundPan (nullptr); }
