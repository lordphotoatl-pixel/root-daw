#include "mda.h"
namespace mda_RezFilter
{
#include "src/mdaRezFilter.cpp"
}
AudioEffectX* makeMdaRezFilter()    { return new mda_RezFilter::mdaRezFilter (nullptr); }
