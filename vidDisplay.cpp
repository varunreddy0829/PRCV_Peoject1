/*
Name(s): Varun Reddy Patlolla, Sushma Ramesh
Date: 2026-01-25

Description: A video display program that reads a video from a file and displays
it in a window. It also implements various filters and extensions.
*/

#include "filters.h"
#include "opencv2/opencv.hpp" //General openCV header file
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>

#include "DA2Network.hpp"
#include "extensions.h"
#include "faceDetect.h"

#include "customEffects.h"

// Function Prototype
void saveUniqueImage(const cv::Mat &frame);

/**
 * @brief Main function for the video display application.
 *
 * Initializes video capture, manages the main event loop, handles key inputs
 * for various filters, and manages the Extension GUI.
 *
 * @param argc Number of command line arguments (unused).
 * @param argv Command line arguments (unused).
 * @return int Returns 0 on successful execution, -1 if video device cannot be
 * opened.
 */
int main(int argc, char *argv[]) {

  cv::VideoCapture *capdev;

  // Open the video device
  capdev = new cv::VideoCapture(0);
  if (!capdev->isOpened()) {
    printf("Unable to open video device\n");
    return (-1);
  }

  // Get some Properties of the image
  cv::Size refS((int)capdev->get(cv::CAP_PROP_FRAME_WIDTH),
                (int)capdev->get(cv::CAP_PROP_FRAME_HEIGHT));
  printf("Expected size: %d %d\n", refS.width, refS.height);

  cv::namedWindow("Video", 1);

  // NOTE: initExtensions is no longer needed/called here.
  // GUI state is managed dynamically inside the loop.

  cv::Mat frame;
  cv::Mat output;
  cv::Mat sobelX, sobelY;
  cv::Mat grey;
  std::vector<cv::Rect> faces;
  cv::Rect last(0, 0, 0, 0);

  // Task 11: Memory for Depth Network
  DA2Network depthNet("model_fp16.onnx");
  cv::Mat depthMap;

  cv::Mat *currentImage;
  char lastKey = 0;
  int frameCounter = 0;

  for (;;) {
    *capdev >> frame;
    if (frame.empty())
      break;

    char key = cv::waitKey(10);
    if (key == 'q')
      break;

    // Key updates
    if (key == 'e')
      lastKey = 'e';
    if (key == 'v')
      lastKey = 'v';
    if (key == 'b')
      lastKey = 'b';
    if (key == 'x')
      lastKey = 'x';
    if (key == 'y')
      lastKey = 'y';
    if (key == 'm')
      lastKey = 'm';
    if (key == 'i')
      lastKey = 'i';
    if (key == 'f')
      lastKey = 'f';
    if (key == 'n')
      lastKey = 'n';
    if (key == 'g')
      lastKey = 'g';
    if (key == 'h')
      lastKey = 'h';
    if (key == 'd')
      lastKey = 'd';
    if (key == '1' && lastKey != 'E')
      lastKey = '1';
    if (key == '2' && lastKey != 'E')
      lastKey = '2';
    if (key == '3' && lastKey != 'E')
      lastKey = '3';
    if (key == '4' && lastKey != 'E')
      lastKey = '4';
    if (key == '5' && lastKey != 'E')
      lastKey = '5';
    if (key == '6' && lastKey != 'E')
      lastKey = '6';

    // --- Extension Key ---
    if (key == 'E')
      lastKey = 'E';

    // --- EXTENSION GUI MANAGEMENT ---
    // Checks if 'x' is active. If state changed, window is recreated/updated.
    manageExtensionGUI(lastKey == 'E', "Video");

    // Filter Logic
    if (lastKey == 'g') {
      // Task 3: Standard Greyscale
      cv::cvtColor(frame, output, cv::COLOR_BGR2GRAY);
      currentImage = &output;
    } else if (lastKey == 'h') {
      // Task 4: Alt Greyscale
      greyscale(frame, output);
      currentImage = &output;
    } else if (lastKey == 'e') {
      // Task 5: Sepia Tone Filter
      SepiaToneFilter(frame, output);
      currentImage = &output;
    } else if (lastKey == 'v') {
      // Task 6-A: Blur 5x5_1
      blur5x5_1(frame, output);
      currentImage = &output;
    } else if (lastKey == 'b') {
      // Task 6-B: Blur 5x5_2
      blur5x5_2(frame, output);
      currentImage = &output;
    } else if (lastKey == 'x') {
      // Task 7-A: Sobel X
      sobelX3x3(frame, sobelX);
      cv::convertScaleAbs(sobelX, output, 2.0);
      currentImage = &output;
    } else if (lastKey == 'y') {
      // Task 7-B: Sobel Y
      sobelY3x3(frame, sobelY);
      cv::convertScaleAbs(sobelY, output, 2.0);
      currentImage = &output;
    } else if (lastKey == 'm') {
      // Task 8: Magnitude
      sobelX3x3(frame, sobelX);
      sobelY3x3(frame, sobelY);
      magnitude(sobelX, sobelY, output);
      cv::convertScaleAbs(output, output, 1.5);
      currentImage = &output;
    } else if (lastKey == 'i') {
      // Task 9: Blur Quantize
      blurQuantize(frame, output, 10);
      currentImage = &output;
    } else if (lastKey == 'f') {
      // Task 10: Face Detection
      // Convert the image to greyscale
      cv::cvtColor(frame, grey, cv::COLOR_BGR2GRAY, 0);

      // Detect Faces
      detectFaces(grey, faces);

      // Draw boxes around faces
      drawBoxes(frame, faces);

      // add a little smoothing by averaging the last two detections
      if (faces.size() > 0) {
        last.x = (faces[0].x + last.x) / 2;
        last.y = (faces[0].y + last.y) / 2;
        last.width = (faces[0].width + last.width) / 2;
        last.height = (faces[0].height + last.height) / 2;
      }
      currentImage = &frame;
    } else if (lastKey == 'd') {
      // Task 11: Depth Anything
      // Resize for speed (reduce by half)
      cv::Mat resized;
      cv::resize(frame, resized, cv::Size(), 0.5, 0.5);

      // Calculate scale factor for network input
      float scale_factor = 256.0 / resized.rows;

      // Set input and run depth network
      depthNet.set_input(resized, scale_factor);
      depthNet.run_network(depthMap, resized.size());

      // Apply colormap (JET: red=close, blue=far)
      cv::Mat colorMapped;
      cv::applyColorMap(depthMap, colorMapped, cv::COLORMAP_JET);

      // Resize back to original size for display
      cv::resize(colorMapped, output, frame.size());
      currentImage = &output;
    }

    //-----Task 12-----
    else if (lastKey == '1') {
      // Task 12-A: Enhanced High Contrast + Saturation
      cv::Mat hsv;
      cv::cvtColor(frame, hsv, cv::COLOR_BGR2HSV);

      for (int i = 0; i < hsv.rows; i++) {
        for (int j = 0; j < hsv.cols; j++) {
          cv::Vec3b &pixel = hsv.at<cv::Vec3b>(i, j);

          // EXTREME saturation boost for dramatic effect
          int s = (int)(pixel[1] * 2.5); // Increased from 1.8 to 2.5
          pixel[1] = std::min(255, s);

          // STRONG contrast and brightness
          int v = (int)((pixel[2] - 128) * 2.0 + 128 +
                        50); // Increased multiplier and offset
          pixel[2] = std::max(0, std::min(255, v));

          // Optional: slight hue shift for extra pop
          pixel[0] = (pixel[0] + 10) % 180;
        }
      }

      cv::cvtColor(hsv, output, cv::COLOR_HSV2BGR);
      currentImage = &output;

    } else if (lastKey == '2') {
      // Task 12-B: Strong Emboss
      cv::Mat sobelX, sobelY;
      sobelX3x3(frame, sobelX);
      sobelY3x3(frame, sobelY);

      cv::Mat emboss16S = cv::Mat::zeros(frame.size(), CV_16SC3);
      for (int i = 0; i < sobelX.rows; i++) {
        for (int j = 0; j < sobelX.cols; j++) {
          for (int c = 0; c < 3; c++) {
            short sx = sobelX.at<cv::Vec3s>(i, j)[c];
            short sy = sobelY.at<cv::Vec3s>(i, j)[c];
            emboss16S.at<cv::Vec3s>(i, j)[c] = (sx + sy) / 2;
          }
        }
      }

      cv::Mat gray;
      cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
      cv::cvtColor(gray, output, cv::COLOR_GRAY2BGR);

      for (int i = 0; i < output.rows; i++) {
        for (int j = 0; j < output.cols; j++) {
          for (int c = 0; c < 3; c++) {
            int base = output.at<cv::Vec3b>(i, j)[c];
            int embossVal = emboss16S.at<cv::Vec3s>(i, j)[c];
            int result = base + embossVal * 3 + 128;
            output.at<cv::Vec3b>(i, j)[c] = std::max(0, std::min(255, result));
          }
        }
      }
      currentImage = &output;

    } else if (lastKey == '3') {
      // Task 12-C: Edge Detection
      cv::Mat fakeDepth = cv::Mat::zeros(frame.size(), CV_8UC1);
      int centerX = frame.cols / 2;
      int centerY = frame.rows / 2;
      float maxDist = sqrt(pow(centerX, 2) + pow(centerY, 2));

      // Create more aggressive depth gradient
      for (int i = 0; i < fakeDepth.rows; i++) {
        for (int j = 0; j < fakeDepth.cols; j++) {
          float dist = sqrt(pow(j - centerX, 2) + pow(i - centerY, 2));
          // Amplify depth differences
          float depthVal =
              pow(dist / maxDist, 0.7) * 255; // Power < 1 increases contrast
          fakeDepth.at<uchar>(i, j) = std::min(255, (int)depthVal);
        }
      }

      // Apply HEAVY fog with stronger density
      applyFog(
          frame, fakeDepth, output, 1.2,
          cv::Scalar(
              180, 190,
              220)); // Increased density from 0.85 to 1.2, darker fog color
      currentImage = &output;
    }

    //-----Extension -----

    else if (lastKey == 'E') {
      // Extension Mode (Keys 1-3 internal)
      processVideoExtension(frame, output, key, frameCounter);
      currentImage = &output;
    } else {
      currentImage = &frame;
    }

    cv::imshow("Video", *currentImage);

    // Frame Counter Update for Animations
    frameCounter++;

    if (key == 's') {
      saveUniqueImage(*currentImage);

      // Saving original frame for comparison in report
      saveUniqueImage(frame);
    }
  }
  printf("Terminating\n");
  delete capdev;
  return (0);
}

/**
 * @brief Saves the current frame to a unique filename.
 *
 * Generates a filename in the format "capture_N.png" where N is an increasing
 * integer, ensuring no existing file is overwritten.
 *
 * @param frame [const cv::Mat&] The image frame to be saved.
 */
void saveUniqueImage(const cv::Mat &frame) {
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
