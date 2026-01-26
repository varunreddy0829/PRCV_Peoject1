/*
Name: Sushma Ramesh
Date: January 25, 2026
Purpose: Implementation of custom video effects for Task 12 including fog, emboss, cartoon, and face-based filters
*/
#include "customEffects.h"
#include <opencv2/opencv.hpp>
#include <cmath>
#include <iostream>

/*
 * Effect 1: Fog Effect using Depth Values
 * 
 * Applies atmospheric fog that increases exponentially with distance
 * Uses the depth map to determine fog intensity at each pixel
 * 
 * Formula: foggy_pixel = original * transmission + fog_color * (1 - transmission)
 * where transmission = e^(-depth * density)
 * 
 * Parameters:
 *   src - source color image
 *   depth - depth map (normalized 0-255)
 *   dst - destination image
 *   density - fog density factor (higher = more fog)
 *   fogColor - color of the fog (default: light gray)
 */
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

/*
 * Effect 2: Embossing Effect
 * 
 * Creates a 3D embossed appearance using Sobel gradients
 * Takes dot product of gradient with a lighting direction
 * 
 * Steps:
 * 1. Convert to grayscale
 * 2. Compute Sobel X and Y gradients
 * 3. Take dot product with direction vector
 * 4. Offset to middle gray and convert back to color
 * 
 * Parameters:
 *   src - source color image
 *   dst - destination image
 *   direction_x - X component of emboss direction (default: 0.7071 = 45°)
 *   direction_y - Y component of emboss direction (default: 0.7071 = 45°)
 */
int applyEmboss(cv::Mat &src, cv::Mat &dst, double direction_x, double direction_y) {
    if (src.empty()) {
        std::cerr << "Error: Empty input to applyEmboss" << std::endl;
        return -1;
    }
    
    // Convert to grayscale
    cv::Mat gray;
    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    
    // Compute Sobel gradients (using signed 16-bit to preserve negative values)
    cv::Mat sobelX, sobelY;
    cv::Sobel(gray, sobelX, CV_16S, 1, 0, 3);
    cv::Sobel(gray, sobelY, CV_16S, 0, 1, 3);
    
    cv::Mat embossed = cv::Mat::zeros(src.size(), CV_8UC1);
    
    // Compute dot product with direction vector for embossing effect
    for (int i = 0; i < src.rows; i++) {
        for (int j = 0; j < src.cols; j++) {
            short gx = sobelX.at<short>(i, j);
            short gy = sobelY.at<short>(i, j);
            
            double dot = gx * direction_x + gy * direction_y;
            
            // Offset to middle gray (128) and clamp
            int value = 128 + static_cast<int>(dot / 4.0);
            embossed.at<uchar>(i, j) = cv::saturate_cast<uchar>(value);
        }
    }
    
    // Convert back to color (gray embossed effect)
    cv::cvtColor(embossed, dst, cv::COLOR_GRAY2BGR);
    
    return 0;
}

/*
 * Effect 3: Blur Outside Faces (Portrait Mode)
 * 
 * Applies strong blur to background while keeping faces sharp
 * Creates a "portrait mode" or "bokeh" effect
 * 
 * Steps:
 * 1. Blur the entire image
 * 2. Create a mask for face regions
 * 3. Copy original pixels inside face regions
 * 4. Use blurred pixels outside face regions
 * 
 * Parameters:
 *   src - source color image
 *   dst - destination image
 *   faces - vector of face rectangles from detector
 *   blurSize - size of Gaussian blur kernel (must be odd)
 */
int blurOutsideFaces(cv::Mat &src, cv::Mat &dst, std::vector<cv::Rect> &faces, int blurSize) {
    if (src.empty()) {
        std::cerr << "Error: Empty input to blurOutsideFaces" << std::endl;
        return -1;
    }
    
    // Ensure blur size is odd
    if (blurSize % 2 == 0) {
        blurSize++;
    }
    
    // Create blurred version of entire image
    cv::Mat blurred;
    cv::GaussianBlur(src, blurred, cv::Size(blurSize, blurSize), 0);
    
    // Start with blurred image
    dst = blurred.clone();
    
    // If no faces detected, return blurred image
    if (faces.empty()) {
        return 0;
    }
    
    // Copy original image pixels inside face regions
    for (const auto &face : faces) {
        // Make sure face rectangle is within image bounds
        cv::Rect safeFace = face & cv::Rect(0, 0, src.cols, src.rows);
        
        if (safeFace.area() > 0) {
            // Copy original pixels for face region
            src(safeFace).copyTo(dst(safeFace));
        }
    }
    
    return 0;
}

