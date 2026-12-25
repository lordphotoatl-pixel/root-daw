#include "mda.h"
namespace mda_MultiBand
{
#include "src/mdaMultiBand.cpp"
}
AudioEffectX* makeMdaMultiBand()    { return new mda_MultiBand::mdaMultiBand (nullptr); }
