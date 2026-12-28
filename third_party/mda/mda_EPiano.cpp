#include "mda.h"
namespace mda_EPiano
{
#include "src/mdaEPiano.cpp"
}
AudioEffectX* makeMdaEPiano()    { return new mda_EPiano::mdaEPiano (nullptr); }
