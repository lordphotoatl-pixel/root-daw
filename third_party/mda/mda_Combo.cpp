#include "mda.h"
namespace mda_Combo
{
#include "src/mdaCombo.cpp"
}
AudioEffectX* makeMdaCombo()    { return new mda_Combo::mdaCombo (nullptr); }
