#include <opencv2/opencv.hpp>
#include <iostream>
#include <thread>
#include <chrono>
#include <cmath>
#include "customEffects.h"

// Parameter values for each effect
int fogDensity = 30;          // Effect 1: Fog (0-100)
int embossAngle = 45;         // Effect 2: Emboss angle (0-360)
int blurStrength = 31;        // Effect 3: Portrait blur (5-51)
int cartoonBilateral = 3;     // Effect 4: Cartoon bilateral iterations (1-5)
int cartoonColors = 8;        // Effect 4: Cartoon color levels (4-12)

int detectFaces(cv::Mat &frame, std::vector<cv::Rect> &faces, cv::CascadeClassifier &faceCascade) {
    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    cv::equalizeHist(gray, gray);
    faceCascade.detectMultiScale(gray, faces, 1.1, 3, 0, cv::Size(30, 30));
    return 0;
}

int estimateDepth(cv::Mat &frame, cv::Mat &depth) {
    cv::Mat gray;
    cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    cv::Mat blurred;
    cv::GaussianBlur(gray, blurred, cv::Size(21, 21), 0);
    cv::absdiff(gray, blurred, depth);
    cv::normalize(depth, depth, 0, 255, cv::NORM_MINMAX);
    depth = 255 - depth;
    return 0;
}

