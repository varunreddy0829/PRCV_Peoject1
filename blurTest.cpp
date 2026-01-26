/*
Name: Sushma Ramesh
Date: January 22, 2026
Purpose: Test and time the two blur implementations for Task 4
*/

#include <cstdio>
#include <chrono>
#include "opencv2/opencv.hpp"
#include "filters.h"

int main(int argc, char *argv[]) {
    // Read the test image
    cv::Mat src = cv::imread("cathedral.jpeg");
    
    if(src.empty()) {
        printf("Error: Could not read cathedral.jpeg\n");
        printf("Usage: Place cathedral.jpeg in the same directory\n");
        return -1;
    }
    
    cv::Mat dst1, dst2;
    
    // Test blur5x5_1 (naive implementation)
    auto start1 = std::chrono::high_resolution_clock::now();
    blur5x5_1(src, dst1);
    auto end1 = std::chrono::high_resolution_clock::now();
    auto duration1 = std::chrono::duration_cast<std::chrono::microseconds>(end1 - start1);
    
    // Test blur5x5_2 (optimized implementation)
    auto start2 = std::chrono::high_resolution_clock::now();
    blur5x5_2(src, dst2);
    auto end2 = std::chrono::high_resolution_clock::now();
    auto duration2 = std::chrono::duration_cast<std::chrono::microseconds>(end2 - start2);
    
    // Print results
    printf("\n=== Blur Filter Timing Results (Task 4) ===\n");
    printf("Image size: %d x %d\n", src.cols, src.rows);
    printf("blur5x5_1 (naive):     %ld microseconds (%.2f ms)\n", 
           duration1.count(), duration1.count()/1000.0);
    printf("blur5x5_2 (optimized): %ld microseconds (%.2f ms)\n", 
           duration2.count(), duration2.count()/1000.0);
    printf("Speedup: %.2fx faster\n", (double)duration1.count()/duration2.count());
    printf("============================================\n\n");
    
    // Display results
    cv::imshow("Original", src);
    cv::imshow("Blur Method 1 (Naive)", dst1);
    cv::imshow("Blur Method 2 (Optimized)", dst2);
    
    printf("Press any key to exit...\n");
    cv::waitKey(0);
    
    return 0;
}