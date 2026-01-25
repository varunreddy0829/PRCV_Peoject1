#include <opencv2/opencv.hpp>
#include <iostream>
#include <thread>
#include <chrono>
#include "customEffects.h"

// Simple face detection function
int detectFaces(cv::Mat &frame, std::vector<cv::Rect> &faces, cv::CascadeClassifier &faceCascade) {
    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    cv::equalizeHist(gray, gray);
    
    faceCascade.detectMultiScale(gray, faces, 1.1, 3, 0, cv::Size(30, 30));
    return 0;
}

// Simple depth estimation (placeholder - returns gradient-based depth)
int estimateDepth(cv::Mat &frame, cv::Mat &depth) {
    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    
    // Simple depth approximation using blur
    cv::Mat blurred;
    cv::GaussianBlur(gray, blurred, cv::Size(21, 21), 0);
    
    cv::absdiff(gray, blurred, depth);
    cv::normalize(depth, depth, 0, 255, cv::NORM_MINMAX);
    
    // Invert so far = bright, near = dark
    depth = 255 - depth;
    
    return 0;
}

int main(int argc, char *argv[]) {
    // Use pointer like vidDisplay does
    cv::VideoCapture *capdev;
    capdev = new cv::VideoCapture(0);
    
    if(!capdev->isOpened()) {
        std::cerr << "Error: Cannot open camera" << std::endl;
        delete capdev;
        return -1;
    }
    
    // Get camera properties
    cv::Size refS((int)capdev->get(cv::CAP_PROP_FRAME_WIDTH), 
                  (int)capdev->get(cv::CAP_PROP_FRAME_HEIGHT));
    printf("Camera resolution: %d x %d\n", refS.width, refS.height);
    
    // Wait for camera to initialize (important on Mac!)
    printf("Initializing camera...\n");
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    printf("Camera ready!\n");
    
    // Load face detector
    cv::CascadeClassifier faceCascade;
    std::string cascadePath = "/opt/homebrew/share/opencv4/haarcascades/haarcascade_frontalface_default.xml";
    if (!faceCascade.load(cascadePath)) {
        std::cerr << "Warning: Could not load face cascade" << std::endl;
    }
    
    cv::Mat frame, display, depth;
    int currentEffect = 0;
    
    cv::namedWindow("Custom Effects - Task 12", 1);
    
    std::cout << "\n=== Custom Effects Demo ===" << std::endl;
    std::cout << "Press 0: Original" << std::endl;
    std::cout << "Press 1: Fog effect" << std::endl;
    std::cout << "Press 2: Emboss effect" << std::endl;
    std::cout << "Press 3: Blur outside faces" << std::endl;
    std::cout << "Press 's': Save current frame" << std::endl;
    std::cout << "Press 'q': Quit\n" << std::endl;
    
    int frameCount = 0;
    
    for(;;) {
        *capdev >> frame;
        
        if (frame.empty()) {
            printf("Frame is empty\n");
            break;
        }
        
        switch (currentEffect) {
            case 0: // Original
                display = frame.clone();
                cv::putText(display, "Original", cv::Point(10, 30),
                           cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0, 255, 0), 2);
                break;
                
            case 1: { // Fog effect
                estimateDepth(frame, depth);
                applyFog(frame, depth, display, 3.0);
                cv::putText(display, "Fog Effect", cv::Point(10, 30),
                           cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0, 255, 0), 2);
                break;
            }
                
            case 2: // Emboss effect
                applyEmboss(frame, display);
                cv::putText(display, "Emboss Effect", cv::Point(10, 30),
                           cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0, 255, 0), 2);
                break;
                
            case 3: { // Blur outside faces
                std::vector<cv::Rect> faces;
                detectFaces(frame, faces, faceCascade);
                blurOutsideFaces(frame, display, faces, 31);
                
                // Draw face rectangles
                for (const auto &face : faces) {
                    cv::rectangle(display, face, cv::Scalar(0, 255, 0), 2);
                }
                
                std::string label = "Portrait Mode (" + std::to_string(faces.size()) + " faces)";
                cv::putText(display, label, cv::Point(10, 30),
                           cv::FONT_HERSHEY_SIMPLEX, 1, cv::Scalar(0, 255, 0), 2);
                break;
            }
        }
        
        cv::imshow("Custom Effects - Task 12", display);
        
        char key = cv::waitKey(10);
        if (key == 'q') {
            break;
        } else if (key == '0') {
            currentEffect = 0;
            std::cout << "Switched to: Original" << std::endl;
        } else if (key == '1') {
            currentEffect = 1;
            std::cout << "Switched to: Fog Effect" << std::endl;
        } else if (key == '2') {
            currentEffect = 2;
            std::cout << "Switched to: Emboss Effect" << std::endl;
        } else if (key == '3') {
            currentEffect = 3;
            std::cout << "Switched to: Blur Outside Faces" << std::endl;
        } else if (key == 's') {
            std::string filename = "task12_effect" + std::to_string(currentEffect) + 
                                 "_" + std::to_string(frameCount++) + ".png";
            cv::imwrite(filename, display);
            std::cout << "Saved: " << filename << std::endl;
        }
    }
    
    delete capdev;
    cv::destroyAllWindows();
    return 0;
}