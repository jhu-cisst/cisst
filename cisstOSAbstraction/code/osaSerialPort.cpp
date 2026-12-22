// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Anton Deguet, Min Yang Jung
// Created on: 2004-12-10
//
// Copyright (c) 2004-2016 Johns Hopkins University

#include <cisstOSAbstraction/osaSerialPort.h>
#include <cisstOSAbstraction/osaSleep.h>

#include <algorithm>
#include <string_view>

#if (CISST_OS == CISST_WINDOWS)

#else
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <unistd.h>
#endif

/* MJUNG: For detailed information about serial/parallel devices on QNX, please refer
   to the following link:

   Connecting Character Devices,
   http://www.qnx.com/developers/docs/qnx_4.25_docs/qnx4/user_guide/chardev.html
*/



std::string osaSerialPort::SetPortNumber(unsigned int portNumber) {
    std::stringstream portName;
#if (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_LINUX_XENOMAI)
    portName << "/dev/ttyS" << (portNumber - 1);
#elif (CISST_OS == CISST_WINDOWS)
    if (portNumber < 10)
        portName << "COM" << portNumber;
    else
        portName << "\\\\.\\COM" << portNumber;
#elif (CISST_OS == CISST_QNX)
    portName << "/dev/ser" << portNumber;
#endif
    PortName = portName.str();
    cmnLog::Logger()->info("Port name set to {} based on port number {}", PortName, portNumber);
    return PortName;
}




#if (CISST_OS == CISST_WINDOWS)
bool osaSerialPort::Open(bool blocking) {
    cmnLog::Logger()->info("Start Open for port {}", PortName);
    // check that the port is not already opened
    if (IsOpenedFlag) {
        cmnLog::Logger()->error("Can not re-open an opened port {}", PortName);
        return false;
    }
    isBlocking = blocking;
    // create the port handle
    PortHandle = CreateFile(PortName.c_str(),
                            GENERIC_READ | GENERIC_WRITE,
                            0, // do not share access
                            0, // handle cannot be inherited
                            OPEN_EXISTING,
                            isBlocking?NULL:FILE_FLAG_OVERLAPPED,
                            NULL // always for serial port
                            );
    if (PortHandle == INVALID_HANDLE_VALUE) {
        cmnLog::Logger()->error("Error opening port ({})", PortName);
        return false;
    } else {
        cmnLog::Logger()->info("Correct port handle for {}", PortName);
    }

    // create the overlapped events, remember to close them
    if (!isBlocking) {
        OverlappedStructureRead.hEvent = CreateEvent(NULL, true, false, NULL);
        if (OverlappedStructureRead.hEvent == NULL) {
            cmnLog::Logger()->error("Error creating overlapped read event handle for {}", PortName);
             return false;
        } else {
            cmnLog::Logger()->info("Correct overlapped read event handle for {}", PortName);
        }
        OverlappedStructureWrite.hEvent = CreateEvent(NULL, true, false, NULL);
        if (OverlappedStructureWrite.hEvent == NULL) {
            cmnLog::Logger()->error("Error creating overlapped write event handle for {}", PortName);
            return false;
        } else {
            cmnLog::Logger()->info("Correct overlapped write event handle for {}", PortName);
        }
    }
    // configure using the current parameters (baud rate, etc.)
    IsOpenedFlag = true;
    IsOpenedFlag = Configure();
    return IsOpenedFlag;
}
#endif

#if (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_QNX) || (CISST_OS == CISST_LINUX_XENOMAI)
bool osaSerialPort::Open(bool) {
    cmnLog::Logger()->info("Start Open for port {}", this->PortName);
    // check that the port is not already opened
    if (this->IsOpenedFlag) {
        cmnLog::Logger()->error("Can not re-open an opened port {}", this->PortName);
        return false;
    }
    // create the file descriptor
    this->FileDescriptor = open(this->PortName.c_str(), O_RDWR);
    if (this->FileDescriptor < 0) {
        cmnLog::Logger()->error("Open: error opening port ({})", this->PortName);
        return false;
    } else {
        cmnLog::Logger()->info("Correct file descriptor for port {}", this->PortName);
    }
    // configure using the current parameters (baud rate, etc.)
    this->IsOpenedFlag = true;
    if (!this->Configure()) {
        close(this->FileDescriptor);
        this->IsOpenedFlag = false;
    }
    return this->IsOpenedFlag;
}
#endif





