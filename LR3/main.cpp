#include <exception>
#include <iostream>
#include "game_launcher.h"

int main()
{
    try
    {
        GameLauncher launcher;
        launcher.Launch();
    }
    catch (const std::exception &e)
    {
        std::cerr << "Critical error occurred: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
