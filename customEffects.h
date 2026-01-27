/*
Name: Sushma Ramesh, Varun Reddy Patlolla
Date: January 25, 2026
Purpose: Header file declaring custom effect function prototypes for Task 12
*/
#ifndef CUSTOM_EFFECTS_H
#define CUSTOM_EFFECTS_H

#include <opencv2/opencv.hpp>
#include <vector>

// Effect 1: Fog effect using depth values
int applyFog(cv::Mat &src, cv::Mat &depth, cv::Mat &dst, float density = 0.5,
             cv::Scalar fogColor = cv::Scalar(200, 200, 200));

// Effect 2: Embossing effect using Sobel filters
int applyEmboss(cv::Mat &src, cv::Mat &dst, double direction_x = 0.7071,
                double direction_y = 0.7071);

// Effect 3: Blur everything except detected faces
int blurOutsideFaces(cv::Mat &src, cv::Mat &dst, std::vector<cv::Rect> &faces,
                     int blurSize = 21);

// Effect 4: Cartoonization effect with bilateral filtering, quantization, and
// edge overlay
int applyCartoonization(cv::Mat &src, cv::Mat &dst, int numBilateral = 3,
                        int colorLevels = 8);

#endif