// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Min Yang Jung, Anton Deguet
// Created on: 2009-03-20
//
// Copyright (c) 2009-2025 Johns Hopkins University

#include <cisstMultiTask/mtsCollectorBase.h>

#include <chrono>
#include <filesystem>

#include <cisstCommon/cmnSearchPath.h>
#include <cisstMultiTask/mtsInterfaceProvided.h>

using namespace std::chrono_literals;

//-------------------------------------------------------
// Constructor, Destructor, and Initializer
//-------------------------------------------------------
mtsCollectorBase::mtsCollectorBase(const std::string & collectorName,
                                   const CollectorFileFormat fileFormat)
    :
    mtsTaskFromSignal(collectorName),
    FileFormat(fileFormat),
    ConnectedFlag(false),
    TimeIntervalForProgressEvent(std::chrono::duration_cast<std::chrono::steady_clock::duration>(1.0ms)),
    OutputStream(0),
    OutputFile(0),
    OutputHeaderStream(0),
    OutputHeaderFile(0),
    FloatingNotation(COLLECTOR_FILE_FLOATING_NOTATION_NONE),
    Precision(10),
    Width(4),
    FillCharacter(' '),
    FileOpened(false),
    Serializer(0)
{
    // set working directory
    WorkingDirectoryMember = std::filesystem::current_path();

    // add the control interface
    SetupControlInterface();

    mTags.clear();
    AddTag("System");

    Init();
}


mtsCollectorBase::~mtsCollectorBase()
{
    this->Logger()->info("destructor: collector {} ends.", GetName());
}


void mtsCollectorBase::SetupControlInterface(void)
{
    // add a control interface to start and stop the data collection
    ControlInterface = AddInterfaceProvided("Control");
    if (ControlInterface) {
        // commands controlling the output
        ControlInterface->AddCommandVoid(&mtsCollectorBase::SetOutputToDefaultCommand, this,
                                         "SetOutputToDefault");
        ControlInterface->AddCommandWrite(&mtsCollectorBase::SetWorkingDirectoryCommand, this,
                                          "SetWorkingDirectory");
        ControlInterface->AddCommandRead(&mtsCollectorBase::GetWorkingDirectory, this,
                                         "GetWorkingDirectory");
        // start/stop commands
        ControlInterface->AddCommandWrite(&mtsCollectorBase::StartCollectionCommand, this,
                                          "StartCollection");
        ControlInterface->AddCommandWrite(&mtsCollectorBase::StopCollectionCommand, this,
                                          "StopCollection");
        // events
        ControlInterface->AddEventWrite(CollectionStartedEventTrigger,
                                        "CollectionStarted", false);
        ControlInterface->AddEventWrite(ProgressEventTrigger,
                                        "Progress", size_t(0));
    }
}


void mtsCollectorBase::SetOutput(const std::filesystem::path& fileName,
                                 const CollectorFileFormat fileFormat)
{
    this->Logger()->debug("SetOutput: file \"{}\" using file format \"{}\"",
                          fileName, static_cast<int>(fileFormat));
    // test if there was a file opened before
    if (this->OutputFile) {
        this->Logger()->info("SetOutput: closing file \"{}\"", this->OutputFileName);
        this->OutputFile->close();
    }
    if (this->OutputHeaderFile) {
        this->Logger()->info("SetOutput: closing file \"{}\"", this->OutputFileName);
        this->OutputHeaderFile->close();
    }
    // create the output file
    this->OutputFile = new std::ofstream;
    this->OutputHeaderFile = new std::ofstream;
    // uses the oftream as our ostream
    this->OutputHeaderStream = this->OutputHeaderFile;
    this->OutputStream = this->OutputFile;

    this->FileFormat = fileFormat;
    this->SetDelimiter();
    this->OutputFileName = fileName;
    this->FirstRunningFlag = true;
    this->SampleCounter = 0;
    this->SampleCounterForEvent = 0;

    // currently doesn't store fullpath if not using the default naming.
    OutputHeaderFileName = fileName;
    OutputHeaderFileName.replace_extension(".desc");
    if (!fileName.has_extension()) {
        std::string ext;
        switch (fileFormat) {
        case COLLECTOR_FILE_FORMAT_CSV:
            ext = ".csv";
            break;
        case COLLECTOR_FILE_FORMAT_PLAIN_TEXT:
            ext = ".txt";
            break;
        default:
            ext = ".cdat";
            break;
        }
        this->OutputFileName.replace_extension(ext);
    }

    // initialize serializer
    if (FileFormat == COLLECTOR_FILE_FORMAT_BINARY) {
        // we need to create a serializer for each new file to
        // serialize the type info
        if (this->Serializer) {
            delete this->Serializer;
        }
        Serializer = new cmnSerializer(StringStreamBufferForSerialization);
    }

    // set an appropriate delimiter according to the log file format.
    switch (FileFormat) {
    case COLLECTOR_FILE_FORMAT_CSV:
        Delimiter = ',';
        break;

    case COLLECTOR_FILE_FORMAT_PLAIN_TEXT:
    case COLLECTOR_FILE_FORMAT_BINARY:
    default:
        Delimiter = ' ';
        break;
    }
    this->FileOpened = false;
}

