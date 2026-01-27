/*
Name(s): Varun Reddy Patlolla, Sushma Ramesh
Date: 2026-01-25

Description: A header file that contains function prototypes for various image
filters.
*/

#ifndef FILTERS_H
#define FILTERS_H

#include "utils.h"
#include <opencv2/opencv.hpp>

// int greyscale(cv::Mat &src, cv::Mat &dst);
int greyscale(cv::Mat &src, cv::Mat &dst);

int SepiaToneFilter(cv::Mat &src, cv::Mat &dst);
int blur5x5_1(cv::Mat &src, cv::Mat &dst);
cv::Mat Convolve_BGR(cv::Mat &src, cv::Mat &dst, const Filter &filter_obj);
int blur5x5_2(cv::Mat &src, cv::Mat &dst);

cv::Mat convolution_BGR_seperable_ptr(cv::Mat &src, const Filter &hFilter,
                                      const Filter &vFilter);

int sobelX3x3(cv::Mat &src, cv::Mat &dst);
int sobelY3x3(cv::Mat &src, cv::Mat &dst);

int magnitude(cv::Mat &sx, cv::Mat &sy, cv::Mat &dst);

int blurQuantize(cv::Mat &src, cv::Mat &dst, int levels);

#endif
