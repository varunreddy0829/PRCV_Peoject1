/*
Name: Varun Reddy Patlolla
Date: January 22, 2026
Purpose: Implementation of image filter functions
*/

#include "filters.h"
#include <cstdio>
#include <cmath>

/**
 * Converts a color image to greyscale using a custom method.
 * Uses only the blue channel and copies it to all three channels.
 */
int greyscale(cv::Mat &src, cv::Mat &dst) {
    if(src.empty()) {
        printf("Error: Source image is empty\n");
        return -1;
    }
    
    dst.create(src.size(), src.type());
    
    for(int i = 0; i < src.rows; i++) {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);
        
        for(int j = 0; j < src.cols; j++) {
            unsigned char blueValue = srcRow[j][0];
            dstRow[j][0] = blueValue;
            dstRow[j][1] = blueValue;
            dstRow[j][2] = blueValue;
        }
    }
    
    return 0;
}

/**
 * Naive implementation of 5x5 Gaussian blur using nested loops.
 * Kernel: [1 2 4 2 1; 2 4 8 4 2; 4 8 16 8 4; 2 4 8 4 2; 1 2 4 2 1] / 256
 */
int blur5x5_1(cv::Mat &src, cv::Mat &dst) {
    if(src.empty()) {
        printf("Error: Source image is empty\n");
        return -1;
    }
    
    // Copy source to destination first
    dst = src.clone();
    
    // 5x5 Gaussian kernel (integer approximation)
    int kernel[5][5] = {
        {1, 2, 4, 2, 1},
        {2, 4, 8, 4, 2},
        {4, 8, 16, 8, 4},
        {2, 4, 8, 4, 2},
        {1, 2, 4, 2, 1}
    };
    int kernelSum = 256;
    
    // Process each pixel (skip outer 2 rows and columns)
    for(int i = 2; i < src.rows - 2; i++) {
        for(int j = 2; j < src.cols - 2; j++) {
            // Process each color channel
            for(int c = 0; c < 3; c++) {
                int sum = 0;
                
                // Apply 5x5 kernel
                for(int ki = -2; ki <= 2; ki++) {
                    for(int kj = -2; kj <= 2; kj++) {
                        sum += src.at<cv::Vec3b>(i + ki, j + kj)[c] * kernel[ki + 2][kj + 2];
                    }
                }
                
                dst.at<cv::Vec3b>(i, j)[c] = sum / kernelSum;
            }
        }
    }
    
    return 0;
}

/**
 * Optimized 5x5 Gaussian blur using separable filters.
 * First applies horizontal 1x5 filter, then vertical 1x5 filter.
 * Much faster than naive approach.
 */
int blur5x5_2(cv::Mat &src, cv::Mat &dst) {
    if(src.empty()) {
        printf("Error: Source image is empty\n");
        return -1;
    }
    
    // Separable 1x5 filter: [1 2 4 2 1] / 16
    int filter[5] = {1, 2, 4, 2, 1};
    int filterSum = 16;
    
    // Create temporary image for intermediate result
    cv::Mat temp = src.clone();
    dst = src.clone();
    
    // Horizontal pass
    for(int i = 0; i < src.rows; i++) {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *tempRow = temp.ptr<cv::Vec3b>(i);
        
        for(int j = 2; j < src.cols - 2; j++) {
            for(int c = 0; c < 3; c++) {
                int sum = 0;
                for(int k = -2; k <= 2; k++) {
                    sum += srcRow[j + k][c] * filter[k + 2];
                }
                tempRow[j][c] = sum / filterSum;
            }
        }
    }
    
    // Vertical pass
    for(int i = 2; i < temp.rows - 2; i++) {
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);
        
        for(int j = 0; j < temp.cols; j++) {
            for(int c = 0; c < 3; c++) {
                int sum = 0;
                for(int k = -2; k <= 2; k++) {
                    sum += temp.ptr<cv::Vec3b>(i + k)[j][c] * filter[k + 2];
                }
                dstRow[j][c] = sum / filterSum;
            }
        }
    }
    
    return 0;
}

/**
 * Sobel X filter: detects vertical edges (positive right)
 * Horizontal: [-1 0 1]
 * Vertical: [1 2 1]
 * Combined: [-1 0 1; -2 0 2; -1 0 1]
 */
