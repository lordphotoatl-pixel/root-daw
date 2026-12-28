#include "mda.h"
namespace mda_RePsycho
{
#include "src/mdaRePsycho.cpp"
}
AudioEffectX* makeMdaRePsycho()    { return new mda_RePsycho::mdaRePsycho (nullptr); }