int main(int argc, char *argv[]) {
    cv::VideoCapture *capdev = new cv::VideoCapture(0);
    
    if(!capdev->isOpened()) {
        std::cerr << "Error: Cannot open camera" << std::endl;
        delete capdev;
        return -1;
    }
    
    printf("Initializing camera...\n");
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    printf("Camera ready!\n");
    
    cv::CascadeClassifier faceCascade;
    std::string cascadePath = "/opt/homebrew/share/opencv4/haarcascades/haarcascade_frontalface_default.xml";
    faceCascade.load(cascadePath);
    
    int currentEffect = 0;
    int frameCount = 0;
    
    cv::namedWindow("Custom Effects - Task 12", cv::WINDOW_AUTOSIZE);
    
    std::cout << "\n╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║     Custom Video Effects with Real-Time Control           ║" << std::endl;
    std::cout << "║     Task 12 Extension: Interactive Parameters             ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
    std::cout << "\nEFFECT SELECTION:" << std::endl;
    std::cout << "  [0] Original" << std::endl;
    std::cout << "  [1] Fog Effect (depth-based atmospheric fog)" << std::endl;
    std::cout << "  [2] Emboss Effect (3D relief with adjustable light)" << std::endl;
    std::cout << "  [3] Portrait Mode (blur background, keep faces sharp)" << std::endl;
    std::cout << "  [4] Cartoonization (bilateral filter + edge overlay)" << std::endl;
    std::cout << "\nPARAMETER CONTROLS:" << std::endl;
    std::cout << "  [+/-] or [↑/↓]  Adjust primary parameter" << std::endl;
    std::cout << "  [w/s]           Fine adjustment" << std::endl;
    std::cout << "  [a/d]           Adjust secondary parameter (cartoon only)" << std::endl;
    std::cout << "\nOTHER:" << std::endl;
    std::cout << "  [SPACE]  Save current frame" << std::endl;
    std::cout << "  [q]      Quit\n" << std::endl;
    
    cv::Mat frame, display, depth;
    
    while(true) {
        *capdev >> frame;
        if (frame.empty()) break;
        
        // Ensure blur is odd and >= 5
        if (blurStrength < 5) blurStrength = 5;
        if (blurStrength % 2 == 0) blurStrength++;
        
        // Clamp cartoon parameters
        if (cartoonBilateral < 1) cartoonBilateral = 1;
        if (cartoonBilateral > 5) cartoonBilateral = 5;
        if (cartoonColors < 4) cartoonColors = 4;
        if (cartoonColors > 12) cartoonColors = 12;
        
        // Apply current effect
        switch(currentEffect) {
            case 0: // Original
                display = frame.clone();
                cv::putText(display, "Original - Press 1-4 for effects", 
                           cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0,255,0), 2);
                break;
                
            case 1: { // Fog Effect
                estimateDepth(frame, depth);
                float density = fogDensity / 10.0f;
                applyFog(frame, depth, display, density);
                
                std::string txt = "Fog Effect (Density: " + std::to_string(density).substr(0,4) + ")";
                cv::putText(display, txt, cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0,255,255), 2);
                cv::putText(display, "Press +/- to adjust density", 
                           cv::Point(10, 60), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255,255,0), 1);
                break;
            }
                
            case 2: { // Emboss Effect
                double rad = embossAngle * M_PI / 180.0;
                applyEmboss(frame, display, cos(rad), sin(rad));
                
                std::string txt = "Emboss Effect (Light Angle: " + std::to_string(embossAngle) + " deg)";
                cv::putText(display, txt, cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0,255,255), 2);
                cv::putText(display, "Press +/- to adjust light direction", 
                           cv::Point(10, 60), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255,255,0), 1);
                break;
            }
                
            case 3: { // Portrait Mode
                std::vector<cv::Rect> faces;
                detectFaces(frame, faces, faceCascade);
                blurOutsideFaces(frame, display, faces, blurStrength);
                
                for (auto &f : faces) cv::rectangle(display, f, cv::Scalar(0,255,0), 2);
                
                std::string txt = "Portrait Mode (" + std::to_string(faces.size()) + 
                                " faces, Blur: " + std::to_string(blurStrength) + ")";
                cv::putText(display, txt, cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 0.7, cv::Scalar(0,255,255), 2);
                cv::putText(display, "Press +/- to adjust background blur", 
                           cv::Point(10, 60), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255,255,0), 1);
                break;
            }
                
            case 4: { // Cartoonization
                applyCartoonization(frame, display, cartoonBilateral, cartoonColors);
                
                std::string txt = "Cartoon Effect (Smoothing: " + std::to_string(cartoonBilateral) + 
                                ", Colors: " + std::to_string(cartoonColors) + ")";
                cv::putText(display, txt, cv::Point(10, 30), cv::FONT_HERSHEY_SIMPLEX, 0.6, cv::Scalar(0,255,255), 2);
                cv::putText(display, "+/- = smoothing, a/d = color levels", 
                           cv::Point(10, 60), cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255,255,0), 1);
                break;
            }
        }
        
        cv::imshow("Custom Effects - Task 12", display);
        
        char key = cv::waitKey(10);
        
        if (key == 'q') break;
        
        // Effect selection
        else if (key == '0') {
            currentEffect = 0;
            std::cout << "\n>>> Original\n";
        }
        else if (key == '1') {
            currentEffect = 1;
            std::cout << "\n>>> Fog Effect (Density: " << (fogDensity/10.0f) << ")\n";
            std::cout << "    Use +/- to adjust fog density\n";
        }
        else if (key == '2') {
            currentEffect = 2;
            std::cout << "\n>>> Emboss Effect (Angle: " << embossAngle << "°)\n";
            std::cout << "    Use +/- to adjust light direction\n";
        }
        else if (key == '3') {
            currentEffect = 3;
            std::cout << "\n>>> Portrait Mode (Blur: " << blurStrength << ")\n";
            std::cout << "    Use +/- to adjust background blur\n";
        }
        else if (key == '4') {
            currentEffect = 4;
            std::cout << "\n>>> Cartoonization (Smoothing: " << cartoonBilateral 
                     << ", Colors: " << cartoonColors << ")\n";
            std::cout << "    Use +/- for smoothing, a/d for color levels\n";
        }
        
        // Primary parameter adjustments (+/- or up/down arrows)
        else if (key == '+' || key == '=' || key == 82) { // 82 = up arrow
            if (currentEffect == 1) {
                fogDensity += 5;
                if (fogDensity > 100) fogDensity = 100;
                std::cout << "Fog Density: " << (fogDensity/10.0f) << std::endl;
            }
            else if (currentEffect == 2) {
                embossAngle += 15;
                if (embossAngle > 360) embossAngle = 0;
                std::cout << "Emboss Angle: " << embossAngle << "°" << std::endl;
            }
            else if (currentEffect == 3) {
                blurStrength += 4;
                if (blurStrength > 51) blurStrength = 51;
                std::cout << "Blur Strength: " << blurStrength << std::endl;
            }
            else if (currentEffect == 4) {
                cartoonBilateral++;
                if (cartoonBilateral > 5) cartoonBilateral = 5;
                std::cout << "Cartoon Smoothing: " << cartoonBilateral << std::endl;
            }
        }
        else if (key == '-' || key == '_' || key == 84) { // 84 = down arrow
            if (currentEffect == 1) {
                fogDensity -= 5;
                if (fogDensity < 0) fogDensity = 0;
                std::cout << "Fog Density: " << (fogDensity/10.0f) << std::endl;
            }
            else if (currentEffect == 2) {
                embossAngle -= 15;
                if (embossAngle < 0) embossAngle = 360;
                std::cout << "Emboss Angle: " << embossAngle << "°" << std::endl;
            }
            else if (currentEffect == 3) {
                blurStrength -= 4;
                if (blurStrength < 5) blurStrength = 5;
                std::cout << "Blur Strength: " << blurStrength << std::endl;
            }
            else if (currentEffect == 4) {
                cartoonBilateral--;
                if (cartoonBilateral < 1) cartoonBilateral = 1;
                std::cout << "Cartoon Smoothing: " << cartoonBilateral << std::endl;
            }
        }
        
        // Secondary parameter for cartoon effect (a/d keys)
        else if (key == 'a') {
            if (currentEffect == 4) {
                cartoonColors--;
                if (cartoonColors < 4) cartoonColors = 4;
                std::cout << "Cartoon Color Levels: " << cartoonColors << std::endl;
            }
        }
        else if (key == 'd') {
            if (currentEffect == 4) {
                cartoonColors++;
                if (cartoonColors > 12) cartoonColors = 12;
                std::cout << "Cartoon Color Levels: " << cartoonColors << std::endl;
            }
        }
        
        // Fine adjustments (w/s keys)
        else if (key == 'w') {
            if (currentEffect == 1) { fogDensity++; if (fogDensity > 100) fogDensity = 100; }
            else if (currentEffect == 2) { embossAngle++; if (embossAngle > 360) embossAngle = 0; }
            else if (currentEffect == 3) { blurStrength += 2; if (blurStrength > 51) blurStrength = 51; }
        }
        else if (key == 's') {
            if (currentEffect == 1) { fogDensity--; if (fogDensity < 0) fogDensity = 0; }
            else if (currentEffect == 2) { embossAngle--; if (embossAngle < 0) embossAngle = 360; }
            else if (currentEffect == 3) { blurStrength -= 2; if (blurStrength < 5) blurStrength = 5; }
        }
        
        // Save image
        else if (key == ' ') {
            std::string names[] = {"original", "fog", "emboss", "portrait", "cartoon"};
            std::string file = "task12_" + names[currentEffect] + "_" + std::to_string(frameCount++) + ".png";
            cv::imwrite(file, display);
            
            std::cout << "\n✓✓✓ SAVED: " << file << " ✓✓✓";
            if (currentEffect == 1) std::cout << " (Density: " << (fogDensity/10.0f) << ")";
            if (currentEffect == 2) std::cout << " (Angle: " << embossAngle << "°)";
            if (currentEffect == 3) std::cout << " (Blur: " << blurStrength << ")";
            if (currentEffect == 4) std::cout << " (Smoothing: " << cartoonBilateral << ", Colors: " << cartoonColors << ")";
            std::cout << std::endl;
        }
    }
    
    delete capdev;
    cv::destroyAllWindows();
    return 0;
}