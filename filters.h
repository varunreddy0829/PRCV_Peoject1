/*
Name: Sushma Ramesh
Date: January 22, 2026
Purpose: Header file for image filter functions
*/

#ifndef FILTERS_H
#define FILTERS_H

#include "opencv2/opencv.hpp"

/**
 * Converts a color image to greyscale using a custom method.
 * This function creates a greyscale image where each channel has identical values.
 * 
 * Method: Takes only the blue channel and copies it to all three channels
 * This creates a distinctive greyscale effect different from cvtColor.
 * 
 * @param src [cv::Mat&] The source color image (BGR format)
 * @param dst [cv::Mat&] The destination greyscale image (will have 3 channels with identical values)
 * @return int Returns 0 on success, -1 on error
 */
int greyscale(cv::Mat &src, cv::Mat &dst);

#endif // FILTERS_H