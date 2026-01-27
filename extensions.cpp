/*
Name(s): Varun Reddy Patlolla, Sushma Ramesh
Date: 2026-01-25

Description: A source file that implements the extensions functionality for the
PRCV project.
*/

#include "extensions.h"
#include "faceDetect.h"
#include "filters.h"
#include <cmath>
#include <cstdlib> // for rand()
#include <filesystem>
#include <iostream>

// Internal State Structure
struct ExtensionState {
  char activeFilter = 'n'; // Internal filter state
  // int intensity = 50;   // Slider removed
  bool saveRequested = false;
  bool showOverlay = true;
};

static ExtensionState g_state;
static bool g_guiActive =
    false; // Tracks if the GUI (slider) is currently shown

const cv::Rect SAVE_BUTTON_RECT(10, 10, 100, 40);

// Prototypes
void onMouse(int event, int x, int y, int flags, void *userdata);
void addMemeText(cv::Mat &img, std::string top, std::string bottom);
void drawOverlay(cv::Mat &img);
// Helper for internal filter logic
void applyInternalFilter(cv::Mat &src, cv::Mat &dst, int frameCounter);

// Dynamic GUI Management
/**
 * @brief Manages the Extension GUI state.
 *
 * Handles the activation and deactivation of the mouse callback for the
 * specified window.
 *
 * @param active [bool] True to enable the extension GUI (mouse callback), false
 * to disable.
 * @param winName [const std::string&] The name of the window to attach/detach
 * the callback.
 */
void manageExtensionGUI(bool active, const std::string &winName) {
  // Only act if state changes
  if (active != g_guiActive) {
    if (active) {
      // Turning ON - Just add mouse callback, NO window recreation needed
      cv::setMouseCallback(winName, onMouse, &g_state);
    } else {
      // Turning OFF - Remove mouse callback (set to NULL)
      cv::setMouseCallback(winName, nullptr, nullptr);
    }
    g_guiActive = active;
  }
}

/**
 * @brief Processes video frames when in Extension Mode.
 *
 * Handles key inputs to switch internal filters, applies the active filter,
 * draws the overlay, and handles save/meme actions.
 *
 * @param src [cv::Mat&] The source image.
 * @param dst [cv::Mat&] The destination image.
 * @param key [char] The key pressed by the user.
 * @param frameCounter [int] Counter for animating filters.
 */
void processVideoExtension(cv::Mat &src, cv::Mat &dst, char key,
                           int frameCounter) {
  // 1. Handle Internal Keys
  if (key == '1')
    g_state.activeFilter = 'G'; // Glitch
  if (key == '2')
    g_state.activeFilter = 'P'; // Psychedelic
  if (key == '3')
    g_state.activeFilter = 'N'; // Neon
  if (key == 'n')
    g_state.activeFilter = 'n'; // Normal

  // 2. Apply Logic
  applyInternalFilter(src, dst, frameCounter);

  // 3. Overlay
  drawOverlay(dst);

  // 4. Global Extension Actions
  if (g_state.saveRequested) {
    saveExtensionImage(dst);
    g_state.saveRequested = false;
  }
  if (key == 's') {
    saveExtensionImage(dst);
  }

  // Meme Logic
  if (key == 'M') {
    std::cout << "\n--- MEME GENERATOR ---\n";
    std::cout << "Enter Top Text: ";
    std::string top;
    std::getline(std::cin, top);
    std::cout << "Enter Bottom Text: ";
    std::string bottom;
    std::getline(std::cin, bottom);

    cv::Mat memeImg = dst.clone();
    addMemeText(memeImg, top, bottom);
    cv::imshow("Video", memeImg);
    cv::waitKey(1000);
    saveExtensionImage(memeImg);
    std::cout << "Meme Saved!\n";
  }
}

/**
 * @brief Applies the currently selected internal filter.
 *
 * Switches between Glitch, Psychedelic, Neon, Sepia, Blur, etc. based on global
 * state.
 *
 * @param src [cv::Mat&] The source image.
 * @param dst [cv::Mat&] The destination image.
 * @param frameCounter [int] Counter for animated filters.
 */
