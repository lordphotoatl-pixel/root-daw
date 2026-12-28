#include "mda.h"
namespace mda_Shepard
{
#include "src/mdaShepard.cpp"
}
AudioEffectX* makeMdaShepard()    { return new mda_Shepard::mdaShepard (nullptr); }