void mtsCollectorBase::CloseOutput(void)
{
    if (this->FileOpened) {
        this->Logger()->info("CloseOutput: closing file \"{}\"", this->OutputFileName);
        this->OutputFile->close();
        this->OutputHeaderFile->close();
        this->FileOpened = false;
    }
    else {
        this->Logger()->error("CloseOutput: file not open for \"{}\"", this->GetName());
    }
}

void mtsCollectorBase::OpenFileIfNeeded(void)
{
    if (this->FileOpened || (this->OutputFile == 0)) {
        return;
    }
    // open the output file and update the internal stream pointer
    switch (FileFormat) {
    case COLLECTOR_FILE_FORMAT_CSV:
    case COLLECTOR_FILE_FORMAT_PLAIN_TEXT:
        this->Logger()->info("SetOutput: opening file \"{}\" in text/truncated mode", this->OutputFileName);
        this->OutputFile->open(this->OutputFileName.c_str(), std::ios::trunc);
        // set parameters for the output stream!
        this->SetOutputStreamParams();
        this->OutputHeaderFile->open(this->OutputHeaderFileName.c_str(), std::ios::trunc);
        this->FileOpened = true;
        break;
        // havnt changed the trunc /app option in the case below!!
    case COLLECTOR_FILE_FORMAT_BINARY:
        this->Logger()->info("SetOutput: opening file \"{}\" in binary/truncated mode", this->OutputFileName);
        this->OutputFile->open(this->OutputFileName.c_str(), std::ios::binary | std::ios::trunc);
        this->OutputHeaderFile->open(this->OutputHeaderFileName.c_str(), std::ios::trunc);
        this->FileOpened = true;
        break;
    default:
        this->Logger()->error("SetOutput: unexpected file format.");
        break;
    }

    if (!this->OutputStream->good()) {
        this->Logger()->error("SetOutput: output stream is no good");
    }
}


void mtsCollectorBase::SetOutputToDefault(const CollectorFileFormat fileFormat)
{
    this->Logger()->debug("SetOutputDefault: using file format \"{}\"", static_cast<int>(fileFormat));
    std::string suffix;

    if (fileFormat == COLLECTOR_FILE_FORMAT_PLAIN_TEXT) {
        suffix = "txt";
    } else if (fileFormat == COLLECTOR_FILE_FORMAT_CSV) {
        suffix = "csv";
    } else {
        suffix = "cdat"; // for cisst dat
    }

    std::filesystem::path file_name = WorkingDirectoryMember / (GetDefaultOutputName() + "." + suffix);
    // add header file name
    OutputHeaderFileName = file_name.replace_extension(".desc");
    SetOutput(file_name, fileFormat);
}


void mtsCollectorBase::SetOutputToDefault(void)
{
    CollectorFileFormat fileFormat;
    // if the format has never been defined use CSV as default
    if (this->FileFormat == COLLECTOR_FILE_FORMAT_UNDEFINED) {
        fileFormat = COLLECTOR_FILE_FORMAT_CSV;
    } else {
        // use whatever format was used before
        fileFormat = this->FileFormat;
    }
    this->SetOutputToDefault(fileFormat);
}


void mtsCollectorBase::SetOutput(std::ostream & outputStream, const CollectorFileFormat fileFormat)
{
    this->Logger()->debug("SetOutput: using user provided output stream with file format \"{}\"",
                          static_cast<int>(fileFormat));
    // test if there was a file opened before
    if (this->OutputFile) {
        this->Logger()->info("SetOutput: closing file \"{}\"", this->OutputFileName);
        this->OutputFile->close();
    }

    // use whatever format was used before
    this->FileFormat = fileFormat;
    this->SetDelimiter();
    this->Precision = outputStream.precision();
    this->FillCharacter = outputStream.fill();
    this->FirstRunningFlag = true;
    this->SampleCounter = 0;
    this->SampleCounterForEvent = 0;

    // we are not using our own file
    this->OutputFile = 0;
    this->OutputFileName = std::string("using a stream");
    this->OutputStream = &outputStream;
}


