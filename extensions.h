/*
Name(s): Varun Reddy Patlolla, Sushma Ramesh
Date: 2026-01-25

Description: A header file that has function prototypes for the extensions
functionality for the PRCV project.
*/

#ifndef EXTENSIONS_H
#define EXTENSIONS_H

#include <opencv2/opencv.hpp>
#include <string>

/**
 * Manages the GUI state (Sliders/Mouse).
 * If 'active' is true, ensures the Intensity Slider and Mouse Callback are
 * present. If 'active' is false, ensures they are NOT present (by recreating
 * window if needed).
 *
 * @param active Whether the Extension Mode is active.
 * @param winName The window name.
 */
void manageExtensionGUI(bool active, const std::string &winName);

/**
 * Processes the video frame when in 'Extension Mode' ('x').
 * Handles internal key mappings (1-9).
 * Applies filters and draws overlay.
 */
void processVideoExtension(cv::Mat &src, cv::Mat &dst, char key,
                           int frameCounter);

// Helper for saving
void saveExtensionImage(const cv::Mat &frame);

// Animated Filters (triggered by keys 4, 5, 6)
void applyGlitchArt(cv::Mat &src, cv::Mat &dst, int frameCounter);
void applyPsychedelicRainbow(cv::Mat &src, cv::Mat &dst, int frameCounter);
void applyNeonGlow(cv::Mat &src, cv::Mat &dst, int frameCounter);

#endif
