/*
Name: Sushma Ramesh
Date: January 22, 2026
Purpose: Implementation of image filter functions
*/

#include "filters.h"
#include <cstdio>

/**
 * Converts a color image to greyscale using a custom method.
 * 
 * This implementation uses the blue channel exclusively and copies it to all three channels.
 * This creates a unique greyscale effect that differs from OpenCV's cvtColor because:
 * - cvtColor uses weighted average: 0.299*R + 0.587*G + 0.114*B
 * - This method uses only Blue channel: B = B, G = B, R = B
 * 
 * The result will appear different because:
 * - Blue objects will appear brighter
 * - Red/Yellow objects will appear darker
 * - Overall contrast may differ from standard greyscale
 * 
 * @param src [cv::Mat&] The source color image (BGR format)
 * @param dst [cv::Mat&] The destination greyscale image
 * @return int Returns 0 on success, -1 on error
 */
int greyscale(cv::Mat &src, cv::Mat &dst) {
    // Check if source image is valid
    if(src.empty()) {
        printf("Error: Source image is empty\n");
        return -1;
    }
    
    // Create destination image with same size and type as source
    dst.create(src.size(), src.type());
    
    // Access individual pixels
    for(int i = 0; i < src.rows; i++) {
        // Get pointers to the current row in source and destination
        cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
        cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);
        
        for(int j = 0; j < src.cols; j++) {
            // Get the blue channel value (OpenCV uses BGR format)
            unsigned char blueValue = srcRow[j][0];  // [0] is Blue channel
            
            // Set all three channels to the blue value
            dstRow[j][0] = blueValue;  // Blue
            dstRow[j][1] = blueValue;  // Green
            dstRow[j][2] = blueValue;  // Red
        }
    }
    
    return 0;
}