#if (CISST_OS == CISST_WINDOWS)
bool osaSerialPort::Close(void)
{
    if (IsOpenedFlag) {
        if (!isBlocking) {
            // close event to avoid leak
            if (OverlappedStructureRead.hEvent != NULL) {
                CloseHandle(OverlappedStructureRead.hEvent);
            }
            if (OverlappedStructureWrite.hEvent != NULL) {
                CloseHandle(OverlappedStructureWrite.hEvent);
            }
        }
        // close port handle
        CloseHandle(PortHandle);
        IsOpenedFlag = false;
        cmnLog::Logger()->info("Port {} successfully closed.", PortName);
    } else {
        cmnLog::Logger()->warn("Attempt to close an already closed port {}", PortName);
        return false;
    }
    return true;
}
#endif

#if (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_QNX) || (CISST_OS == CISST_LINUX_XENOMAI)
bool osaSerialPort::Close(void)
{
    if (this->IsOpenedFlag) {
        close(this->FileDescriptor);
        this->IsOpenedFlag = false;
        cmnLog::Logger()->info("Port {} successfully closed.", this->PortName);
    } else {
        cmnLog::Logger()->warn("Attempt to close an already closed port {}", this->PortName);
        return false;
    }
    return true;
}
#endif





#if (CISST_OS == CISST_WINDOWS)
bool osaSerialPort::Configure(void) {

    cmnLog::Logger()->info("Start Configure for port {}", PortName);


    // check that the port is opened
    if (!IsOpenedFlag) {
        cmnLog::Logger()->error("Configure: can not Configure a closed port {}", PortName);
        return false;
    }

    DCB portOptions = {0};
    if (!GetCommState(PortHandle, &portOptions)) {
        cmnLog::Logger()->error("Configure: unable to retrieve current settings for {}", PortName);
        return false;
    } else {
        // set baud rate
        portOptions.BaudRate = this->BaudRate;

        // set character size
        portOptions.ByteSize = this->CharacterSize;

        // set parity checking
        switch (this->ParityChecking) {
        case ParityCheckingNone:
            portOptions.fParity = false;
            break;
        case ParityCheckingOdd:
            portOptions.fParity = true;
            portOptions.Parity = ODDPARITY;
            break;
        case ParityCheckingEven:
            portOptions.fParity = true;
            portOptions.Parity = EVENPARITY;
            break;
        default:
            cmnLog::Logger()->error("Configure: invalid parity checking on port {}", this->PortName);
        }

        // set stop bit to 1 or 2
        switch (this->StopBits) {
        case StopBitsTwo:
            portOptions.StopBits = TWOSTOPBITS; // 2 stop bits
            break;
        case StopBitsOne:
            portOptions.StopBits = ONESTOPBIT; // 1 stop bit
            break;
        default:
            cmnLog::Logger()->error("Configure: invalid stop bits on port {}", this->PortName);
        }

        // try to apply these settings
        if (!SetCommState(PortHandle, &portOptions)) {
            cmnLog::Logger()->error("Configure: unable to apply current settings for {}", PortName);
            return false;
        }

        if (isBlocking) {
            // some reasonable values for non-overlapped (blocking) I/O, values in milliseconds
            // Allow 20 msec between consecutive characters
            TimeOuts.ReadIntervalTimeout = 20;
            // Read timeout = 2*NBytes + 10
            TimeOuts.ReadTotalTimeoutMultiplier = 2;
            TimeOuts.ReadTotalTimeoutConstant = 10;
            // Write timeout = 2*NBytes + 10
            TimeOuts.WriteTotalTimeoutMultiplier = 2;
            TimeOuts.WriteTotalTimeoutConstant = 10;
        }
        else {
            // set up for overlapped (non-blocking) I/O
            // Read operation returns immediately
            TimeOuts.ReadIntervalTimeout = MAXDWORD ;
            TimeOuts.ReadTotalTimeoutMultiplier = 0;
            TimeOuts.ReadTotalTimeoutConstant = 0;
            // Total timeouts not used for writes
            TimeOuts.WriteTotalTimeoutMultiplier = 0;
            TimeOuts.WriteTotalTimeoutConstant = 0;
        }
        SetCommTimeouts(PortHandle, &TimeOuts);

        // get any early notifications
        //SetCommMask(PortHandle, EV_RXCHAR);

        // set comm buffer sizes (input buffer = 2048, output buffer = 1024)
        SetupComm(PortHandle, 2048, 1024);

        // purge
        PurgeComm(PortHandle, PURGE_TXABORT | PURGE_TXCLEAR | PURGE_RXABORT | PURGE_RXCLEAR);
    }

    cmnLog::Logger()->info("End of Configure for port {}", PortName);
    return true;
}
#endif

