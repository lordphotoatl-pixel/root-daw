#include "mda.h"
namespace mda_Piano
{
#include "src/mdaPiano.cpp"
}
AudioEffectX* makeMdaPiano()    { return new mda_Piano::mdaPiano (nullptr); }
