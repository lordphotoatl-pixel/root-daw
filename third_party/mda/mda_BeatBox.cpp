#include "mda.h"
namespace mda_BeatBox
{
#include "src/mdaBeatBox.cpp"
}
AudioEffectX* makeMdaBeatBox()    { return new mda_BeatBox::mdaBeatBox (nullptr); }
