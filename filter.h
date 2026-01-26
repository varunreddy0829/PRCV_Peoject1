/*
Name: 
Date:

*/


#ifndef FILTER_H
#define FILTER_H

#include <opencv2/opencv.hpp>
#include "utils.h"

//int greyscale(cv::Mat &src, cv::Mat &dst);
int SepiaToneFilter(cv::Mat &src, cv::Mat &dst);
int blur5x5_1(cv::Mat &src, cv::Mat &dst);
cv::Mat Convolve_BGR(cv::Mat &src, cv::Mat &dst,const Filter &filter_obj);
int blur5x5_2(cv::Mat &src, cv::Mat &dst);


cv::Mat convolution_BGR_seperable_ptr(
    cv::Mat &src,
    const Filter &hFilter,
    const Filter &vFilter
);

int blurQuantize(cv::Mat &src, cv::Mat &dst, int levels);


#endif
