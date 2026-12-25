#include "mda.h"
namespace mda_TalkBox
{
#include "src/mdaTalkBox.cpp"
}
AudioEffectX* makeMdaTalkBox()    { return new mda_TalkBox::mdaTalkBox (nullptr); }
