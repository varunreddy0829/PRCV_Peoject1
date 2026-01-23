/*
Name: Varun Reddy Patlolla
Date: January 22, 2026
Purpose: Display live video from webcam with options to:
         - Save frames (press 's')
         - Display greyscale using cvtColor (press 'g')
         - Display alternative greyscale (press 'h')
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
    
    // Open the video device
    capdev = new cv::VideoCapture(0);
    
    // Check if the video device is opened or not
    if(!capdev->isOpened()) {
        printf("Unable to open video device\n");
        return(-1);
    }
    
    // Get some properties of the image
    cv::Size refS((int)capdev->get(cv::CAP_PROP_FRAME_WIDTH), 
                  (int)capdev->get(cv::CAP_PROP_FRAME_HEIGHT));
    printf("Expected size: %d %d\n", refS.width, refS.height);
    
    // Give camera time to warm up
    printf("Initializing camera...\n");
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    printf("Camera ready!\n");
    
    cv::namedWindow("Video", 1);
    cv::Mat frame;
    cv::Mat displayFrame;
    
    // State variables for different display modes
    enum DisplayMode { COLOR, GREYSCALE_CVTCOLOR, GREYSCALE_CUSTOM };
    DisplayMode currentMode = COLOR;
    
    printf("\nControls:\n");
    printf("  q - Quit\n");
    printf("  s - Save current frame\n");
    printf("  g - Toggle cvtColor greyscale\n");
    printf("  h - Toggle custom greyscale\n");
    printf("  c - Return to color mode\n\n");
    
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
                // Task 3: Use OpenCV's cvtColor function
                cv::cvtColor(frame, displayFrame, cv::COLOR_BGR2GRAY);
                break;
                
            case GREYSCALE_CUSTOM:
                // Task 4: Use custom greyscale function
                greyscale(frame, displayFrame);
                break;
        }
        
        cv::imshow("Video", displayFrame);
        
        // See if there is a waiting keystroke
        char key = cv::waitKey(10);
        
        if(key == 'q') {
            break;
        }
        else if(key == 's') {
            saveUniqueImage(displayFrame);
        }
        else if(key == 'g') {
            currentMode = GREYSCALE_CVTCOLOR;
            printf("Mode: cvtColor Greyscale\n");
        }
        else if(key == 'h') {
            currentMode = GREYSCALE_CUSTOM;
            printf("Mode: Custom Greyscale\n");
        }
        else if(key == 'c') {
            currentMode = COLOR;
            printf("Mode: Color\n");
        }
    }
    
    delete capdev;
    return(0);
}

/**
 * The 'saveUniqueImage' function saves the image frame to the directory with a unique filename.
 * The filename pattern is "capture_<number>.png", where number increments to avoid overwriting existing files
 * 
 * The function automatically finds the next available filename to save the image.
 * 
 * @param frame [const cv::Mat&] The image to save (an OpenCV matrix, constant reference)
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