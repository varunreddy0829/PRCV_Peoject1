/*
Name: Varun Reddy Patlolla
Date: January 22, 2026
Purpose: Test and time blur5x5 implementations
*/

#include <cstdio>
#include <chrono>
#include "opencv2/opencv.hpp"
#include "filters.h"

int main(int argc, char *argv[]) {
    // Check if filename provided
    if(argc < 2) {
        printf("Usage: %s <image_filename>\n", argv[0]);
        return -1;
    }
    
    // Read the image
    cv::Mat src = cv::imread(argv[1]);
    if(src.empty()) {
        printf("Error: Could not read image %s\n", argv[1]);
        return -1;
    }
    
    printf("Testing blur filters on image: %s\n", argv[1]);
    printf("Image size: %d x %d\n\n", src.cols, src.rows);
    
    cv::Mat dst1, dst2;
    
    // Test blur5x5_1 (naive implementation)
    printf("Testing blur5x5_1 (naive implementation)...\n");
    auto start1 = std::chrono::high_resolution_clock::now();
    
    blur5x5_1(src, dst1);
    
    auto end1 = std::chrono::high_resolution_clock::now();
    auto duration1 = std::chrono::duration_cast<std::chrono::microseconds>(end1 - start1);
    printf("Time: %ld microseconds (%.3f milliseconds)\n\n", 
           duration1.count(), duration1.count() / 1000.0);
    
    // Test blur5x5_2 (separable filter implementation)
    printf("Testing blur5x5_2 (separable filter)...\n");
    auto start2 = std::chrono::high_resolution_clock::now();
    
    blur5x5_2(src, dst2);
    
    auto end2 = std::chrono::high_resolution_clock::now();
    auto duration2 = std::chrono::duration_cast<std::chrono::microseconds>(end2 - start2);
    printf("Time: %ld microseconds (%.3f milliseconds)\n\n", 
           duration2.count(), duration2.count() / 1000.0);
    
    // Calculate speedup
    float speedup = (float)duration1.count() / duration2.count();
    printf("Speedup: %.2fx faster\n\n", speedup);
    
    // Save the results
    cv::imwrite("cathedral_blur1.png", dst1);
    cv::imwrite("cathedral_blur2.png", dst2);
    printf("Saved blurred images: cathedral_blur1.png, cathedral_blur2.png\n");
    
    // Display the results
    cv::imshow("Original", src);
    cv::imshow("Blur 5x5 - Method 1 (Naive)", dst1);
    cv::imshow("Blur 5x5 - Method 2 (Separable)", dst2);
    
    printf("\nPress any key to exit...\n");
    cv::waitKey(0);
    
    return 0;
}