#if (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_QNX) || (CISST_OS == CISST_LINUX_XENOMAI)
bool osaSerialPort::Configure(void) {

    cmnLog::Logger()->info("Start Configure for port {}", this->PortName);

    // check that the port is opened
    if (!this->IsOpenedFlag) {
        cmnLog::Logger()->error("Configure: can not Configure a closed port {}", this->PortName);
        return false;
    }

    // read current termio settings
    struct termios portOptions;
    tcgetattr(this->FileDescriptor, &portOptions);

    // set input and output speed
#if (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_LINUX_XENOMAI)
    cfsetspeed(&portOptions, this->BaudRate); // might be BSD only, if doesn't compile/work on Linux use CISST_DARWIN
#endif
    cfsetispeed(&portOptions, this->BaudRate);
    cfsetospeed(&portOptions, this->BaudRate);

    // set character size
    portOptions.c_cflag &= ~CSIZE;
    portOptions.c_cflag |= this->CharacterSize; // 5, 6, 7 or 8 data bits

    // set parity checking
    switch (this->ParityChecking) {
    case ParityCheckingNone:
        portOptions.c_cflag &= ~(PARENB); // disable parity
        portOptions.c_iflag &= ~(INPCK); // disable input parity check
        break;
    case ParityCheckingOdd:
        portOptions.c_cflag |= PARODD;
        portOptions.c_cflag |= PARENB;
        portOptions.c_iflag |= INPCK; // enable input parity check
        break;
    case ParityCheckingEven:
        portOptions.c_cflag |= PARENB;
        portOptions.c_cflag &= ~PARODD;
        portOptions.c_iflag |= INPCK; // enable input parity check
        break;
    default:
        cmnLog::Logger()->error("Configure: invalid parity checking on port {}", this->PortName);
    }

    // set stop bit to 1 or 2
    switch (this->StopBits) {
    case StopBitsTwo:
        portOptions.c_cflag |= CSTOPB; // 2 stop bits
        break;
    case StopBitsOne:
        portOptions.c_cflag &= ~CSTOPB; // 1 stop bit
        break;
    default:
        cmnLog::Logger()->error("Configure: invalid stop bits on port {}", this->PortName);
    }

    // set hardware flow control
    /* MJUNG: QNX doesn't recognize CRTSCTS.  Instead, setting both IHFLOW and OHFLOW has
       the same effect as CRTSCTS set.  Refer the following references for details.

       termios (terminal control structure) :
           http://www.qnx.com/developers/docs/6.3.0SP3/neutrino/lib_ref/t/termios.html
       Serial Port - hardware flow Control :
           http://www.openqnx.com/PNphpBB2-viewtopic-t1750-.html
    */
    switch (this->FlowControl) {
    case FlowControlNone:
        portOptions.c_iflag &= ~(IXOFF | IXON);
#if (CISST_OS == CISST_QNX)
        portOptions.c_cflag &= ~IHFLOW;
        portOptions.c_cflag &= ~OHFLOW;
#else
        portOptions.c_cflag &= ~CRTSCTS;
#endif
        break;
    case FlowControlHardware:
        portOptions.c_iflag &= ~(IXOFF | IXON);
#if (CISST_OS == CISST_QNX)
        portOptions.c_cflag |= IHFLOW;
        portOptions.c_cflag |= OHFLOW;
#else
        portOptions.c_cflag |= CRTSCTS;
#endif
        break;
    case FlowControlSoftware:
#if (CISST_OS == CISST_QNX)
        portOptions.c_cflag &= ~IHFLOW;
        portOptions.c_cflag &= ~OHFLOW;
#else
        portOptions.c_cflag &= ~CRTSCTS;
#endif
        portOptions.c_iflag |= (IXON | IXOFF);
        break;
    default:
        cmnLog::Logger()->error("Configure: invalid flow control on port {}", this->PortName);
    }

    // defaults we don't modify
    portOptions.c_cflag |= CLOCAL; // modem control off
    portOptions.c_cflag |= CREAD; // enable reads from port
    portOptions.c_lflag &= ~ICANON; // Turn off line by line mode
    portOptions.c_lflag &= ~ECHO; // no echo of TX characters
    portOptions.c_lflag &= ~ISIG; // no input ctrl char checking
    portOptions.c_iflag &= ~ICRNL; // do not map CR to NL on in
    portOptions.c_oflag &= ~OCRNL; // do not map CR to NL on out
    portOptions.c_oflag &= ~OPOST; // no output ctrl char checking
    portOptions.c_iflag &= ~IGNCR; // allow CR characters
    // set minimum number of characters read() returns on
    // set read delay, time = VTIME x 100 mS
    portOptions.c_cc[VMIN] = 0; // read can return with no chars
    portOptions.c_cc[VTIME] = 1; // read waits this much for chars

    // apply changes
    tcsetattr(this->FileDescriptor, TCSADRAIN, &portOptions);
    cmnLog::Logger()->info("End of Configure for port {}", this->PortName);
    return true;
}
#endif






