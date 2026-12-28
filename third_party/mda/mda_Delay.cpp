#include "mda.h"
namespace mda_Delay
{
#include "src/mdaDelay.cpp"
}
AudioEffectX* makeMdaDelay()    { return new mda_Delay::mdaDelay (nullptr); }