/*
 * Effect 4: Cartoonization Effect
 * 
 * Creates a cartoon-like appearance inspired by real-time video abstraction techniques
 * Based on "Real-Time Video Abstraction" paper by Winnemöller et al.
 * 
 * Combines:
 * 1. Bilateral filtering for color abstraction (smooths while preserving edges)
 * 2. Color quantization to reduce color palette
 * 3. Difference-of-Gaussians (DoG) edge detection
 * 4. Edge overlay for strong contours
 * 
 * Steps:
 * 1. Apply bilateral filtering multiple times for color abstraction
 * 2. Quantize colors to reduce palette (creates flat color regions)
 * 3. Detect edges using DoG (two Gaussian blurs at different scales)
 * 4. Overlay dark edges on abstracted image for cartoon outline effect
 * 
 * Parameters:
 *   src - source color image
 *   dst - destination image
 *   numBilateral - number of bilateral filter iterations (3-5 recommended, more = smoother)
 *   colorLevels - number of color quantization levels (6-10 recommended, lower = more cartoon-like)
 */
int applyCartoonization(cv::Mat &src, cv::Mat &dst, int numBilateral, int colorLevels) {
    if (src.empty()) {
        std::cerr << "Error: Empty input to applyCartoonization" << std::endl;
        return -1;
    }
    
    // Step 1: Color abstraction using bilateral filtering
    // Bilateral filter smooths colors while preserving edges
    cv::Mat abstracted = src.clone();
    for (int i = 0; i < numBilateral; i++) {
        cv::Mat temp;
        // Parameters: diameter=9, sigmaColor=75, sigmaSpace=75
        cv::bilateralFilter(abstracted, temp, 9, 75, 75);
        abstracted = temp;
    }
    
    // Step 2: Color quantization for cartoon effect
    // Reduces color palette to create flat color regions
    if (colorLevels > 0 && colorLevels < 256) {
        int bucketSize = 255 / colorLevels;
        
        for (int i = 0; i < abstracted.rows; i++) {
            for (int j = 0; j < abstracted.cols; j++) {
                cv::Vec3b &pixel = abstracted.at<cv::Vec3b>(i, j);
                
                // Quantize each color channel
                for (int c = 0; c < 3; c++) {
                    int bucket = pixel[c] / bucketSize;
                    pixel[c] = bucket * bucketSize;
                }
            }
        }
    }
    
    // Step 3: Edge detection using Difference-of-Gaussians (DoG)
    // DoG approximates Laplacian of Gaussian, good for edge detection
    cv::Mat gray, blur1, blur2, edges;
    cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
    
    // Two Gaussian blurs at different scales
    cv::GaussianBlur(gray, blur1, cv::Size(5, 5), 0);
    cv::GaussianBlur(gray, blur2, cv::Size(9, 9), 0);
    
    // Difference gives edges
    edges = blur1 - blur2;
    
    // Threshold to get strong edges only
    cv::threshold(edges, edges, 10, 255, cv::THRESH_BINARY);
    
    // Invert so edges are dark (black lines on cartoon)
    edges = 255 - edges;
    
    // Step 4: Overlay edges on abstracted image
    // Dark edges create the "cartoon outline" effect
    dst = abstracted.clone();
    for (int i = 0; i < dst.rows; i++) {
        for (int j = 0; j < dst.cols; j++) {
            if (edges.at<uchar>(i, j) < 200) {  // This is an edge pixel
                // Darken the pixel significantly to create strong outlines
                cv::Vec3b &pixel = dst.at<cv::Vec3b>(i, j);
                for (int c = 0; c < 3; c++) {
                    pixel[c] = pixel[c] * 0.3;  // Reduce to 30% for prominent edges
                }
            }
        }
    }
    
    return 0;
}