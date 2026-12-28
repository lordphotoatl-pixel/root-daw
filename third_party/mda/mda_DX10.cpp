#include "mda.h"
namespace mda_DX10
{
#include "src/mdaDX10.cpp"
}
AudioEffectX* makeMdaDX10()    { return new mda_DX10::mdaDX10 (nullptr); }