osaSerialPort::~osaSerialPort(void)
{
    if (this->IsOpenedFlag) {
        this->Close();
    }
}






#if (CISST_OS == CISST_WINDOWS)
int osaSerialPort::Write(const char * data, int nBytes)
{
    DWORD numBytes = 0;
    bool sent = false; // by default, assume it will fail

    // check that the port is opened
    if (!IsOpenedFlag) {
        cmnLog::Logger()->error("Write: can not Write on a closed port {}", PortName);
        return 0;
    }

    if (isBlocking) {
        if (!WriteFile(PortHandle, data, nBytes, &numBytes, NULL)) {
            // an error occurred
            cmnLog::Logger()->error("Write error = {}", GetLastError());
            ClearCommError(PortHandle, NULL, NULL);
        }
        return numBytes;
    }

    // Issue write.
    if (!WriteFile(PortHandle, data, nBytes, &numBytes, &OverlappedStructureWrite)) {
        if (GetLastError() != ERROR_IO_PENDING) {
            cmnLog::Logger()->error("WriteFile failed (not delayed) for {}", PortName);
        } else {
            cmnLog::Logger()->info("Write is pending for {}", PortName);
            if (!GetOverlappedResult(PortHandle, &OverlappedStructureWrite, &numBytes, TRUE)) {
                cmnLog::Logger()->error("GetOverlappedResult failed for Write on port {}", PortName);
            } else {
                cmnLog::Logger()->info("Write operation completed successfully for {}", PortName);
                sent = true;
            }
        }
    } else {
        cmnLog::Logger()->info("Immediate write operation completed successfully for {}", PortName);
        sent = true;
    }

    return sent?numBytes:0;
}
#endif

#if (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_QNX) || (CISST_OS == CISST_LINUX_XENOMAI)
int osaSerialPort::Write(const char * data, int nBytes)
{
    // check that the port is opened
    if (!this->IsOpenedFlag) {
        cmnLog::Logger()->error("Write: can not Write on a closed port {}", this->PortName);
        return 0;
    }

    int numBytes = write(this->FileDescriptor, data, nBytes);
    cmnLog::Logger()->debug("Wrote {} ({} bytes) on port {}",
                          std::string_view(data, static_cast<size_t>(std::max(0, nBytes))),
                          nBytes, this->PortName);
    return numBytes;
}
#endif



#if (CISST_OS == CISST_WINDOWS)
int osaSerialPort::Write(const unsigned char * data, int nBytes)
{
    DWORD numBytes = 0;
    bool sent = false; // by default, assume it will fail

    // check that the port is opened
    if (!this->IsOpenedFlag) {
        cmnLog::Logger()->error("Write: can not Write on a closed port {}", this->PortName);
        return 0;
    }

    if (isBlocking) {
        if (!WriteFile(PortHandle, data, nBytes, &numBytes, NULL)) {
            // an error occurred
            cmnLog::Logger()->error("Write error = {}", GetLastError());
            ClearCommError(PortHandle, NULL, NULL);
        }
        return numBytes;
    }

    // Issue write.
    if (!WriteFile(PortHandle, data, nBytes, &numBytes, &OverlappedStructureWrite)) {
        if (GetLastError() != ERROR_IO_PENDING) {
            cmnLog::Logger()->warn("WriteFile failed (not delayed) for {}", PortName);
        } else {
            cmnLog::Logger()->info("Write is pending for {}", PortName);
            if (!GetOverlappedResult(PortHandle, &OverlappedStructureWrite, &numBytes, TRUE)) {
                cmnLog::Logger()->warn("GetOverlappedResult failed for Write on port {}", PortName);
            } else {
                cmnLog::Logger()->info("Write operation completed successfully for {}", PortName);
                sent = true;
            }
        }
    } else {
        cmnLog::Logger()->info("Immediate write operation completed successfully for {}", PortName);
        sent = true;
    }

    return sent?numBytes:0;
}
#endif