void applyInternalFilter(cv::Mat &src, cv::Mat &dst, int frameCounter) {
  // int val = g_state.intensity; // Removed
  cv::Mat grey;
  std::vector<cv::Rect> faces;

  if (g_state.activeFilter == 'n') {
    src.copyTo(dst);
  } else if (g_state.activeFilter == 's') {
    SepiaToneFilter(src, dst);
  } else if (g_state.activeFilter == 'b') {
    blur5x5_1(src, dst);
  } else if (g_state.activeFilter == 'G') {
    applyGlitchArt(src, dst, frameCounter);
  } else if (g_state.activeFilter == 'P') {
    applyPsychedelicRainbow(src, dst, frameCounter);
  } else if (g_state.activeFilter == 'N') {
    applyNeonGlow(src, dst, frameCounter);
  } else if (g_state.activeFilter == 'g') {
    cv::cvtColor(src, grey, cv::COLOR_BGR2GRAY);
    cv::cvtColor(grey, dst, cv::COLOR_GRAY2BGR);
  } else if (g_state.activeFilter == 'h') {
    cv::cvtColor(src, grey, cv::COLOR_BGR2GRAY);
    cv::bitwise_not(grey, grey);
    cv::cvtColor(grey, dst, cv::COLOR_GRAY2BGR);
  } else {
    src.copyTo(dst);
  }
}

/**
 * @brief Draws the overlay UI on the image.
 *
 * Renders the "CLICK SNAP" button and the list of available keys/modes.
 *
 * @param img [cv::Mat&] The image to draw the overlay on.
 */
void drawOverlay(cv::Mat &img) {
  if (!g_state.showOverlay)
    return;

  cv::rectangle(img, SAVE_BUTTON_RECT, cv::Scalar(50, 50, 200), -1);
  cv::rectangle(img, SAVE_BUTTON_RECT, cv::Scalar(255, 255, 255), 2);
  cv::putText(img, "CLICK SNAP",
              cv::Point(SAVE_BUTTON_RECT.x + 5, SAVE_BUTTON_RECT.y + 25),
              cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(255, 255, 255), 2);

  std::string info = "Ext Mode: ";
  info += g_state.activeFilter;
  // info += " | Int: " + std::to_string(g_state.intensity) + "%"; // Removed

  int r = img.rows;
  cv::putText(img, info, cv::Point(10, r - 60), cv::FONT_HERSHEY_SIMPLEX, 0.6,
              cv::Scalar(0, 255, 0), 2);

  // Simplified Overlay - Extension Filters + Normal + Meme
  cv::putText(img, "[n]Norm [1]Glitch [2]Psych [3]Neon [M]Meme",
              cv::Point(10, r - 30), cv::FONT_HERSHEY_SIMPLEX, 0.6,
              cv::Scalar(200, 200, 200), 2);
}

/**
 * @brief Mouse callback function for the Extension GUI.
 *
 * Detects clicks on the "CLICK SNAP" button area to trigger image saving.
 *
 * @param event [int] The CV mouse event type.
 * @param x [int] The x-coordinate of the mouse event.
 * @param y [int] The y-coordinate of the mouse event.
 * @param flags [int] Event flags.
 * @param userdata [void*] Pointer to the ExtensionState struct.
 */
void onMouse(int event, int x, int y, int flags, void *userdata) {
  ExtensionState *state = (ExtensionState *)userdata;
  if (event == cv::EVENT_LBUTTONDOWN) {
    if (x >= SAVE_BUTTON_RECT.x &&
        x < SAVE_BUTTON_RECT.x + SAVE_BUTTON_RECT.width &&
        y >= SAVE_BUTTON_RECT.y &&
        y < SAVE_BUTTON_RECT.y + SAVE_BUTTON_RECT.height) {
      state->saveRequested = true;
    }
  }
}

/**
 * @brief Adds top and bottom text to an image (Meme style).
 *
 * Uses Hershey fonts to draw white text with a black border.
 *
 * @param img [cv::Mat&] The image to modify.
 * @param top [std::string] The text to display at the top.
 * @param bottom [std::string] The text to display at the bottom.
 */
