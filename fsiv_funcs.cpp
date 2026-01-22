// File: fsiv_funcs.cpp
// (c) mjmarin + your modifications

#include "fsiv_funcs.hpp"
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <vector>

using namespace cv;
using namespace std;

//helper:clamp matrix values to [0,1]
static void clampMat(Mat& m) {
    m.setTo(0, m < 0);
    m.setTo(1, m > 1);
}

//-----core image processing functions

//Contrast enhancement
cv::Mat fsiv_contrast_enhance(const cv::Mat& src01, const FSIVParams& params) {
    Mat result;
    Mat input_8u;
    src01.convertTo(input_8u, CV_8U, 255.0);

    if (input_8u.channels() == 1) {
        if (params.use_clahe) {
            Ptr<CLAHE> clahe = createCLAHE(params.clip_limit, Size(params.tiles_size, params.tiles_size));
            clahe->apply(input_8u, input_8u);
        } else {
            equalizeHist(input_8u, input_8u);
        }
        input_8u.convertTo(result, CV_32F, 1.0 / 255.0);
    } else {
        if (params.luma_only) {
            Mat hsv;
            cvtColor(input_8u, hsv, COLOR_BGR2HSV);
            vector<Mat> ch;
            split(hsv, ch);

            if (params.use_clahe) {
                Ptr<CLAHE> clahe = createCLAHE(params.clip_limit, Size(params.tiles_size, params.tiles_size));
                clahe->apply(ch[2], ch[2]);
            } else {
                equalizeHist(ch[2], ch[2]);
            }

            merge(ch, hsv);
            cvtColor(hsv, input_8u, COLOR_HSV2BGR);
        } else {
            vector<Mat> ch;
            split(input_8u, ch);
            for (auto& c : ch) {
                if (params.use_clahe) {
                    Ptr<CLAHE> clahe = createCLAHE(params.clip_limit, Size(params.tiles_size, params.tiles_size));
                    clahe->apply(c, c);
                } else {
                    equalizeHist(c, c);
                }
            }
            merge(ch, input_8u);
        }
        input_8u.convertTo(result, CV_32F, 1.0 / 255.0);
    }

    return result;
}

//Detail enhancement(unsharp masking)
cv::Mat fsiv_detail_enhance(const cv::Mat& src01, const FSIVParams& params) {
    Mat blurred, result;
    int ksize = max(3, cvRound(params.sigma * 3) * 2 + 1);
    GaussianBlur(src01, blurred, Size(ksize, ksize), params.sigma);
    result = (1.0f + params.gain) * src01 - params.gain * blurred;
    clampMat(result);
    return result;
}

//Fusion
cv::Mat fsiv_fuse(const cv::Mat& contrast01, const cv::Mat& detail01, float alpha) {
    Mat fused;
    addWeighted(contrast01, alpha, detail01, 1.0f - alpha, 0, fused);
    clampMat(fused);
    return fused;
}

//Gamma correction
cv::Mat fsiv_apply_gamma(const cv::Mat& src01, float gamma) {
    if (abs(gamma - 1.0f) < 1e-3)
        return src01.clone();
    Mat out;
    pow(src01, gamma, out);
    clampMat(out);
    return out;
}

//Complete pipeline
cv::Mat fsiv_process_pipeline(const cv::Mat& src01, const FSIVParams& params) {
    Mat contrast = fsiv_contrast_enhance(src01, params);
    Mat detail = fsiv_detail_enhance(src01, params);
    Mat fused = fsiv_fuse(contrast, detail, params.alpha);
    Mat result = fsiv_apply_gamma(fused, params.gamma);
    return result;
}

//Side-by-side comparison
cv::Mat fsiv_side_by_side_u8(const cv::Mat& src_bgr_u8, const cv::Mat& out_bgr_u8) {
    Mat result;
    hconcat(src_bgr_u8, out_bgr_u8, result);
    return result;
}

//-----Interactive mode

void fsiv_run_interactive(const cv::Mat& input, FSIVParams params)
{
    struct Context {
        cv::Mat input;
        FSIVParams* params;
        std::string main_window;
        std::string contrast_window;
        std::string detail_window;
        int* alpha_slider;
        int* gain_slider;
        int* sigma_slider;
        int* gamma_slider;
    };

    const std::string main_window = "HDR Fusion - Interactive";
    const std::string contrast_window = "Contrast Branch";
    const std::string detail_window = "Detail Branch";

    cv::namedWindow(main_window, cv::WINDOW_AUTOSIZE);
    if (params.show_debug) {
        cv::namedWindow(contrast_window);
        cv::namedWindow(detail_window);
    }

    int alpha_slider = int(params.alpha * 100);
    int gain_slider  = int(params.gain * 10);
    int sigma_slider = int(params.sigma * 10);
    int gamma_slider = int(params.gamma * 100);

    Context ctx{ input, &params, main_window, contrast_window, detail_window,
                 &alpha_slider, &gain_slider, &sigma_slider, &gamma_slider };

    auto on_trackbar = [](int, void* userdata) {
        auto* c = static_cast<Context*>(userdata);
        FSIVParams p = *(c->params);
        p.alpha = *(c->alpha_slider) / 100.0f;
        p.gain  = *(c->gain_slider) / 10.0f;
        p.sigma = *(c->sigma_slider) / 10.0f;
        p.gamma = *(c->gamma_slider) / 100.0f;

        cv::Mat contrast = fsiv_contrast_enhance(c->input, p);
        cv::Mat detail   = fsiv_detail_enhance(c->input, p);
        cv::Mat result   = fsiv_apply_gamma(fsiv_fuse(contrast, detail, p.alpha), p.gamma);

        cv::Mat display;
        cv::hconcat(c->input, result, display);
        cv::imshow(c->main_window, display);

        if (c->params->show_debug) {
            cv::imshow(c->contrast_window, contrast);
            cv::imshow(c->detail_window, detail);
        }
    };

    cv::createTrackbar("Alpha", main_window, &alpha_slider, 100, on_trackbar, &ctx);
    cv::createTrackbar("Gain",   main_window, &gain_slider, 100, on_trackbar, &ctx);
    cv::createTrackbar("Sigma",  main_window, &sigma_slider, 200, on_trackbar, &ctx);
    cv::createTrackbar("Gamma", main_window, &gamma_slider, 300, on_trackbar, &ctx);

    // Initial display
    on_trackbar(0, &ctx);

    std::cout << "Press ESC to exit, 's' to save result.\n";

    while (true) {
        int key = cv::waitKey(30);
        if (key == 27 || key == 'q')
            break;
        if (key == 's') {
            cv::Mat result = fsiv_process_pipeline(input, params);
            cv::Mat out8u;
            result.convertTo(out8u, CV_8U, 255.0);
            cv::imwrite("output_interactive.jpg", out8u);
            std::cout << "Saved as output_interactive.jpg\n";
        }
    }

    cv::destroyAllWindows();
}