int sobelX3x3(cv::Mat &src, cv::Mat &dst) {
    if(src.empty()) {
        printf("Error: Source image is empty\n");
        return -1;
    }
    
    // Create destination as 16-bit signed short
    dst.create(src.size(), CV_16SC3);
    dst = cv::Scalar(0, 0, 0);
    
    // Separable filters
    int horizontal[3] = {-1, 0, 1};
    int vertical[3] = {1, 2, 1};
    
    // Temporary image for horizontal pass
    cv::Mat temp(src.size(), CV_16SC3, cv::Scalar(0, 0, 0));
    
    // Horizontal pass: [-1 0 1]
    for(int i = 0; i < src.rows; i++) {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3s *tempRow = temp.ptr<cv::Vec3s>(i);
        
        for(int j = 1; j < src.cols - 1; j++) {
            for(int c = 0; c < 3; c++) {
                int sum = 0;
                for(int k = -1; k <= 1; k++) {
                    sum += srcRow[j + k][c] * horizontal[k + 1];
                }
                tempRow[j][c] = sum;
            }
        }
    }
    
    // Vertical pass: [1 2 1]
    for(int i = 1; i < temp.rows - 1; i++) {
        cv::Vec3s *dstRow = dst.ptr<cv::Vec3s>(i);
        
        for(int j = 0; j < temp.cols; j++) {
            for(int c = 0; c < 3; c++) {
                int sum = 0;
                for(int k = -1; k <= 1; k++) {
                    sum += temp.ptr<cv::Vec3s>(i + k)[j][c] * vertical[k + 1];
                }
                dstRow[j][c] = sum / 4;  // Normalize by sum of vertical filter
            }
        }
    }
    
    return 0;
}

/**
 * Sobel Y filter: detects horizontal edges (positive up)
 * Horizontal: [1 2 1]
 * Vertical: [1 0 -1]
 * Combined: [1 2 1; 0 0 0; -1 -2 -1]
 */
int sobelY3x3(cv::Mat &src, cv::Mat &dst) {
    if(src.empty()) {
        printf("Error: Source image is empty\n");
        return -1;
    }
    
    // Create destination as 16-bit signed short
    dst.create(src.size(), CV_16SC3);
    dst = cv::Scalar(0, 0, 0);
    
    // Separable filters
    int horizontal[3] = {1, 2, 1};
    int vertical[3] = {1, 0, -1};
    
    // Temporary image for horizontal pass
    cv::Mat temp(src.size(), CV_16SC3, cv::Scalar(0, 0, 0));
    
    // Horizontal pass: [1 2 1]
    for(int i = 0; i < src.rows; i++) {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3s *tempRow = temp.ptr<cv::Vec3s>(i);
        
        for(int j = 1; j < src.cols - 1; j++) {
            for(int c = 0; c < 3; c++) {
                int sum = 0;
                for(int k = -1; k <= 1; k++) {
                    sum += srcRow[j + k][c] * horizontal[k + 1];
                }
                tempRow[j][c] = sum;
            }
        }
    }
    
    // Vertical pass: [1 0 -1]
    for(int i = 1; i < temp.rows - 1; i++) {
        cv::Vec3s *dstRow = dst.ptr<cv::Vec3s>(i);
        
        for(int j = 0; j < temp.cols; j++) {
            for(int c = 0; c < 3; c++) {
                int sum = 0;
                for(int k = -1; k <= 1; k++) {
                    sum += temp.ptr<cv::Vec3s>(i + k)[j][c] * vertical[k + 1];
                }
                dstRow[j][c] = sum / 4;  // Normalize by sum of horizontal filter
            }
        }
    }
    
    return 0;
}

/**
 * Calculate gradient magnitude from Sobel X and Y.
 * Magnitude = sqrt(sx*sx + sy*sy)
 */
int magnitude(cv::Mat &sx, cv::Mat &sy, cv::Mat &dst) {
    if(sx.empty() || sy.empty()) {
        printf("Error: Input images are empty\n");
        return -1;
    }
    
    // Create destination as 8-bit unsigned char
    dst.create(sx.size(), CV_8UC3);
    
    for(int i = 0; i < sx.rows; i++) {
        cv::Vec3s *sxRow = sx.ptr<cv::Vec3s>(i);
        cv::Vec3s *syRow = sy.ptr<cv::Vec3s>(i);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);
        
        for(int j = 0; j < sx.cols; j++) {
            for(int c = 0; c < 3; c++) {
                float mag = sqrt(sxRow[j][c] * sxRow[j][c] + syRow[j][c] * syRow[j][c]);
                // Clamp to 0-255 range
                dstRow[j][c] = cv::saturate_cast<uchar>(mag);
            }
        }
    }
    
    return 0;
}