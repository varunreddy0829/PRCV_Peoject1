#include <cstdio>
#include <cstring>
#include <algorithm>  // for std::min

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