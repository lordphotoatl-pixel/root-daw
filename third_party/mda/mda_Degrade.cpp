#include "mda.h"
namespace mda_Degrade
{
#include "src/mdaDegrade.cpp"
}
AudioEffectX* makeMdaDegrade()    { return new mda_Degrade::mdaDegrade (nullptr); }
