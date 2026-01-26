/*
Name: Sushma Ramesh
Date: January 22, 2026
Purpose: Display live video from webcam with various filters including depth-based effects
*/

#include <cstdio>
#include <cstring>
#include <string>
#include <filesystem>
#include <iostream>
#include <thread>
#include <chrono>
#include "opencv2/opencv.hpp"
#include "filters.h"
#include "DA2Network.hpp"

// Function Prototypes
void saveUniqueImage(const cv::Mat& frame);

int main(int argc, char *argv[]) {
    cv::VideoCapture *capdev;
    
    // Open the video device
    capdev = new cv::VideoCapture(1);
    
    if(!capdev->isOpened()) {
        printf("Unable to open video device\n");
        return(-1);
    }
    
    cv::Size refS((int)capdev->get(cv::CAP_PROP_FRAME_WIDTH), 
                  (int)capdev->get(cv::CAP_PROP_FRAME_HEIGHT));
    printf("Expected size: %d %d\n", refS.width, refS.height);
    
    printf("Initializing camera...\n");
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    printf("Camera ready!\n");
    
    // Initialize Depth Anything V2 network
    printf("Loading Depth Anything V2 model...\n");
    DA2Network depthNet("model_fp16.onnx");
    printf("Depth model loaded!\n");
    
    cv::namedWindow("Video", 1);
    cv::Mat frame;
    cv::Mat displayFrame;
    cv::Mat sobelX, sobelY;
    cv::Mat depthMap;
    
    // Display modes
    enum DisplayMode { 
        COLOR, 
        GREYSCALE_CVTCOLOR, 
        GREYSCALE_CUSTOM, 
        BLUR,
        SOBEL_X,
        SOBEL_Y,
        MAGNITUDE,
        DEPTH_COLORMAP
    };
    DisplayMode currentMode = COLOR;
    
    printf("\nControls:\n");
    printf("  q - Quit\n");
    printf("  s - Save current frame\n");
    printf("  c - Color mode\n");
    printf("  g - cvtColor greyscale\n");
    printf("  h - Custom greyscale\n");
    printf("  b - Blur (5x5)\n");
    printf("  x - Sobel X\n");
    printf("  y - Sobel Y\n");
    printf("  m - Gradient Magnitude\n");
    printf("  d - Depth Colormap (creative filter!)\n\n");
    
    for(;;) {
        *capdev >> frame;
        
        if(frame.empty()) {
            printf("frame is empty\n");
            break;
        }
        
        // Process frame based on current mode
        switch(currentMode) {
            case COLOR:
                displayFrame = frame.clone();
                break;
                
            case GREYSCALE_CVTCOLOR:
                cv::cvtColor(frame, displayFrame, cv::COLOR_BGR2GRAY);
                break;
                
            case GREYSCALE_CUSTOM:
                greyscale(frame, displayFrame);
                break;
                
            case BLUR:
                blur5x5_2(frame, displayFrame);
                break;
                
            case SOBEL_X:
                sobelX3x3(frame, sobelX);
                cv::convertScaleAbs(sobelX, displayFrame);
                break;
                
            case SOBEL_Y:
                sobelY3x3(frame, sobelY);
                cv::convertScaleAbs(sobelY, displayFrame);
                break;
                
            case MAGNITUDE:
                sobelX3x3(frame, sobelX);
                sobelY3x3(frame, sobelY);
                magnitude(sobelX, sobelY, displayFrame);
                break;
                
            case DEPTH_COLORMAP:
                {
                    // Resize for speed (reduce by half)
                    cv::Mat resized;
                    cv::resize(frame, resized, cv::Size(), 0.5, 0.5);
                    
                    // Calculate scale factor for network input
                    float scale_factor = 256.0 / resized.rows;
                    
                    // Set input and run depth network
                    depthNet.set_input(resized, scale_factor);
                    depthNet.run_network(depthMap, resized.size());
                    
                    // Apply colormap (JET: red=close, blue=far)
                    cv::Mat colorMapped;
                    cv::applyColorMap(depthMap, colorMapped, cv::COLORMAP_JET);
                    
                    // Resize back to original size for display
                    cv::resize(colorMapped, displayFrame, frame.size());
                }
                break;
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
            currentMode = COLOR;
            printf("Mode: Color\n");
        }
        else if(key == 'g') {
            currentMode = GREYSCALE_CVTCOLOR;
            printf("Mode: cvtColor Greyscale\n");
        }
        else if(key == 'h') {
            currentMode = GREYSCALE_CUSTOM;
            printf("Mode: Custom Greyscale\n");
        }
        else if(key == 'b') {
            currentMode = BLUR;
            printf("Mode: Blur\n");
        }
        else if(key == 'x') {
            currentMode = SOBEL_X;
            printf("Mode: Sobel X\n");
        }
        else if(key == 'y') {
            currentMode = SOBEL_Y;
            printf("Mode: Sobel Y\n");
        }
        else if(key == 'm') {
            currentMode = MAGNITUDE;
            printf("Mode: Gradient Magnitude\n");
        }
        else if(key == 'd') {
            currentMode = DEPTH_COLORMAP;
            printf("Mode: Depth Colormap (Creative Filter!)\n");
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
    } while (std::filesystem::exists(filename));
    
    bool isSaved = cv::imwrite(filename, frame);
    
    if (isSaved) {
        std::cout << "Saved " << filename << std::endl;
    } else {
        std::cerr << "Failed to save image\n";
    }
}