// File: fsiv_main_p2.cpp

#if defined(_WIN32) && !defined(NOMINMAX)
#define NOMINMAX
#endif

#include "fsiv_funcs.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>

// Option 1: use namespaces explicitly for clarity
using namespace std;
using namespace cv;

static const char* kWin         = "HDR-like Fusion (Press ESC to exit; S key to save)";
static const char* kWinContrast = "Branch: Contrast (CLAHE / Equalize)";
static const char* kWinDetail   = "Branch: Detail (Unsharp)";

int main(int argc, char** argv)
{
    const String keys =
        "{help h usage ? | | Print help }"
        "{i interactive  | | Run in interactive mode }"
        "{l luma         | | Process only luma channel }"
        "{clahe          | | Use CLAHE }"
        "{d debug        | | Show debug windows }"
        "{alpha          | 0.6 | Fusion weight [0-1] }"
        "{gain           | 1.2 | Unsharp gain [0-10] }"
        "{sigma          | 5.0 | Blur sigma [0.1-20] }"
        "{gamma          | 1.0 | Output gamma [0.1-3] }"
        "{clip           | 3.0 | CLAHE clip limit }"
        "{tiles          | 8 | CLAHE tiles grid }"
        "{@input         | | Input image path }"
        "{@output        | | Output image path }";

    CommandLineParser parser(argc, argv, keys);
    parser.about("FSIV HDR Fusion Project");

    if (parser.has("help") || !parser.check()) {
        parser.printMessage();
        return 0;
    }

    String input_path = parser.get<String>("@input");
    String output_path = parser.get<String>("@output");
    bool interactive = parser.has("interactive");

    Mat input = imread(input_path);
    if (input.empty()) {
        cerr << "Error: cannot load " << input_path << endl;
        return -1;
    }

    Mat input01;
    input.convertTo(input01, CV_32F, 1.0 / 255.0);

    FSIVParams params;
    params.luma_only = parser.has("luma");
    params.use_clahe = parser.has("clahe");
    params.show_debug = parser.has("debug");
    params.alpha = parser.get<float>("alpha");
    params.gain = parser.get<float>("gain");
    params.sigma = parser.get<float>("sigma");
    params.gamma = parser.get<float>("gamma");
    params.clip_limit = parser.get<float>("clip");
    params.tiles_size = parser.get<int>("tiles");

    if (interactive) {
        fsiv_run_interactive(input01, params);
    } else {
        Mat result = fsiv_process_pipeline(input01, params);
        Mat output8u;
        result.convertTo(output8u, CV_8U, 255.0);
        imwrite(output_path, output8u);
        cout << "Output saved to " << output_path << endl;
    }

    return 0;
}