#if (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_QNX) || (CISST_OS == CISST_LINUX_XENOMAI)
int osaSerialPort::Write(const unsigned char * data, int nBytes)
{
    // check that the port is opened
    if (!this->IsOpenedFlag) {
        cmnLog::Logger()->error("Write: can not Write on a closed port {}", PortName);
        return 0;
    }

    int numBytes = write(FileDescriptor, data, nBytes);
    cmnLog::Logger()->debug("Wrote {} ({} bytes) on port {}",
                          std::string_view(reinterpret_cast<const char *>(data),
                                           static_cast<size_t>(std::max(0, nBytes))),
                          nBytes, PortName);
    return numBytes;
}
#endif






#if (CISST_OS == CISST_WINDOWS)
int osaSerialPort::Read(char * data, int nBytes)
{
    BOOL fReadStat;
    COMSTAT ComStat;
    DWORD dwErrorFlags, dwLength, dwError;

    // check that the port is opened
    if (!IsOpenedFlag) {
        cmnLog::Logger()->error("Read: can not Read from a closed port {}", PortName);
        return 0;
    }

    if (isBlocking) {
        if (!ReadFile(PortHandle, data, nBytes, &dwLength, &OverlappedStructureRead)) {
            // an error occurred
            cmnLog::Logger()->error("Read error = {}", GetLastError());
            dwLength = -1;
            ClearCommError(PortHandle, NULL, NULL);
        }
        return dwLength;
    }

    // only try to read number of bytes in queue
    ClearCommError(PortHandle, &dwErrorFlags, &ComStat);

    dwLength = std::min((DWORD) nBytes, ComStat.cbInQue);

    if (dwLength > 0) {
        fReadStat = ReadFile(PortHandle, data, nBytes, &dwLength, &OverlappedStructureRead);
        if (!fReadStat) {
            if (GetLastError() == ERROR_IO_PENDING) {
                cmnLog::Logger()->warn("IO Pending in Read");
                // We have to wait for read to complete.
                // Read is right now set up to return nothing if the port
                // is empty, the while loop is ineffective
                while (!GetOverlappedResult(PortHandle, &OverlappedStructureRead, &dwLength, true)) {
                    dwError = GetLastError();
                    if (dwError == ERROR_IO_INCOMPLETE) {
                        continue;
                    } else {
                        // an error occurred, try to recover
                        ClearCommError(PortHandle, &dwErrorFlags, &ComStat);
                        cmnLog::Logger()->error("I/O error occurred in read");
                        break;
                    } // else
                } // while
            } else {
                // some other error occurred
                dwLength = -1;
                ClearCommError(PortHandle, &dwErrorFlags, &ComStat);
            } // else
        } // if freadstat
    } // if dwlength
    return dwLength;
}
#endif


#if (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_QNX) || (CISST_OS == CISST_LINUX_XENOMAI)
int osaSerialPort::Read(char * data, int nBytes)
{
    // check that the port is opened
    if (!IsOpenedFlag) {
        cmnLog::Logger()->error("Read: can not Read from a closed port {}", PortName);
        return 0;
    }
    int numBytes = read(FileDescriptor, data, nBytes); // get chars if there
    return numBytes;
}
#endif


#if (CISST_OS == CISST_WINDOWS)
int osaSerialPort::Read(unsigned char * data, int nBytes)
{
    BOOL fReadStat;
    COMSTAT ComStat;
    DWORD dwErrorFlags, dwLength, dwError;

    // check that the port is opened
    if (!IsOpenedFlag) {
        cmnLog::Logger()->error("Read: can not Read from a closed port {}", PortName);
        return 0;
    }

    if (isBlocking) {
        if (!ReadFile(PortHandle, data, nBytes, &dwLength, &OverlappedStructureRead)) {
            // an error occurred
            cmnLog::Logger()->error("Read error = {}", GetLastError());
            dwLength = -1;
            ClearCommError(PortHandle, NULL, NULL);
        }
        return dwLength;
    }

    // only try to read number of bytes in queue
    ClearCommError(PortHandle, &dwErrorFlags, &ComStat);

    dwLength = std::min((DWORD) nBytes, ComStat.cbInQue);

    if (dwLength > 0) {
        fReadStat = ReadFile(PortHandle, data, nBytes, &dwLength, &OverlappedStructureRead);
        if (!fReadStat) {
            if (GetLastError() == ERROR_IO_PENDING) {
                cmnLog::Logger()->warn("IO Pending in Read");
                // We have to wait for read to complete.
                // Read is right now set up to return nothing if the port
                // is empty, the while loop is ineffective
                while (!GetOverlappedResult(PortHandle, &OverlappedStructureRead, &dwLength, true)) {
                    dwError = GetLastError();
                    if (dwError == ERROR_IO_INCOMPLETE) {
                        continue;
                    } else {
                        // an error occurred, try to recover
                        ClearCommError(PortHandle, &dwErrorFlags, &ComStat);
                        cmnLog::Logger()->error("I/O error occurred in read");
                        break;
                    } // else
                } // while
            } else {
                // some other error occurred
                dwLength = -1;
                ClearCommError(PortHandle, &dwErrorFlags, &ComStat);
            } // else
        } // if freadstat
    } // if dwlength
    return dwLength;
}
#endif


