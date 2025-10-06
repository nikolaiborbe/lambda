#include "main.hpp"
#include "config.h"
#include <chrono>
#include <iostream>
#include <ratio>
#include <thread>

/*
TODO:
- Getting a keypress is currently holding the program. I need to make it non-blocking.
*/


int main()
{
    /*
    initscr(); // Initialize ncurses
    cbreak();  // Disable line buffering
    noecho();  // Don't echo pressed keys

    printw("Press 'q' to quit\n");
    while (true) {
        int ch = getch();
        if (ch == 'q')
            break;
        printw("Key pressed: %d\n", ch);
    }
    endwin(); // Clean up
    */

    std::unique_ptr<Rider> remco = std::make_unique<Rider>(
        REMCO_KEY, "Remco Evenepoel", std::unique_ptr<TimeTracker>(new TimeTracker()));
    std::unique_ptr<Rider> pogacar = std::make_unique<Rider>(
        POGACAR_KEY, "Tadej Pogacar", std::unique_ptr<TimeTracker>(new TimeTracker()));
    std::unique_ptr<Rider> vingegaard = std::make_unique<Rider>(
        VINGEGAARD_KEY, "Jonas Vingegaard", std::unique_ptr<TimeTracker>(new TimeTracker()));

    std::vector<Rider*> riders = { remco.get(), pogacar.get(), vingegaard.get() };


    while (true) {

        Info info = {

        };

        for (Rider* rider : riders) {
            rider->tick(info);
        }
    }

    return 0;
}