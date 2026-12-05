// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2009
//
// Copyright (c) 2009-2014 Johns Hopkins University

#include <cisstCommon/cmnGetChar.h>

#include <cisstStereoVision/svlInitializer.h>
#include <cisstStereoVision/svlFilterOutput.h>
#include <cisstStereoVision/svlStreamManager.h>

#include <cisstStereoVision/svlWindowManagerBase.h>
#include <cisstStereoVision/svlFilterSourceVideoFile.h>
#include <cisstStereoVision/svlFilterImageExposureCorrection.h>
#include <cisstStereoVision/svlFilterImageWindow.h>

using namespace std;


////////////////////////////////////////
//     Window event handler class     //
////////////////////////////////////////

class CViewerEventHandler : public svlWindowEventHandlerBase
{
public:
    CViewerEventHandler() :
        svlWindowEventHandlerBase(),
        ExposureCorrectionFilter(0),
        Gamma(true)
    {
    }

    void OnUserEvent(unsigned int CMN_UNUSED(winid), bool ascii, unsigned int eventid)
    {
        int x, y;
        GetMousePos(x, y);

        // handling user inputs
        if (ascii) {
            if (eventid == 'g') {
                if (Gamma) Gamma = false;
                else Gamma = true;
            }
        }
        else {
            switch (eventid) {
                case winInput_MOUSEMOVE:
                    if (ExposureCorrectionFilter) {
                        if (Gamma) {
                            ExposureCorrectionFilter->SetGamma(Scale[0] * (x - Center.x));
                        }
                        else {
                            ExposureCorrectionFilter->SetBrightness(Scale[0] * (x - Center.x));
                            ExposureCorrectionFilter->SetContrast(Scale[1] * (y - Center.y));
                        }
                    }

                default:
                    return;
            }
        }
    }

    svlFilterImageExposureCorrection* ExposureCorrectionFilter;
    svlPoint2D Center;
    vct2 Scale;
    bool Gamma;
};


///////////////////////////
//  Exposure Correction  //
///////////////////////////

int ExposureCorrection(std::string &src_path)
{
    svlInitialize();

    svlStreamManager stream(1);
    svlFilterSourceVideoFile source(1);
    svlFilterImageExposureCorrection exposurecorrection;
    svlFilterImageWindow window;
    CViewerEventHandler window_eh;

    if (src_path.empty()) {
        if (source.DialogFilePath() != SVL_OK) {
            cout << " -!- No source file has been selected." << endl;
            return -1;
        }
        source.GetFilePath(src_path);
    }
    else {
        source.SetFilePath(src_path);
    }

    window.SetEventHandler(&window_eh);
    window_eh.ExposureCorrectionFilter = &exposurecorrection;

    // chain filters to pipeline
    stream.SetSourceFilter(&source);
    source.GetOutput()->Connect(exposurecorrection.GetInput());
    exposurecorrection.GetOutput()->Connect(window.GetInput());

    stream.Initialize();

    const unsigned int cx = source.GetWidth() / 2;
    const unsigned int cy = source.GetHeight() / 2;
    window_eh.Center = svlPoint2D(cx, cy);
    window_eh.Scale = vct2(100.0 / cx, 100.0 / cy);

    // initialize and start stream
    if (stream.Play() != SVL_OK) goto labError;

    int ch;
    do {
        ch = cmnGetChar();
    } while (ch != 'q');

    // release pipeline
    stream.Release();
    stream.DisconnectAll();

labError:
    return 0;
}


//////////////////////////////////
//             main             //
//////////////////////////////////

int main(int argc, char** argv)
{
    string source;
    if (argc >= 2) source = argv[1];
    else {
        cout << endl << "svlExExposureCorrection - cisstStereoVision example by Balazs Vagvolgyi" << endl;
        cout << "See http://www.cisst.org/cisst for details." << endl;
        cout << "Command line format:" << endl;
        cout << "     svlExExposureCorrection source_pathname" << endl;
        cout << "Examples:" << endl;
        cout << "     svlExExposureCorrection" << endl;
        cout << "     svlExExposureCorrection src.cvi" << endl;
    }

    ExposureCorrection(source);

    return 1;
}
