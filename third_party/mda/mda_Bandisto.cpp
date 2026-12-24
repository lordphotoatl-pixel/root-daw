#include "mda.h"
namespace mda_Bandisto
{
#include "src/mdaBandisto.cpp"
}
AudioEffectX* makeMdaBandisto()    { return new mda_Bandisto::mdaBandisto (nullptr); }
