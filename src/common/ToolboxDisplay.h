#ifndef TOOLBOXDISPLAY_H
#define TOOLBOXDISPLAY_H

#include <string>

bool FUN_005e18a0(const std::string &file);

namespace Toolbox
{
    void DisplayPicture(const char *name, bool wait);
    void PlaySlide(const std::string &name, unsigned short duration);
}

#endif
