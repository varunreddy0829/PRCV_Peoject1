/*
Name: Varun Reddy Patlolla
Date: 2026-01-25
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
void processVideoExtension(cv::Mat &src, cv::Mat &dst, char key);

// Helper for saving
void saveExtensionImage(const cv::Mat &frame);

#endif
