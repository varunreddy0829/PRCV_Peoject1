#include "customEffects.h"
#include <opencv2/opencv.hpp>
#include <cmath>
#include <iostream>

// Effect 1: Fog Effect using Depth Values
int applyFog(cv::Mat &src, cv::Mat &depth, cv::Mat &dst, float density, cv::Scalar fogColor) {
    if (src.empty() || depth.empty()) {
        std::cerr << "Error: Empty input to applyFog" << std::endl;
        return -1;
    }
    
    if (src.size() != depth.size()) {
        std::cerr << "Error: Source and depth maps must be same size" << std::endl;
        return -1;
    }
    
    dst = src.clone();
    
    // Normalize depth map to 0-1 range
    cv::Mat depthNorm;
    if (depth.type() == CV_8UC1) {
        depth.convertTo(depthNorm, CV_32F, 1.0/255.0);
    } else {
        cv::normalize(depth, depthNorm, 0, 1, cv::NORM_MINMAX, CV_32F);
    }
    
    // Apply fog effect pixel by pixel
    for (int i = 0; i < src.rows; i++) {
        for (int j = 0; j < src.cols; j++) {
            float d = depthNorm.at<float>(i, j);
            float transmission = std::exp(-d * density);
            
            cv::Vec3b pixel = src.at<cv::Vec3b>(i, j);
            
            for (int c = 0; c < 3; c++) {
                float original = pixel[c];
                float fog = fogColor[c];
                float foggy = original * transmission + fog * (1.0 - transmission);
                dst.at<cv::Vec3b>(i, j)[c] = cv::saturate_cast<uchar>(foggy);
            }
        }
    }
    
    return 0;
}

// Effect 2: Embossing Effect
int applyEmboss(cv::Mat &src, cv::Mat &dst, double direction_x, double direction_y) {
    if (src.empty()) {
        std::cerr << "Error: Empty input to applyEmboss" << std::endl;
        return -1;
    }
    
    // Convert to grayscale
    cv::Mat gray;
    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    
    // Compute Sobel gradients
    cv::Mat sobelX, sobelY;
    cv::Sobel(gray, sobelX, CV_16S, 1, 0, 3);
    cv::Sobel(gray, sobelY, CV_16S, 0, 1, 3);
    
    cv::Mat embossed = cv::Mat::zeros(src.size(), CV_8UC1);
    
    // Compute dot product with direction vector
    for (int i = 0; i < src.rows; i++) {
        for (int j = 0; j < src.cols; j++) {
            short gx = sobelX.at<short>(i, j);
            short gy = sobelY.at<short>(i, j);
            
            double dot = gx * direction_x + gy * direction_y;
            int value = 128 + static_cast<int>(dot / 4.0);
            embossed.at<uchar>(i, j) = cv::saturate_cast<uchar>(value);
        }
    }
    
    cv::cvtColor(embossed, dst, cv::COLOR_GRAY2BGR);
    return 0;
}

// Effect 3: Blur Outside Faces
int blurOutsideFaces(cv::Mat &src, cv::Mat &dst, std::vector<cv::Rect> &faces, int blurSize) {
    if (src.empty()) {
        std::cerr << "Error: Empty input to blurOutsideFaces" << std::endl;
        return -1;
    }
    
    if (blurSize % 2 == 0) {
        blurSize++;
    }
    
    // Create blurred version
    cv::Mat blurred;
    cv::GaussianBlur(src, blurred, cv::Size(blurSize, blurSize), 0);
    
    dst = blurred.clone();
    
    if (faces.empty()) {
        return 0;
    }
    
    // Copy original pixels inside face regions
    for (const auto &face : faces) {
        cv::Rect safeFace = face & cv::Rect(0, 0, src.cols, src.rows);
        
        if (safeFace.area() > 0) {
            src(safeFace).copyTo(dst(safeFace));
        }
    }
    
    return 0;
}