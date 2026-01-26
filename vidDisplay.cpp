/*
Name: Sushma Ramesh
Date: January 22, 2026
Purpose: Display live video from webcam with filters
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

// Function Prototypes
void saveUniqueImage(const cv::Mat& frame);

int main(int argc, char *argv[]) {
    cv::VideoCapture *capdev;
    
    // Open video device - using camera index 1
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
    
    cv::namedWindow("Video", 1);
    cv::Mat frame;
    cv::Mat displayFrame;
    
    // State variables for different display modes
    enum DisplayMode { COLOR, GREYSCALE_CVTCOLOR, GREYSCALE_CUSTOM, SEPIA, BLUR };
    DisplayMode currentMode = COLOR;
    
    printf("\nControls:\n");
    printf("  q - Quit\n");
    printf("  s - Save current frame\n");
    printf("  c - Return to color mode\n");
    printf("  g - cvtColor greyscale\n");
    printf("  h - Custom greyscale\n");
    printf("  p - Sepia tone (Task 3)\n");
    printf("  b - Blur filter (Task 4)\n\n");
    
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
                cv::cvtColor(displayFrame, displayFrame, cv::COLOR_GRAY2BGR);
                break;
                
            case GREYSCALE_CUSTOM:
                greyscale(frame, displayFrame);
                break;
                
            case SEPIA:
                sepiaTone(frame, displayFrame);
                break;
                
            case BLUR:
                blur5x5_2(frame, displayFrame);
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
        else if(key == 'p') {
            currentMode = SEPIA;
            printf("Mode: Sepia Tone (Task 3)\n");
        }
        else if(key == 'b') {
            currentMode = BLUR;
            printf("Mode: Blur Filter (Task 4)\n");
        }
    }
    
    delete capdev;
    return(0);
}

/**
 * Saves the image frame to the directory with a unique filename.
 */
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