// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Martin Kelly
// Created on: 2010-09-27
//
// Copyright (c) 2010-2018 Johns Hopkins University

/* This is a simple echo program used for osaPipeExecTest */

#include <stdio.h>

int main(int argc, char ** argv) {
    char c;
    /* Line-buffered I/O can interfere with the pipe, so disable it */
    setvbuf(stdout, 0, _IONBF, 0);
    setvbuf(stdin, 0, _IONBF, 0);

    if (argc > 1) {
        for (int i = 1; i < argc; i++) {
            printf("%s;", argv[i]);
        }
        putchar('\0');
        fflush(stdout);
    }

    while ((c = getchar()) != EOF) {
        if (c == '0') break;   // '0' means exit
        putchar(c);
        fflush(stdout);
    }
}
