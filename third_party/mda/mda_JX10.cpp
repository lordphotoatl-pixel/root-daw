#include "mda.h"
namespace mda_JX10
{
#include "src/mdaJX10.cpp"
}
AudioEffectX* makeMdaJX10()    { return new mda_JX10::mdaJX10 (nullptr); }
