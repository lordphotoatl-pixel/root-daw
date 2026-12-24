#include "mda.h"
namespace mda_Vocoder
{
#include "src/mdaVocoder.cpp"
}
AudioEffectX* makeMdaVocoder()    { return new mda_Vocoder::mdaVocoder (nullptr); }
