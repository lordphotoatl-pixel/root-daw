#include "mda.h"
namespace mda_ThruZero
{
#include "src/mdaThruZero.cpp"
}
AudioEffectX* makeMdaThruZero()    { return new mda_ThruZero::mdaThruZero (nullptr); }
