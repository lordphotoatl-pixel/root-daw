#include "mda.h"
namespace mda_Image
{
#include "src/mdaImage.cpp"
}
AudioEffectX* makeMdaImage()    { return new mda_Image::mdaImage (nullptr); }