void addMemeText(cv::Mat &img, std::string top, std::string bottom) {
  int fontFace = cv::FONT_HERSHEY_TRIPLEX;
  double fontScale = 1.0;
  int thickness = 2;
  int baseline = 0;
  if (!top.empty()) {
    cv::Size textSize =
        cv::getTextSize(top, fontFace, fontScale, thickness, &baseline);
    cv::Point textOrg((img.cols - textSize.width) / 2, textSize.height + 20);
    cv::putText(img, top, textOrg, fontFace, fontScale, cv::Scalar(0, 0, 0),
                thickness + 3);
    cv::putText(img, top, textOrg, fontFace, fontScale,
                cv::Scalar(255, 255, 255), thickness);
  }
  if (!bottom.empty()) {
    cv::Size textSize =
        cv::getTextSize(bottom, fontFace, fontScale, thickness, &baseline);
    cv::Point textOrg((img.cols - textSize.width) / 2, img.rows - 20);
    cv::putText(img, bottom, textOrg, fontFace, fontScale, cv::Scalar(0, 0, 0),
                thickness + 3);
    cv::putText(img, bottom, textOrg, fontFace, fontScale,
                cv::Scalar(255, 255, 255), thickness);
  }
}

/**
 * @brief Saves the current extension image with a unique filename.
 *
 * Filename format: "capture_ext_N.png".
 *
 * @param frame [const cv::Mat&] The image to save.
 */
void saveExtensionImage(const cv::Mat &frame) {
  int counter = 0;
  std::string filename;
  do {
    filename = "capture_ext_" + std::to_string(counter) + ".png";
    counter++;
  } while (std::filesystem::exists(filename));
  if (cv::imwrite(filename, frame)) {
    std::cout << "Saved " << filename << std::endl;
  }
}

// -------------------------------------------------------------------------
// NEW ANIMATED FILTERS
// -------------------------------------------------------------------------

/**
 * @brief Applies an animated Glitch Art effect.
 *
 * Simulates chromatic aberration (color channel shifting) and random scanline
 * glitches. Animation is driven by the frame counter.
 *
 * @param src [cv::Mat&] The source image.
 * @param dst [cv::Mat&] The destination image.
 * @param frameCounter [int] Frame counter for animation timing.
 */
void applyGlitchArt(cv::Mat &src, cv::Mat &dst, int frameCounter) {
  if (src.empty())
    return;
  dst = src.clone();

  cv::Mat channels[3];
  cv::split(dst, channels);

  int shiftAmount = 5 + (frameCounter % 10);

  // Channel shifting (chromatic aberration effect)
  cv::Mat redShifted = cv::Mat::zeros(dst.size(), CV_8UC1);
  if (shiftAmount < dst.cols) {
    channels[2](cv::Rect(0, 0, dst.cols - shiftAmount, dst.rows))
        .copyTo(redShifted(
            cv::Rect(shiftAmount, 0, dst.cols - shiftAmount, dst.rows)));
  }

  cv::Mat blueShifted = cv::Mat::zeros(dst.size(), CV_8UC1);
  if (shiftAmount < dst.cols) {
    channels[0](cv::Rect(shiftAmount, 0, dst.cols - shiftAmount, dst.rows))
        .copyTo(blueShifted(cv::Rect(0, 0, dst.cols - shiftAmount, dst.rows)));
  }

  channels[2] = redShifted;
  channels[0] = blueShifted;
  cv::merge(channels, 3, dst);

  // Random scanline glitching
  if (frameCounter % 15 < 5) {
    for (int i = 0; i < 5; i++) {
      int glitchY = rand() % dst.rows;
      int glitchHeight = 2 + rand() % 8;

      if (glitchY + glitchHeight < dst.rows) {
        int glitchShift = 10 + rand() % 30;
        if (glitchShift < dst.cols) {
          cv::Mat glitchSection =
              dst(cv::Rect(0, glitchY, dst.cols - glitchShift, glitchHeight))
                  .clone();
          glitchSection.copyTo(dst(cv::Rect(
              glitchShift, glitchY, dst.cols - glitchShift, glitchHeight)));
        }
      }
    }
  }

  // Static Lines
  for (int i = 0; i < dst.rows; i += 3) {
    cv::line(dst, cv::Point(0, i), cv::Point(dst.cols, i), cv::Scalar(0, 0, 0),
             1);
  }

  // Random noise pixels
  if (frameCounter % 20 < 8) {
    for (int i = 0; i < 100; i++) {
      int x = rand() % dst.cols;
      int y = rand() % dst.rows;
      dst.at<cv::Vec3b>(y, x) =
          cv::Vec3b(rand() % 256, rand() % 256, rand() % 256);
    }
  }
}

/**
 * @brief Applies an animated Psychedelic Rainbow effect.
 *
 * Cycles pixel hues based on the frame counter and adds a pulsing overlay.
 *
 * @param src [cv::Mat&] The source image.
 * @param dst [cv::Mat&] The destination image.
 * @param frameCounter [int] Frame counter for animation timing.
 */
