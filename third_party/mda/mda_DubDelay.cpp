#include "mda.h"
namespace mda_DubDelay
{
#include "src/mdaDubDelay.cpp"
}
AudioEffectX* makeMdaDubDelay()    { return new mda_DubDelay::mdaDubDelay (nullptr); }
