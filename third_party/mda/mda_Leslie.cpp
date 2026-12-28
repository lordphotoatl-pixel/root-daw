#include "mda.h"
namespace mda_Leslie
{
#include "src/mdaLeslie.cpp"
}
AudioEffectX* makeMdaLeslie()    { return new mda_Leslie::mdaLeslie (nullptr); }
