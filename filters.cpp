/*
Name: Sushma Ramesh
Date: January 22, 2026
Purpose: Implementation of image filter functions
*/

#include "filters.h"
#include <cstdio>
#include <cmath>

/**
 * Converts a color image to greyscale using a custom method.
 * 
 * This implementation uses the blue channel exclusively and copies it to all three channels.
 * This creates a unique greyscale effect that differs from OpenCV's cvtColor because:
 * - cvtColor uses weighted average: 0.299*R + 0.587*G + 0.114*B
 * - This method uses only Blue channel: B = B, G = B, R = B
 * 
 * @param src [cv::Mat&] The source color image (BGR format)
 * @param dst [cv::Mat&] The destination greyscale image
 * @return int Returns 0 on success, -1 on error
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
            // Use inverted red channel for a creative effect
            unsigned char redValue = srcRow[j][2];  // Red is index 2
            unsigned char invertedValue = 255 - redValue;

            dstRow[j][0] = invertedValue;  // Blue
            dstRow[j][1] = invertedValue;  // Green
            dstRow[j][2] = invertedValue;  // Red
        }
    }
    
    return 0;
}

/**
 * Applies a sepia tone filter to create an antique photo effect.
 * Uses the standard sepia transformation matrix:
 * outputRed   = 0.393*R + 0.769*G + 0.189*B
 * outputGreen = 0.349*R + 0.686*G + 0.168*B
 * outputBlue  = 0.272*R + 0.534*G + 0.131*B
 * 
 * NOTE: OpenCV uses BGR format, not RGB!
 * We store the original R, G, B values before computing new values
 * to ensure we use the original values for all calculations.
 * 
 * @param src [cv::Mat&] The source color image (BGR format)
 * @param dst [cv::Mat&] The destination sepia-toned image
 * @return int Returns 0 on success, -1 on error
 */
int sepiaTone(cv::Mat &src, cv::Mat &dst) {
    if(src.empty()) {
        printf("Error: Source image is empty\n");
        return -1;
    }
    
    dst.create(src.size(), src.type());
    
    for(int i = 0; i < src.rows; i++) {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);
        
        for(int j = 0; j < src.cols; j++) {
            // OpenCV uses BGR format - extract as floats
            float B = srcRow[j][0];
            float G = srcRow[j][1];
            float R = srcRow[j][2];
            
            // Apply sepia transformation using ORIGINAL values
            float newR = 0.393f*R + 0.769f*G + 0.189f*B;
            float newG = 0.349f*R + 0.686f*G + 0.168f*B;
            float newB = 0.272f*R + 0.534f*G + 0.131f*B;
            
            // Clamp values to 255 and assign back in BGR order
            dstRow[j][0] = (newB > 255) ? 255 : (unsigned char)newB;  // B
            dstRow[j][1] = (newG > 255) ? 255 : (unsigned char)newG;  // G
            dstRow[j][2] = (newR > 255) ? 255 : (unsigned char)newR;  // R
        }
    }
    
    return 0;
}

/**
 * Naive implementation of 5x5 Gaussian blur filter.
 * Uses integer approximation: [1 2 4 2 1; 2 4 8 4 2; 4 8 16 8 4; 2 4 8 4 2; 1 2 4 2 1]
 * Total weight = 256
 * 
 * This implementation uses nested loops with the at() method to access pixels.
 * It's slower but easier to understand.
 * 
 * @param src [cv::Mat&] The source color image
 * @param dst [cv::Mat&] The destination blurred image
 * @return int Returns 0 on success
 */
int blur5x5_1(cv::Mat &src, cv::Mat &dst) {
    dst = src.clone();
    
    // 5x5 Gaussian kernel (integer approximation)
    int kernel[5][5] = {
        {1, 2, 4, 2, 1},
        {2, 4, 8, 4, 2},
        {4, 8, 16, 8, 4},
        {2, 4, 8, 4, 2},
        {1, 2, 4, 2, 1}
    };
    
    // Process inner pixels (skip outer 2 rows/cols)
    for(int i = 2; i < src.rows - 2; i++) {
        for(int j = 2; j < src.cols - 2; j++) {
            int sumB = 0, sumG = 0, sumR = 0;
            
            // Apply kernel
            for(int ki = -2; ki <= 2; ki++) {
                for(int kj = -2; kj <= 2; kj++) {
                    cv::Vec3b pixel = src.at<cv::Vec3b>(i + ki, j + kj);
                    int weight = kernel[ki + 2][kj + 2];
                    sumB += pixel[0] * weight;
                    sumG += pixel[1] * weight;
                    sumR += pixel[2] * weight;
                }
            }
            
            // Normalize by dividing by 256
            dst.at<cv::Vec3b>(i, j)[0] = sumB / 256;
            dst.at<cv::Vec3b>(i, j)[1] = sumG / 256;
            dst.at<cv::Vec3b>(i, j)[2] = sumR / 256;
        }
    }
    
    return 0;
}

/**
 * Optimized 5x5 blur using separable filters.
 * Uses 1x5 horizontal and vertical passes: [1 2 4 2 1]
 * Much faster than blur5x5_1 due to separable convolution.
 * 
 * Changes made for optimization:
 * - Uses separable 1D convolution instead of 2D
 * - Uses pointer arithmetic instead of at() method
 * - Reduces computational complexity from O(n*m*k^2) to O(n*m*k)
 * 
 * @param src [cv::Mat&] The source color image
 * @param dst [cv::Mat&] The destination blurred image
 * @return int Returns 0 on success
 */
int blur5x5_2(cv::Mat &src, cv::Mat &dst) {
    cv::Mat temp;
    temp.create(src.size(), src.type());
    dst.create(src.size(), src.type());
    
    int kernel[5] = {1, 2, 4, 2, 1};
    
    // Horizontal pass
    for(int i = 0; i < src.rows; i++) {
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *tempRow = temp.ptr<cv::Vec3b>(i);
        
        for(int j = 2; j < src.cols - 2; j++) {
            int sumB = 0, sumG = 0, sumR = 0;
            
            for(int k = -2; k <= 2; k++) {
                sumB += srcRow[j + k][0] * kernel[k + 2];
                sumG += srcRow[j + k][1] * kernel[k + 2];
                sumR += srcRow[j + k][2] * kernel[k + 2];
            }
            
            tempRow[j][0] = sumB / 16;
            tempRow[j][1] = sumG / 16;
            tempRow[j][2] = sumR / 16;
        }
    }
    
    // Vertical pass
    for(int i = 2; i < temp.rows - 2; i++) {
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);
        
        for(int j = 2; j < temp.cols - 2; j++) {
            int sumB = 0, sumG = 0, sumR = 0;
            
            for(int k = -2; k <= 2; k++) {
                cv::Vec3b pixel = temp.at<cv::Vec3b>(i + k, j);
                sumB += pixel[0] * kernel[k + 2];
                sumG += pixel[1] * kernel[k + 2];
                sumR += pixel[2] * kernel[k + 2];
            }
            
            dstRow[j][0] = sumB / 16;
            dstRow[j][1] = sumG / 16;
            dstRow[j][2] = sumR / 16;
        }
    }
    
    return 0;
}