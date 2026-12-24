#include "mda.h"
namespace mda_Transient
{
#include "src/mdaTransient.cpp"
}
AudioEffectX* makeMdaTransient()    { return new mda_Transient::mdaTransient (nullptr); }
