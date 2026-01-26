/*
Name: Sushma Ramesh
Date: January 25, 2026
Purpose: Display live video from webcam with custom effects for Task 12
*/

#include <cstdio>
#include <cstring>
#include <string>
#include <fstream>
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <cmath>
#include "opencv2/opencv.hpp"
#include "filters.h"
#include "customEffects.h"

// Function Prototypes
void saveUniqueImage(const cv::Mat& frame);

int main(int argc, char *argv[]) {
    cv::VideoCapture *capdev;
    
    // Try camera 0 first, then 1
    capdev = new cv::VideoCapture(1);
    if(!capdev->isOpened()) {
        printf("Camera 0 failed, trying camera 1...\n");
        delete capdev;
        capdev = new cv::VideoCapture(1);
    }
    
    if(!capdev->isOpened()) {
        printf("Unable to open any video device\n");
        return(-1);
    }
    
    cv::Size refS((int)capdev->get(cv::CAP_PROP_FRAME_WIDTH), 
                  (int)capdev->get(cv::CAP_PROP_FRAME_HEIGHT));
    printf("Expected size: %d %d\n", refS.width, refS.height);
    
    printf("Initializing camera...\n");
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    printf("Camera ready!\n");
    
    cv::namedWindow("Video", 1);
    cv::Mat frame;
    cv::Mat displayFrame;
    int mode = 0;
    int frameCounter = 0;
    
    printf("\n=== TASK 12: THREE REQUIRED EFFECTS ===\n");
    printf("  1 - High Contrast Enhancement (pixel-wise)\n");
    printf("  2 - Strong Emboss 3D (area computation with Sobel)\n");
    printf("  3 - Dynamic Fog Effect (uses depth values)\n");
    printf("\n=== EXTENSIONS (For A+ Grade) ===\n");
    printf("  4 - Cartoon Effect (bilateral + edges)\n");
    printf("  5 - Glitch Art Effect (RGB displacement)\n");
    printf("  6 - Psychedelic Rainbow (animated color shift)\n");
    printf("  7 - Neon Glow Edges (vibrant animation-style)\n");
    printf("\n=== CONTROLS ===\n");
    printf("  c - Original color\n");
    printf("  s - Save frame\n");
    printf("  q - Quit\n\n");
    
    for(;;) {
        *capdev >> frame;
        
        if(frame.empty()) {
            printf("frame is empty\n");
            break;
        }
        
        frameCounter++;
        
        // Process frame based on current mode
        switch(mode) {
            case 0: // Original
                displayFrame = frame.clone();
                break;
                
            case 1: { // Effect 1: ENHANCED High Contrast + Saturation (MORE VISIBLE)
                cv::Mat hsv;
                cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);
                
                for(int i = 0; i < hsv.rows; i++) {
                    for(int j = 0; j < hsv.cols; j++) {
                        cv::Vec3b &pixel = hsv.at<cv::Vec3b>(i, j);
                        
                        // EXTREME saturation boost for dramatic effect
                        int s = (int)(pixel[1] * 2.5);  // Increased from 1.8 to 2.5
                        pixel[1] = std::min(255, s);
                        
                        // STRONG contrast and brightness
                        int v = (int)((pixel[2] - 128) * 2.0 + 128 + 50);  // Increased multiplier and offset
                        pixel[2] = std::max(0, std::min(255, v));
                        
                        // Optional: slight hue shift for extra pop
                        pixel[0] = (pixel[0] + 10) % 180;
                    }
                }
                
                cv::cvtColor(hsv, displayFrame, cv::COLOR_HSV2BGR);
                break;
            }


                
            case 2: { // Effect 2: Strong Emboss
                cv::Mat sobelX, sobelY;
                sobelX3x3(frame, sobelX);
                sobelY3x3(frame, sobelY);
                
                cv::Mat emboss16S = cv::Mat::zeros(frame.size(), CV_16SC3);
                for(int i = 0; i < sobelX.rows; i++) {
                    for(int j = 0; j < sobelX.cols; j++) {
                        for(int c = 0; c < 3; c++) {
                            short sx = sobelX.at<cv::Vec3s>(i, j)[c];
                            short sy = sobelY.at<cv::Vec3s>(i, j)[c];
                            emboss16S.at<cv::Vec3s>(i, j)[c] = (sx + sy) / 2;
                        }
                    }
                }
                
                cv::Mat gray;
                cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
                cv::cvtColor(gray, displayFrame, cv::COLOR_GRAY2BGR);
                
                for(int i = 0; i < displayFrame.rows; i++) {
                    for(int j = 0; j < displayFrame.cols; j++) {
                        for(int c = 0; c < 3; c++) {
                            int base = displayFrame.at<cv::Vec3b>(i,j)[c];
                            int embossVal = emboss16S.at<cv::Vec3s>(i,j)[c];
                            int result = base + embossVal * 3 + 128;
                            displayFrame.at<cv::Vec3b>(i,j)[c] = std::max(0, std::min(255, result));
                        }
                    }
                }
                break;
            }
                
            case 3: { // Effect 3: STRONG Dynamic Fog (MORE VISIBLE)
                cv::Mat fakeDepth = cv::Mat::zeros(frame.size(), CV_8UC1);
                int centerX = frame.cols / 2;
                int centerY = frame.rows / 2;
                float maxDist = sqrt(pow(centerX, 2) + pow(centerY, 2));
                
                // Create more aggressive depth gradient
                for(int i = 0; i < fakeDepth.rows; i++) {
                    for(int j = 0; j < fakeDepth.cols; j++) {
                        float dist = sqrt(pow(j - centerX, 2) + pow(i - centerY, 2));
                        // Amplify depth differences
                        float depthVal = pow(dist / maxDist, 0.7) * 255;  // Power < 1 increases contrast
                        fakeDepth.at<uchar>(i, j) = std::min(255, (int)depthVal);
                    }
                }
                
                // Apply HEAVY fog with stronger density
                applyFog(frame, fakeDepth, displayFrame, 1.2, cv::Scalar(180, 190, 220));  // Increased density from 0.85 to 1.2, darker fog color
                break;
            }
                
            case 4: // Extension 1: Cartoon
                applyCartoonization(frame, displayFrame, 2, 6);
                break;
                
            case 5: { // Extension 2: Glitch Art
                displayFrame = frame.clone();
                
                cv::Mat channels[3];
                cv::split(displayFrame, channels);
                
                int shiftAmount = 5 + (frameCounter % 10);
                
                cv::Mat redShifted = cv::Mat::zeros(displayFrame.size(), CV_8UC1);
                if(shiftAmount < displayFrame.cols) {
                    channels[2](cv::Rect(0, 0, displayFrame.cols - shiftAmount, displayFrame.rows))
                        .copyTo(redShifted(cv::Rect(shiftAmount, 0, displayFrame.cols - shiftAmount, displayFrame.rows)));
                }
                
                cv::Mat blueShifted = cv::Mat::zeros(displayFrame.size(), CV_8UC1);
                if(shiftAmount < displayFrame.cols) {
                    channels[0](cv::Rect(shiftAmount, 0, displayFrame.cols - shiftAmount, displayFrame.rows))
                        .copyTo(blueShifted(cv::Rect(0, 0, displayFrame.cols - shiftAmount, displayFrame.rows)));
                }
                
                channels[2] = redShifted;
                channels[0] = blueShifted;
                cv::merge(channels, 3, displayFrame);
                
                if(frameCounter % 15 < 5) {
                    for(int i = 0; i < 5; i++) {
                        int glitchY = rand() % displayFrame.rows;
                        int glitchHeight = 2 + rand() % 8;
                        
                        if(glitchY + glitchHeight < displayFrame.rows) {
                            int glitchShift = 10 + rand() % 30;
                            if(glitchShift < displayFrame.cols) {
                                cv::Mat glitchSection = displayFrame(cv::Rect(0, glitchY, displayFrame.cols - glitchShift, glitchHeight)).clone();
                                glitchSection.copyTo(displayFrame(cv::Rect(glitchShift, glitchY, displayFrame.cols - glitchShift, glitchHeight)));
                            }
                        }
                    }
                }
                
                for(int i = 0; i < displayFrame.rows; i += 3) {
                    cv::line(displayFrame, cv::Point(0, i), cv::Point(displayFrame.cols, i), 
                            cv::Scalar(0, 0, 0), 1);
                }
                
                if(frameCounter % 20 < 8) {
                    for(int i = 0; i < 100; i++) {
                        int x = rand() % displayFrame.cols;
                        int y = rand() % displayFrame.rows;
                        displayFrame.at<cv::Vec3b>(y, x) = cv::Vec3b(rand() % 256, rand() % 256, rand() % 256);
                    }
                }
                break;
            }
                
            case 6: { // Extension 3: PSYCHEDELIC RAINBOW (SUPER COLORFUL)
                cv::Mat hsv;
                cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);
                
                float hueShift = (frameCounter * 2) % 180;
                
                for(int i = 0; i < hsv.rows; i++) {
                    for(int j = 0; j < hsv.cols; j++) {
                        cv::Vec3b &pixel = hsv.at<cv::Vec3b>(i, j);
                        
                        // Animated rainbow hue shift
                        int newHue = ((int)pixel[0] + (int)hueShift) % 180;
                        pixel[0] = newHue;
                        
                        // Maximum saturation for vibrant colors
                        pixel[1] = 255;
                        
                        // Boost brightness
                        int v = (int)(pixel[2] * 1.3);
                        pixel[2] = std::min(255, v);
                    }
                }
                
                cv::cvtColor(hsv, displayFrame, cv::COLOR_HSV2BGR);
                
                // Animated pulsing overlay
                float pulse = (sin(frameCounter * 0.1f) + 1.0f) / 2.0f;
                for(int i = 0; i < displayFrame.rows; i++) {
                    for(int j = 0; j < displayFrame.cols; j++) {
                        cv::Vec3b &pixel = displayFrame.at<cv::Vec3b>(i, j);
                        pixel[0] = std::min(255, (int)(pixel[0] * (1 + pulse * 0.3)));
                        pixel[1] = std::min(255, (int)(pixel[1] * (1 + pulse * 0.2)));
                        pixel[2] = std::min(255, (int)(pixel[2] * (1 + pulse * 0.4)));
                    }
                }
                break;
            }
                
            case 7: { // Extension 4: NEON GLOW EDGES (ANIMATION STYLE)
                cv::Mat sobelX, sobelY, edges;
                sobelX3x3(frame, sobelX);
                sobelY3x3(frame, sobelY);
                magnitude(sobelX, sobelY, edges);
                
                cv::Mat edgeGray;
                cv::cvtColor(edges, edgeGray, cv::COLOR_BGR2GRAY);
                cv::threshold(edgeGray, edgeGray, 50, 255, cv::THRESH_BINARY);
                
                // Darken and saturate base
                cv::Mat hsv;
                cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);
                for(int i = 0; i < hsv.rows; i++) {
                    for(int j = 0; j < hsv.cols; j++) {
                        int s = (int)(hsv.at<cv::Vec3b>(i, j)[1] * 1.5);
                        hsv.at<cv::Vec3b>(i, j)[1] = std::min(255, s);
                        int v = (int)(hsv.at<cv::Vec3b>(i, j)[2] * 0.6);
                        hsv.at<cv::Vec3b>(i, j)[2] = v;
                    }
                }
                cv::cvtColor(hsv, displayFrame, cv::COLOR_HSV2BGR);
                
                // Animated rainbow neon glow
                float colorPhase = ((frameCounter * 3) % 360) / 360.0f;
                for(int i = 1; i < edgeGray.rows - 1; i++) {
                    for(int j = 1; j < edgeGray.cols - 1; j++) {
                        if(edgeGray.at<uchar>(i, j) > 128) {
                            float hue = fmod((colorPhase * 360.0f + i * 0.5f + j * 0.5f), 360.0f);
                            cv::Mat hsvColor(1, 1, CV_8UC3, cv::Scalar((int)(hue/2), 255, 255));
                            cv::Mat bgrColor;
                            cv::cvtColor(hsvColor, bgrColor, cv::COLOR_HSV2BGR);
                            
                            cv::Vec3b neonColor = bgrColor.at<cv::Vec3b>(0, 0);
                            
                            // Glow effect around edges
                            for(int dy = -2; dy <= 2; dy++) {
                                for(int dx = -2; dx <= 2; dx++) {
                                    int ni = i + dy;
                                    int nj = j + dx;
                                    if(ni >= 0 && ni < displayFrame.rows && nj >= 0 && nj < displayFrame.cols) {
                                        float dist = sqrt(dx*dx + dy*dy);
                                        float glow = std::max(0.0f, 1.0f - dist / 3.0f);
                                        
                                        for(int c = 0; c < 3; c++) {
                                            int val = displayFrame.at<cv::Vec3b>(ni, nj)[c] + (int)(neonColor[c] * glow);
                                            displayFrame.at<cv::Vec3b>(ni, nj)[c] = std::min(255, val);
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                break;
            }
        }
        
        cv::imshow("Video", displayFrame);
        
        char key = cv::waitKey(10);
        
        if(key == 'q') {
            break;
        }
        else if(key == 's') {
            saveUniqueImage(displayFrame);
        }
        else if(key == 'c') {
            mode = 0;
            printf("Mode: Original\n");
        }
        else if(key == '1') {
            mode = 1;
            printf("Mode: High Contrast Enhancement\n");
        }
        else if(key == '2') {
            mode = 2;
            printf("Mode: Strong Emboss 3D\n");
        }
        else if(key == '3') {
            mode = 3;
            printf("Mode: Dynamic Fog\n");
        }
        else if(key == '4') {
            mode = 4;
            frameCounter = 0;
            printf("Mode: Cartoon Effect (EXTENSION)\n");
        }
        else if(key == '5') {
            mode = 5;
            frameCounter = 0;
            printf("Mode: Glitch Art (EXTENSION)\n");
        }
        else if(key == '6') {
            mode = 6;
            frameCounter = 0;
            printf("Mode: Psychedelic Rainbow (EXTENSION)\n");
        }
        else if(key == '7') {
            mode = 7;
            frameCounter = 0;
            printf("Mode: Neon Glow Edges (EXTENSION)\n");
        }
    }
    
    delete capdev;
    return(0);
}

void saveUniqueImage(const cv::Mat& frame) {
    int counter = 0;
    std::string filename;
    
    do {
        filename = "capture_" + std::to_string(counter) + ".png";
        counter++;
    } while (std::ifstream(filename.c_str()));
    
    bool isSaved = cv::imwrite(filename, frame);
    
    if (isSaved) {
        std::cout << "Saved " << filename << std::endl;
    } else {
        std::cerr << "Failed to save image\n";
    }
}