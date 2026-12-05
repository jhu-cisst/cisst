// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2009
//
// Copyright (c) 2006-2009 Johns Hopkins University

#include <cisstStereoVision.h>


int main(void)
{
    svlWebPublisher publisher(8080, true);

    svlWebXMLObject object("note", true, true);
    object.AddNode("from", "Balazs");
    object.AddNode("to", "Anton");
    object.AddNode("heading", "Reminder");
    object.AddNode("body", "Don't forget about this weekend!");
    object.AddNode("ruler", "0");
    publisher.AddObject(&object);

    if (publisher.Start() == 0) {
        std::cout << "+ Server running; press any key to quit..." << std::endl;
        cmnGetChar();
        
        std::cout << "+ Stopping server..." << std::endl;
        publisher.Stop();
    }
    else {
        std::cout << "! There was an error while starting server." << std::endl;
    }

    std::cout << "+ Quit" << std::endl;

    return 0;
}