#if (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_QNX) || (CISST_OS == CISST_LINUX_XENOMAI)
int osaSerialPort::Read(unsigned char * data, int nBytes)
{
    // check that the port is opened
    if (!IsOpenedFlag) {
        cmnLog::Logger()->error("Read: can not Read from a closed port {}", PortName);
        return 0;
    }

    int numBytes = read(FileDescriptor, data, nBytes); // get chars if there
    return numBytes;
}
#endif



#if (CISST_OS == CISST_WINDOWS)
bool osaSerialPort::WriteBreak(double breakLengthInSeconds)
{
    // check that the port is opened
    if (!IsOpenedFlag) {
        cmnLog::Logger()->error("WriteBreak: can not WriteBreak on a closed port {}", PortName);
        return false;
    }
    if (!SetCommBreak(PortHandle)) {
        cmnLog::Logger()->error("WriteBreak: unable to set break on port {}", PortName);
        return false;
    }
    osaSleep(breakLengthInSeconds);
    if (!ClearCommBreak(PortHandle)) {
        cmnLog::Logger()->error("WriteBreak: unable to clear break on port {}", PortName);
        return false;
    }
    return true;
}
#endif

#if (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_LINUX_XENOMAI) || (CISST_OS == CISST_QNX)
bool osaSerialPort::WriteBreak(double breakLengthInSeconds)
{
#if (CISST_OS == LINUX) || (CISST_OS == CISST_QNX)
    breakLengthInSeconds *= 1000.0; // tcsendbreak on Linux uses milliseconds.
#endif // CISST_LINUX || CISST_QNX

    // check that the port is opened
    if (!this->IsOpenedFlag) {
        cmnLog::Logger()->error("WriteBreak: can not WriteBreak on a closed port {}", this->PortName);
        return false;
    }
    if (tcsendbreak(this->FileDescriptor, static_cast<int>(breakLengthInSeconds)) < 0) {
        cmnLog::Logger()->error("WriteBreak: serial break failed");
        return false;
    }

    // man tcsendbreak on MacOS 10.5 claims that break duration is
    // ignored so we sleep to simulate a delay.  Actual break duration
    // is 0.4 seconds according to man page so we deduct 0.4 seconds
    // to find sleep time.
#if (CISST_OS == CISST_DARWIN)
    if (breakLengthInSeconds > 0.4) {
        osaSleep(breakLengthInSeconds - 0.4);
    }
#endif // CISST_DARWIN

    cmnLog::Logger()->info("WriteBreak: end of method {}", this->PortName);
    return true;
}
#endif





#if (CISST_OS == CISST_WINDOWS)
bool osaSerialPort::Flush(void)
{
    // check that the port is opened
    if (!IsOpenedFlag) {
        cmnLog::Logger()->error("Flush: can not Flush a closed port {}", PortName);
        return false;
    }
    if (!FlushFileBuffers(PortHandle)) {
        cmnLog::Logger()->error("Flush: unable to flush port {}", PortName);
        return false;
    }
    cmnLog::Logger()->info("Flush: end of method {}", PortName);
    return true;
}
#endif

#if (CISST_OS == CISST_LINUX) || (CISST_OS == CISST_DARWIN) || (CISST_OS == CISST_QNX) || (CISST_OS == CISST_LINUX_XENOMAI)
bool osaSerialPort::Flush(void)
{
    // check that the port is opened
    if (!this->IsOpenedFlag) {
        cmnLog::Logger()->error("Flush: can not Flush a closed port {}", this->PortName);
        return false;
    }
    tcflush(this->FileDescriptor, TCIOFLUSH);
    return true;
}
#endif

