#include "mda.h"
namespace mda_Tracker
{
#include "src/mdaTracker.cpp"
}
AudioEffectX* makeMdaTracker()    { return new mda_Tracker::mdaTracker (nullptr); }
