// File: fsiv_funcs.hpp
// (c) mjmarin
 
#ifndef FSIV_FUNCS_HPP
#define FSIV_FUNCS_HPP

#include <opencv2/opencv.hpp>
#include <string>

struct FSIVParams {
    bool luma_only = false;
    bool use_clahe = false;
    bool show_debug = false;

    float alpha = 0.6f;   //fusion weight
    float gain = 1.2f;    //unsharp mask gain
    float sigma = 5.0f;   //unsharp sigma
    float gamma = 1.0f;   //output gamma
    float clip_limit = 3.0f; //CLAHE clip
    int tiles_size = 8;      //CLAHE grid
};

//----Core image processing pipeline

/// Apply contrast enhancement (global equalize or CLAHE).
/// If src has 3 channels and params.luma_only==true, operate on V in HSV.
cv::Mat fsiv_contrast_enhance(const cv::Mat& src01, const FSIVParams& params);

/// Detail enhancement via unsharp masking on luminance (if luma_only) or all channels.
cv::Mat fsiv_detail_enhance(const cv::Mat& src01, const FSIVParams& params);

/// Alpha fusion between contrast and detail branches: out = a*C + (1-a)*D. Clamped to [0,1].
cv::Mat fsiv_fuse(const cv::Mat& contrast01, const cv::Mat& detail01, float alpha);

/// Apply gamma correction: out = src^(gamma). `gamma==1` → no-op.
cv::Mat fsiv_apply_gamma(const cv::Mat& src01, float gamma);

/// Full pipeline: returns float [0,1].
cv::Mat fsiv_process_pipeline(const cv::Mat& src01, const FSIVParams& params);

/// Utility: draw side-by-side comparison (src | out) for demo/preview.
cv::Mat fsiv_side_by_side_u8(const cv::Mat& src_bgr_u8, const cv::Mat& out_bgr_u8);

//-----Interactive mode support
void fsiv_run_interactive(const cv::Mat& input, FSIVParams params);

#endif // FSIV_FUNCS_HPP