void mtsCollectorBase::SetOutput(std::ostream & outputStream)
{
    CollectorFileFormat fileFormat;
    // if the format has never been defined use CSV as default
    if (this->FileFormat == COLLECTOR_FILE_FORMAT_UNDEFINED) {
        fileFormat = COLLECTOR_FILE_FORMAT_CSV;
    } else {
        // use whatever format was used before
        fileFormat = this->FileFormat;
    }
    this->SetOutput(outputStream, fileFormat);
}


void mtsCollectorBase::SetDelimiter(void)
{
    if (this->FileFormat == COLLECTOR_FILE_FORMAT_PLAIN_TEXT) {
        this->Delimiter = ' ';
    } else if (this->FileFormat == COLLECTOR_FILE_FORMAT_CSV) {
        this->Delimiter = ',';
    } else {
        this->Delimiter = ' ';
    }
}


void mtsCollectorBase::SetWorkingDirectory(const std::filesystem::path& directory)
{
    WorkingDirectoryMember = directory;
}


void mtsCollectorBase::GetWorkingDirectory(std::filesystem::path& placeHolder) const
{
    placeHolder = WorkingDirectoryMember;
}

void mtsCollectorBase::SetOutputStreamParams(void)
{
    // set floating point notation
    switch (this->FloatingNotation) {
    case COLLECTOR_FILE_FLOATING_NOTATION_NONE:
        this->OutputStream->unsetf(std::ios::floatfield);
        break;
    case COLLECTOR_FILE_FLOATING_NOTATION_FIXED:
        this->OutputStream->setf(std::ios::fixed, std::ios::floatfield);
        break;
    case COLLECTOR_FILE_FLOATING_NOTATION_SCIENTIFIC:
        this->OutputStream->setf(std::ios::scientific, std::ios::floatfield);
        break;
    }

    // set width
    this->OutputStream->width(this->Width);

    // set precision
    this->OutputStream->precision(this->Precision);

    // set fill character
    this->OutputStream->fill(this->FillCharacter);
}

void mtsCollectorBase::SetOutputStreamFloatingNotation(CollectorFileFloatingNotation floatingNotation)
{
    this->FloatingNotation = floatingNotation;
    if (this->Status == COLLECTOR_COLLECTING) {
        this->Logger()->warn("SetOutputStreamFloatingNotation: floating notation modified while collecting, the setting will only be applied to future files");
    }
    else {
        this->Logger()->info("SetOutputStreamFloatingNotation: floating notation set to {}",
                             static_cast<int>(this->FloatingNotation));
    }
}

void mtsCollectorBase::SetOutputStreamPrecision(int precision)
{
    this->Precision = precision;
    if (this->Status == COLLECTOR_COLLECTING) {
        this->Logger()->warn("SetOutputStreamPrecision: precision modified while collecting, the setting will only be applied to future files");
    }
    else {
        this->Logger()->info("SetOutputStreamPrecision: precision set to {}", this->Precision);
    }
}

void mtsCollectorBase::SetOutputStreamWidth(int width)
{
    this->Width = width;
    if (this->Status == COLLECTOR_COLLECTING) {
        this->Logger()->warn("SetOutputStreamWidth: width modified while collecting, the setting will only be applied to future files");
    }
    else {
        this->Logger()->info("SetOutputStreamWidth: width set to {}", this->Width);
    }
}

void mtsCollectorBase::SetOutputStreamFill(char fillCharacter)
{
    this->FillCharacter = fillCharacter;
    if (this->Status == COLLECTOR_COLLECTING) {
        this->Logger()->warn("SetOutputStreamFill: fill character modified while collecting, the setting will only be applied to future files");
    }
    else {
        this->Logger()->info("SetOutputStreamFill: fill character set to {}", fillCharacter);
    }
}

void mtsCollectorBase::Init(void)
{
    Status = COLLECTOR_STOP;
    ClearComponentMap();
}


void mtsCollectorBase::Cleanup(void)
{
    ClearComponentMap();
}


//-------------------------------------------------------
// Miscellaneous Functions
//-------------------------------------------------------
void mtsCollectorBase::ClearComponentMap(void)
{
    if (!ComponentMap.empty()) {
        ComponentMapType::iterator itr = ComponentMap.begin();
        SignalMapType::iterator _itr;
        for (; itr != ComponentMap.end(); ++itr) {
            itr->second->clear();
            delete itr->second;
        }
        ComponentMap.clear();
    }
}
