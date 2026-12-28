#include "mda.h"
namespace mda_DeEss
{
#include "src/mdaDeEss.cpp"
}
AudioEffectX* makeMdaDeEss()    { return new mda_DeEss::mdaDeEss (nullptr); }
