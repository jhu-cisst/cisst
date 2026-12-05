// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2009-04-01
//
// Copyright (c) 2009-2014 Johns Hopkins University

#include <iostream>
#include <cisstCommon/cmnGetChar.h>
#include <cisstCommon/cmnKbHit.h>

int main(void) {
    //setup an environment and loop until the correct key has been hit
    std::cout << "Hit any key, this will end when you hit \"q\"" << std::endl;
    cmnGetCharEnvironment environment;
    environment.Activate();
    char character;
    do {
        character = environment.GetChar();
        std::cout << " '" << character << "' " << std::flush;
    } while (character != 'q');
    environment.DeActivate();

    // test cmnKbHit
    std::cout << std::endl
              << "Hit any key to stop the loop" << std::endl;
    size_t counter = 0;
    while (!cmnKbHit()) {
        counter++;
        if (counter == 10000) {
            std::cout << "." << std::flush;
            counter = 0;
        }
    }

    // the key pressed for kbhit should still be accessible
    character = cmnGetChar();
    std::cout << std::endl
              << "You pressed '" << character << "' to interrupt the loop" << std::endl;

    // now, use the global function for a single key
    std::cout << "Hit any key to finish" << std::endl;
    cmnGetChar(); // we don't even use the returned value


    return 0;
}
