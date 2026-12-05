// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet
// Created on: 2013-04-01
//
// Copyright (c) 2013-2014 Johns Hopkins University

#include <QApplication>
#include <QVBoxLayout>

#include "ExampleClass.h"

int main(int argc, char **argv)
{
    QApplication application(argc, argv);
    ExampleClass * exampleClass = new ExampleClass();
    application.exec();
    delete exampleClass;
}
