#include "mda.h"
namespace mda_Overdrive
{
#include "src/mdaOverdrive.cpp"
}
AudioEffectX* makeMdaOverdrive()    { return new mda_Overdrive::mdaOverdrive (nullptr); }
