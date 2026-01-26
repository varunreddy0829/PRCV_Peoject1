/*
Name: Varun Reddy Patlolla
Date: 2026-01-25
*/

#include "extensions.h"
#include "faceDetect.h"
#include "filter.h"
#include <filesystem>
#include <iostream>

// Internal State Structure
struct ExtensionState {
  char activeFilter = 'n'; // Internal filter state
  int intensity = 50;      // Single slider (0-100)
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
void applyInternalFilter(cv::Mat &src, cv::Mat &dst);

// Dynamic GUI Management
void manageExtensionGUI(bool active, const std::string &winName) {
  // Only act if state changes
  if (active != g_guiActive) {
    // State change detected!
    // To remove/add trackbars cleanly in OpenCV HighGUI, we often need to
    // recreate the window. NOTE: This causes a brief flicker, but ensures
    // correct UI state.

    cv::destroyWindow(winName);
    cv::namedWindow(winName, 1);

    if (active) {
      // Turning ON
      cv::createTrackbar("Filter Intensity", winName, &g_state.intensity, 100);
      cv::setMouseCallback(winName, onMouse, &g_state);
    } else {
      // Turning OFF - Window recreated clean, no trackbar/mouse needed
      // (Standard CV window)
    }

    g_guiActive = active;
  }
}

void processVideoExtension(cv::Mat &src, cv::Mat &dst, char key) {
  // 1. Handle Internal Keys
  if (key == '1')
    g_state.activeFilter = 'n';
  if (key == '2')
    g_state.activeFilter = 's';
  if (key == '3')
    g_state.activeFilter = 'b';
  if (key == '4')
    g_state.activeFilter = 'o';
  if (key == '5')
    g_state.activeFilter = 'q';
  if (key == '6')
    g_state.activeFilter = 'f';
  if (key == '7')
    g_state.activeFilter = 'g';
  if (key == '8')
    g_state.activeFilter = 'h';

  // 2. Apply Logic
  applyInternalFilter(src, dst);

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
  if (key == 'm') {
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

void applyInternalFilter(cv::Mat &src, cv::Mat &dst) {
  int val = g_state.intensity;
  cv::Mat grey;
  std::vector<cv::Rect> faces;

  if (g_state.activeFilter == 'n') {
    src.copyTo(dst);
  } else if (g_state.activeFilter == 's') {
    SepiaToneFilter(src, dst);
  } else if (g_state.activeFilter == 'b') {
    blur5x5_1(src, dst);
  } else if (g_state.activeFilter == 'o') {
    blur5x5_2(src, dst);
  } else if (g_state.activeFilter == 'q') {
    int levels = 2 + (val * 18 / 100);
    blurQuantize(src, dst, levels);
  } else if (g_state.activeFilter == 'f') {
    src.copyTo(dst);
    cv::cvtColor(src, grey, cv::COLOR_BGR2GRAY);
    detectFaces(grey, faces);
    drawBoxes(dst, faces);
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
  info += " | Int: " + std::to_string(g_state.intensity) + "%";

  int r = img.rows;
  cv::putText(img, info, cv::Point(10, r - 60), cv::FONT_HERSHEY_SIMPLEX, 0.6,
              cv::Scalar(0, 255, 0), 2);
  cv::putText(img, "[1]Norm [2]Sepia [3]Blur [4]OptBlur", cv::Point(10, r - 40),
              cv::FONT_HERSHEY_SIMPLEX, 0.5, cv::Scalar(200, 200, 200), 1);
  cv::putText(img, "[5]Quant [6]Face [7]Grey [8]Neg [m]eme",
              cv::Point(10, r - 20), cv::FONT_HERSHEY_SIMPLEX, 0.5,
              cv::Scalar(200, 200, 200), 1);
}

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
