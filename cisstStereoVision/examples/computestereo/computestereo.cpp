// SPDX-License-Identifier: MIT OR LicenseRef-CISST
//
// Author(s): Balazs Vagvolgyi
// Created on: 2007
//
// Copyright (c) 2006-2014 Johns Hopkins University

// --- begin TSUKUBA LEGAL NOTES ---
//
// The "tsukuba" and "venus" stereo image pairs are available at:
//
// Middlebury Stereo Vision Page:
// http://vision.middlebury.edu/stereo/
//
// References:
// [1] D. Scharstein and R. Szeliski. A taxonomy and evaluation of dense two-frame stereo correspondence algorithms.
// International Journal of Computer Vision, 47(1/2/3):7-42, April-June 2002.
// [2] D. Scharstein and R. Szeliski. High-accuracy stereo depth maps using structured light.
// In IEEE Computer Society Conference on Computer Vision and Pattern Recognition (CVPR 2003), volume 1, pages 195-202, Madison, WI, June 2003.
// [3] D. Scharstein and C. Pal. Learning conditional random fields for stereo.
// In IEEE Computer Society Conference on Computer Vision and Pattern Recognition (CVPR 2007), Minneapolis, MN, June 2007.
// [4] H. Hirschmüller and D. Scharstein. Evaluation of cost functions for stereo matching.
// In IEEE Computer Society Conference on Computer Vision and Pattern Recognition (CVPR 2007), Minneapolis, MN, June 2007.
//
// --- end TSUKUBA LEGAL NOTES ---


#include <cisstCommon/cmnGetChar.h>

using namespace std;

#include <cisstStereoVision/svlInitializer.h>
#include <cisstStereoVision/svlFilterOutput.h>
#include <cisstStereoVision/svlStreamManager.h>

#include <cisstStereoVision/svlFilterSourceImageFile.h>
#include <cisstStereoVision/svlFilterComputationalStereo.h>
#include <cisstStereoVision/svlFilterStreamTypeConverter.h>
#include <cisstStereoVision/svlFilterImageWindow.h>

//////////////////////////////////
//     Computational Stereo     //
//////////////////////////////////

int ComputeStereo(const char* filepath1, const char* filepath2,
                  int mindisparity, int maxdisparity, int smoothness, int blocksize, bool subpixel_precision, bool xcheck)
{
    cerr << "Please wait while initializing... ";

    svlInitialize();

    unsigned int srcwidth, srcheight;
    svlCameraGeometry geometry;
    string filename;


//////////////////////////////////////////////////////////////
// instantiating SVL streams and filters

    // 3D reconstruction
    svlStreamManager stream(2);
    svlFilterSourceImageFile source(2);
    svlFilterComputationalStereo stereo;
    svlFilterStreamTypeConverter converter(svlTypeMatrixFloat, svlTypeImageRGB);
    svlFilterImageWindow window;


//////////////////////////////////////////////////////////////
// creating stereo reconstruction pipeline

    // setup source
    if (source.SetFilePath(filepath1, "bmp", SVL_LEFT) != SVL_OK) goto labError;
    if (source.SetFilePath(filepath2, "bmp", SVL_RIGHT) != SVL_OK) goto labError;
    source.SetTargetFrequency(10.0);

    filename = filepath1;
    filename += ".bmp";
    svlImageIO::ReadDimensions(filename, srcwidth, srcheight);

    // setup stereo
    geometry.SetIntrinsics((double)srcwidth, (double)srcwidth,
                           (double)srcwidth / 2, (double)srcheight / 2,
                           0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
                           SVL_LEFT);
    geometry.SetIntrinsics((double)srcwidth, (double)srcwidth,
                           (double)srcwidth / 2, (double)srcheight / 2,
                           0.0, 0.0, 0.0, 0.0, 0.0, 0.0,
                           SVL_RIGHT);
    geometry.SetExtrinsics(0.0, 0.0, 0.0,
                           0.0, 0.0, 0.0,
                           SVL_LEFT);
    geometry.SetExtrinsics(0.0, 0.0, 0.0,
                           10.0, 0.0, 0.0, // baseline = 10.0 mm
                           SVL_RIGHT);
    stereo.SetCameraGeometry(geometry);

    stereo.SetROI(5, 5, srcwidth - maxdisparity, srcheight - 5);

    stereo.SetCrossCheck(xcheck);
    stereo.SetSubpixelPrecision(subpixel_precision);
    stereo.SetDisparityRange(mindisparity, maxdisparity);
    stereo.SetScalingFactor(0);
    stereo.SetBlockSize(blocksize);
    stereo.SetQuickSearchRadius(maxdisparity);
    stereo.SetSmoothnessFactor(smoothness);
    stereo.SetTemporalFiltering(0);
    stereo.SetSpatialFiltering(0);

    // setup converter
    converter.SetScaling(255.0f / maxdisparity);

    // chain filters to pipeline
    stream.SetSourceFilter(&source);
    source.GetOutput()->Connect(stereo.GetInput());
    stereo.GetOutput()->Connect(converter.GetInput());
    converter.GetOutput()->Connect(window.GetInput());


//////////////////////////////////////////////////////////////
// pipeline control

    cerr << "Done" << endl << "Starting stream... ";

    // initialize and start stream
    if (stream.Play() != SVL_OK) goto labError;

    cerr << "Done" << endl << endl << "Keyboard commands:" << endl << endl;
    cerr << "    'q' - Quit" << endl;

    int ch;
    do ch = cmnGetChar(); while (ch != 'q');

    cerr << endl;

    // release stream
    stream.Release();
    stream.DisconnectAll();

labError:
    return 0;
}


//////////////////////////////////
//             main             //
//////////////////////////////////

int main(int CMN_UNUSED(argc), char** CMN_UNUSED(argv))
{
    cerr << endl << "svlExComputeStereo - cisstStereoVision example by Balazs Vagvolgyi" << endl;
    cerr << "See http://www.cisst.org/cisst for details." << endl << endl;

    //ComputeStereo("venus_l",  "venus_r",  0, 20, 80, 1, false, true);
    ComputeStereo("tsukuba3", "tsukuba4", 0, 16, 40, 1, false, true);

    cerr << "Quit" << endl;
    return 1;
}
