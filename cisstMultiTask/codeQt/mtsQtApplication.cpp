// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Peter Kazanzides
// Created on: 2012-06-26
//
// Copyright (c) 2012 Johns Hopkins University

#include <cisstMultiTask/mtsQtApplication.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>
#include <cisstOSAbstraction/osaSleep.h>
#include <cisstCommon/cmnDataFunctionsVector.h>
#include <cisstCommon/cmnQt.h>

#include <QApplication>
#include <QBasicTimer>

CMN_IMPLEMENT_SERVICES(mtsQtApplicationConstructorArg)
CMN_IMPLEMENT_SERVICES_DERIVED_ONEARG(mtsQtApplication, mtsTaskContinuous, mtsQtApplicationConstructorArg)

mtsQtApplicationConstructorArg::mtsQtApplicationConstructorArg() : mtsGenericObject(),
                                                                   Name("QtApplication")
{
    Args.push_back("Arg0");
}

mtsQtApplicationConstructorArg::mtsQtApplicationConstructorArg(const std::string &name, int argc, char **argv) :
    mtsGenericObject(),
    Name(name)
{
    for (int i = 0; i < argc; i++)
        Args.push_back(argv[i]);
}

mtsQtApplicationConstructorArg::mtsQtApplicationConstructorArg(const mtsQtApplicationConstructorArg &other) :
    mtsGenericObject(),
    Name(other.Name),
    Args(other.Args)
{
}

mtsQtApplicationConstructorArg::~mtsQtApplicationConstructorArg()
{
}

void mtsQtApplicationConstructorArg::GetArgv(char ***argvp) const
{
    *argvp = new char *[Args.size()];
    for (size_t i = 0; i < Args.size(); i++) {
        size_t len = Args[i].length();
        (*argvp)[i] = new char[len+1];
        Args[i].copy((*argvp)[i], len);
        (*argvp)[i][len] = 0;  // null terminate
    }
}

void mtsQtApplicationConstructorArg::SerializeBinary(std::ostream & outputStream) const
{
    mtsGenericObject::SerializeBinary(outputStream);
    cmnData<std::string>::SerializeBinary(Name, outputStream);
    cmnData<decltype(Args)>::SerializeBinary(Args, outputStream);
}

void mtsQtApplicationConstructorArg::DeSerializeBinary(std::istream & inputStream, const cmnDataFormat & localFormat, const cmnDataFormat & remoteFormat)
{
    mtsGenericObject::DeSerializeBinary(inputStream, localFormat, remoteFormat);
    cmnData<std::string>::DeSerializeBinary(Name, inputStream, localFormat, remoteFormat);
    cmnData<decltype(Args)>::DeSerializeBinary(Args, inputStream, localFormat, remoteFormat);
}

std::string mtsQtApplicationConstructorArg::HumanReadable(void) const
{
    std::ostringstream outputStream;
    outputStream << "Name: " << Name
                 << ", Args:";
    for (size_t i = 0; i < Args.size(); i++)
        outputStream << " " << Args[i];
    return outputStream.str();
}

// Only streams out the argument size
void mtsQtApplicationConstructorArg::SerializeText(std::ostream & output, char delimiter) const
{
    mtsGenericObject::SerializeText(output, delimiter);
    cmnDataSerializeTextFields(output, delimiter, Name, Args);
}

std::string mtsQtApplicationConstructorArg::SerializeDescription(char delimiter, const std::string & prefix) const
{
    const std::string name = prefix.empty() ? "" : prefix + ".";
    return mtsGenericObject::SerializeDescription(delimiter, prefix)
        + delimiter + name + "Name"
        + delimiter + cmnData<decltype(Args)>::SerializeDescription(Args, delimiter, name + "Args");
}

void mtsQtApplicationConstructorArg::DeSerializeText(std::istream & input, char delimiter)
{
    mtsGenericObject::DeSerializeText(input, delimiter);
    cmnDataDeSerializeTextFields(input, delimiter, Name, Args);
}

class BasicTimerHandler : public QObject {
// Qt strongly recommends putting Q_OBJECT here
protected:
    mtsQtApplication * QtApp;
    void timerEvent(QTimerEvent * CMN_UNUSED(event)) {
        if (QtApp) {
            QtApp->Process();
        }
    }
public:
    BasicTimerHandler(mtsQtApplication * qa):
        QObject(0),
        QtApp(qa)
    {
        setObjectName("BasicTimerHandler");
    }
    ~BasicTimerHandler() {}
};

mtsQtApplication::mtsQtApplication(const std::string &name, int &argc, char **argv):
    mtsTaskContinuous(name, 16, false),
    ArgcCopy(0),
    ArgvCopy(0)
{
    QtApp = new QApplication(argc, argv);
    cmnQt::EnableFontZoom();
    Timer = new QBasicTimer;
    TimerHandler = new BasicTimerHandler(this);
}

mtsQtApplication::mtsQtApplication(const mtsQtApplicationConstructorArg &arg):
    mtsTaskContinuous(arg.GetName(), 16, false)
{
    CMN_LOG_CLASS_RUN_VERBOSE << "mtsQtApplication: " << arg << std::endl;
    ArgcCopy = arg.GetArgc();
    arg.GetArgv(&ArgvCopy);
    QtApp = new QApplication(ArgcCopy, ArgvCopy);
    cmnQt::EnableFontZoom();
    Timer = new QBasicTimer;
    TimerHandler = new BasicTimerHandler(this);
}

mtsQtApplication::~mtsQtApplication()
{
    delete QtApp;
    delete Timer;
    delete TimerHandler;
    if (ArgvCopy) {
        for (int i = 0; i < ArgcCopy; i++) {
            delete [] ArgvCopy[i];
        }
        delete [] ArgvCopy;
    }
}

void mtsQtApplication::Startup(void)
{
    Timer->start(50, TimerHandler);  // Start 50 milliseconds second timer
}

void mtsQtApplication::Run(void)
{
    using namespace std::chrono_literals;

    QtApp->exec();
    osaSleep(1s);
    Timer->stop();
    Kill();
}

void mtsQtApplication::Process(void)
{
    if (InterfaceProvidedToManager) {
        InterfaceProvidedToManager->ProcessMailBoxes();
    }
    ProcessQueuedCommands();
}
