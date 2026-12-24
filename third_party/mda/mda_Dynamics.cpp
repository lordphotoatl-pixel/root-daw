#include "mda.h"
namespace mda_Dynamics
{
#include "src/mdaDynamics.cpp"
}
AudioEffectX* makeMdaDynamics()    { return new mda_Dynamics::mdaDynamics (nullptr); }
