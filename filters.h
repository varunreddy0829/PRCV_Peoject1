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
 */
int greyscale(cv::Mat &src, cv::Mat &dst);

/**
 * Applies a sepia tone filter to create an antique photo effect.
 */
int sepiaTone(cv::Mat &src, cv::Mat &dst);

/**
 * Naive 5x5 Gaussian blur implementation using nested loops.
 */
int blur5x5_1(cv::Mat &src, cv::Mat &dst);

/**
 * Optimized 5x5 Gaussian blur using separable filters.
 */
int blur5x5_2(cv::Mat &src, cv::Mat &dst);

#endif // FILTERS_H