void applyPsychedelicRainbow(cv::Mat &src, cv::Mat &dst, int frameCounter) {
  if (src.empty())
    return;

  cv::Mat hsv;
  cv::cvtColor(src, hsv, cv::COLOR_BGR2HSV);

  float hueShift = (frameCounter * 2) % 180;

  for (int i = 0; i < hsv.rows; i++) {
    for (int j = 0; j < hsv.cols; j++) {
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

  cv::cvtColor(hsv, dst, cv::COLOR_HSV2BGR);

  // Animated pulsing overlay
  float pulse = (sin(frameCounter * 0.1f) + 1.0f) / 2.0f;
  for (int i = 0; i < dst.rows; i++) {
    for (int j = 0; j < dst.cols; j++) {
      cv::Vec3b &pixel = dst.at<cv::Vec3b>(i, j);
      pixel[0] = std::min(255, (int)(pixel[0] * (1 + pulse * 0.3)));
      pixel[1] = std::min(255, (int)(pixel[1] * (1 + pulse * 0.2)));
      pixel[2] = std::min(255, (int)(pixel[2] * (1 + pulse * 0.4)));
    }
  }
}

/**
 * @brief Applies an animated Neon Glow effect.
 *
 * Detects edges using Sobel and colorizes them with a cycling hue. The
 * background is darkened and saturated to emphasize the glow.
 *
 * @param src [cv::Mat&] The source image.
 * @param dst [cv::Mat&] The destination image.
 * @param frameCounter [int] Frame counter for animation timing.
 */
void applyNeonGlow(cv::Mat &src, cv::Mat &dst, int frameCounter) {
  if (src.empty())
    return;

  cv::Mat sobelX, sobelY, edges;
  sobelX3x3(src, sobelX);
  sobelY3x3(src, sobelY);
  magnitude(sobelX, sobelY, edges);

  cv::Mat edgeGray;
  cv::cvtColor(edges, edgeGray, cv::COLOR_BGR2GRAY);
  cv::threshold(edgeGray, edgeGray, 50, 255, cv::THRESH_BINARY);

  // Darken and saturate base
  cv::Mat hsv;
  cv::cvtColor(src, hsv, cv::COLOR_BGR2HSV);
  for (int i = 0; i < hsv.rows; i++) {
    for (int j = 0; j < hsv.cols; j++) {
      int s = (int)(hsv.at<cv::Vec3b>(i, j)[1] * 1.5);
      hsv.at<cv::Vec3b>(i, j)[1] = std::min(255, s);
      int v = (int)(hsv.at<cv::Vec3b>(i, j)[2] * 0.6);
      hsv.at<cv::Vec3b>(i, j)[2] = v;
    }
  }
  cv::cvtColor(hsv, dst, cv::COLOR_HSV2BGR);

  // Animated rainbow neon glow
  float colorPhase = ((frameCounter * 3) % 360) / 360.0f;
  for (int i = 1; i < edgeGray.rows - 1; i++) {
    for (int j = 1; j < edgeGray.cols - 1; j++) {
      if (edgeGray.at<uchar>(i, j) > 128) {
        float hue = fmod((colorPhase * 360.0f + i * 0.5f + j * 0.5f), 360.0f);
        cv::Mat hsvColor(1, 1, CV_8UC3, cv::Scalar((int)(hue / 2), 255, 255));
        cv::Mat bgrColor;
        cv::cvtColor(hsvColor, bgrColor, cv::COLOR_HSV2BGR);

        cv::Vec3b neonColor = bgrColor.at<cv::Vec3b>(0, 0);

        // Glow effect around edges
        int range = 2; // Reduced range slightly for speed if needed, but
                       // original used 2
        for (int dy = -range; dy <= range; dy++) {
          for (int dx = -range; dx <= range; dx++) {
            int ni = i + dy;
            int nj = j + dx;
            if (ni >= 0 && ni < dst.rows && nj >= 0 && nj < dst.cols) {
              float dist = sqrt(dx * dx + dy * dy);
              float glow = std::max(0.0f, 1.0f - dist / 3.0f);

              for (int c = 0; c < 3; c++) {
                int val =
                    dst.at<cv::Vec3b>(ni, nj)[c] + (int)(neonColor[c] * glow);
                dst.at<cv::Vec3b>(ni, nj)[c] = std::min(255, val);
              }
            }
          }
        }
      }
    }
  }
}
