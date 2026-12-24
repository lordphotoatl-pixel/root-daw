#include "mda.h"
namespace mda_Detune
{
#include "src/mdaDetune.cpp"
}
AudioEffectX* makeMdaDetune()    { return new mda_Detune::mdaDetune (nullptr); }
