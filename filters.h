/*
Name: Varun Reddy Patlolla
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

/**
 * Apply 5x5 Gaussian blur filter using naive implementation.
 * Uses integer approximation of Gaussian kernel with nested loops.
 * Does not modify outer 2 rows and columns.
 * 
 * @param src [cv::Mat&] Source color image
 * @param dst [cv::Mat&] Destination blurred image
 * @return int Returns 0 on success
 */
int blur5x5_1(cv::Mat &src, cv::Mat &dst);

/**
 * Apply 5x5 Gaussian blur filter using separable filter optimization.
 * Faster than blur5x5_1 by using separable 1x5 filters.
 * Does not modify outer 2 rows and columns.
 * 
 * @param src [cv::Mat&] Source color image
 * @param dst [cv::Mat&] Destination blurred image
 * @return int Returns 0 on success
 */
int blur5x5_2(cv::Mat &src, cv::Mat &dst);

/**
 * Apply 3x3 Sobel X filter (horizontal gradients, positive right).
 * Output is 16-bit signed short (CV_16SC3) to handle negative values.
 * 
 * @param src [cv::Mat&] Source color image
 * @param dst [cv::Mat&] Destination gradient image (16SC3)
 * @return int Returns 0 on success
 */
int sobelX3x3(cv::Mat &src, cv::Mat &dst);

/**
 * Apply 3x3 Sobel Y filter (vertical gradients, positive up).
 * Output is 16-bit signed short (CV_16SC3) to handle negative values.
 * 
 * @param src [cv::Mat&] Source color image
 * @param dst [cv::Mat&] Destination gradient image (16SC3)
 * @return int Returns 0 on success
 */
int sobelY3x3(cv::Mat &src, cv::Mat &dst);

/**
 * Calculate gradient magnitude from Sobel X and Y images.
 * Magnitude = sqrt(sx*sx + sy*sy) using Euclidean distance.
 * 
 * @param sx [cv::Mat&] Sobel X gradient image (16SC3)
 * @param sy [cv::Mat&] Sobel Y gradient image (16SC3)
 * @param dst [cv::Mat&] Destination magnitude image (8UC3)
 * @return int Returns 0 on success
 */
int magnitude(cv::Mat &sx, cv::Mat &sy, cv::Mat &dst);

#endif // FILTERS_H