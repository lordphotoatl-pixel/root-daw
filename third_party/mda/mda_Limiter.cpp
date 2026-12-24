#include "mda.h"
namespace mda_Limiter
{
#include "src/mdaLimiter.cpp"
}
AudioEffectX* makeMdaLimiter()    { return new mda_Limiter::mdaLimiter (nullptr); }
