#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>  // for std::min

#include "utils.h"
#include "filter.h"

#include "opencv2/opencv.hpp"


int SepiaToneFilter(cv::Mat &src, cv::Mat &dst)
{
    // Create destination image with same size/type as src
    dst.create(src.size(), src.type());

    int rows = src.rows;
    int cols = src.cols;

    for (int r = 0; r < rows; ++r) {
        const cv::Vec3b* srcRow = src.ptr<cv::Vec3b>(r);
        cv::Vec3b* dstRow = dst.ptr<cv::Vec3b>(r);

        for (int c = 0; c < cols; ++c) {
            const cv::Vec3b& srcPixel = srcRow[c];
            cv::Vec3b& dstPixel = dstRow[c];

            // Compute sepia values using original pixel BGR
            int blue  = static_cast<int>(0.272 * srcPixel[2] + 0.534 * srcPixel[1] + 0.131 * srcPixel[0]);
            int green = static_cast<int>(0.349 * srcPixel[2] + 0.686 * srcPixel[1] + 0.168 * srcPixel[0]);
            int red   = static_cast<int>(0.393 * srcPixel[2] + 0.769 * srcPixel[1] + 0.189 * srcPixel[0]);

            // Clamp values safely to 0-255 using saturate_cast
            dstPixel[0] = cv::saturate_cast<uchar>(blue);
            dstPixel[1] = cv::saturate_cast<uchar>(green);
            dstPixel[2] = cv::saturate_cast<uchar>(red);
        }
    }
    return 0;
}

int blur5x5_1(cv::Mat &src, cv::Mat &dst) {

    Filter filterObj;  // uses default 5x5 Gaussian filter internally
    dst = Convolve_BGR(src, dst, filterObj);
    return 0;
}



int blur5x5_2(cv::Mat &src, cv::Mat &dst)
{
    // Separable filters derived from Filter class
    Filter hFilter({{1, 2, 4, 2, 1}});   // 1x5
    Filter vFilter({
        {1},
        {2},
        {4},
        {2},
        {1}
    }); // 5x1

    dst = convolution_BGR_seperable_ptr(src, hFilter, vFilter);
    return 0;
}



cv::Mat Convolve_BGR(cv::Mat &src, cv::Mat &dst,const Filter &filter_obj){
    /*
    
    */
    int rows = src.rows;
    int cols = src.cols;

    auto filter = filter_obj.matrix();

    int filter_rows = filter_obj.rows;
    int filter_cols = filter_obj.cols;
    int filter_sum = filter_obj.sum;
    if (filter_sum == 0) filter_sum = 1;

    int padR = filter_rows/2;
    int padC = filter_cols/2;

    dst = cv::Mat::zeros(src.size(), src.type());


    for (int r=2; r < rows-2; ++r){
        for(int c=2; c < cols-2; ++c){
           float sumB = 0.0f, sumG= 0.0f, sumR = 0.0f;

            for (int i =0; i<filter_rows; ++i){
                for(int j=0; j<filter_cols;++j){

                    int ii = i + r - padR;
                    int jj = j + c - padC;

                    cv::Vec3b pix = src.at<cv::Vec3b>(ii,jj);
                    float filter_val = filter[i][j];

                    sumB += pix[0] * filter_val;
                    sumG += pix[1] * filter_val;
                    sumR += pix[2] * filter_val;
                }
            }
            //Normalize sums 
            float clampedB = std::min(std::max(sumB / filter_sum, 0.0f), 255.0f);
            float clampedG = std::min(std::max(sumG / filter_sum, 0.0f), 255.0f);
            float clampedR = std::min(std::max(sumR / filter_sum, 0.0f), 255.0f);

            dst.at<cv::Vec3b>(r, c) = cv::Vec3b(
                static_cast<uchar>(clampedB),
                static_cast<uchar>(clampedG),
                static_cast<uchar>(clampedR)
            );
        }

    }

    return  dst; 
}

cv::Mat convolution_BGR_seperable_ptr(
    cv::Mat &src,
    const Filter &hFilter,
    const Filter &vFilter
)
{
    int rows = src.rows;
    int cols = src.cols;

    cv::Mat temp = cv::Mat::zeros(src.size(), src.type());
    cv::Mat dst  = cv::Mat::zeros(src.size(), src.type());

    const auto &hk = hFilter.matrix()[0];
    const auto &vk = vFilter.matrix();

    int hsum = hFilter.sum;
    int vsum = vFilter.sum;

    /* ---------- Horizontal pass ---------- */
    for (int r = 0; r < rows; r++) {
        const cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(r);
        cv::Vec3b *tmpRow = temp.ptr<cv::Vec3b>(r);

        // copy boundaries
        for (int c = 0; c < 2; c++)
            tmpRow[c] = srcRow[c];
        for (int c = cols - 2; c < cols; c++)
            tmpRow[c] = srcRow[c];

        for (int c = 2; c < cols - 2; c++) {
            for (int ch = 0; ch < 3; ch++) {
                int sum =
                    hk[0] * srcRow[c-2][ch] +
                    hk[1] * srcRow[c-1][ch] +
                    hk[2] * srcRow[c][ch]   +
                    hk[3] * srcRow[c+1][ch] +
                    hk[4] * srcRow[c+2][ch];

                tmpRow[c][ch] = sum / hsum;
            }
        }
    }

    /* ---------- Vertical pass ---------- */
    for (int c = 0; c < cols; c++) {
        for (int r = 0; r < 2; r++)
            dst.ptr<cv::Vec3b>(r)[c] = temp.ptr<cv::Vec3b>(r)[c];
        for (int r = rows - 2; r < rows; r++)
            dst.ptr<cv::Vec3b>(r)[c] = temp.ptr<cv::Vec3b>(r)[c];

        for (int r = 2; r < rows - 2; r++) {
            cv::Vec3b &out = dst.ptr<cv::Vec3b>(r)[c];

            for (int ch = 0; ch < 3; ch++) {
                int sum =
                    vk[0][0] * temp.ptr<cv::Vec3b>(r-2)[c][ch] +
                    vk[1][0] * temp.ptr<cv::Vec3b>(r-1)[c][ch] +
                    vk[2][0] * temp.ptr<cv::Vec3b>(r)[c][ch]   +
                    vk[3][0] * temp.ptr<cv::Vec3b>(r+1)[c][ch] +
                    vk[4][0] * temp.ptr<cv::Vec3b>(r+2)[c][ch];

                out[ch] = sum / vsum;
            }
        }
    }

    return dst;
}


//Task 9

int blurQuantize(cv::Mat &src, cv::Mat &dst, int levels){
    // Step 1: blur the image first
    cv::Mat blurred;
    blur5x5_2(src, blurred);

    dst.create(src.size(), src.type());

    int rows = blurred.rows;
    int cols = blurred.cols;

    // bucket size
    int b = 255 / levels;
    if (b == 0) b = 1;

    for (int r = 0; r < rows; r++) {
        const cv::Vec3b *srcRow = blurred.ptr<cv::Vec3b>(r);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(r);

        for (int c = 0; c < cols; c++) {
            for (int ch = 0; ch < 3; ch++) {
                int x  = srcRow[c][ch];
                int xt = x / b;
                int xf = xt * b;

                dstRow[c][ch] = cv::saturate_cast<uchar>(xf);
            }
        }
    }

    return 0;
}

