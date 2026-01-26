/*
Name: Varun Reddy Patlolla
Date:
*/

#include "filter.h"
#include "opencv2/opencv.hpp" //General openCV header file
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>

#include "DA2Network.hpp"
#include "extensions.h"
#include "faceDetect.h"

// Function Prototype
void saveUniqueImage(const cv::Mat &frame);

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
    } else if (lastKey == 'E') {
      // Extension Mode
      processVideoExtension(frame, output, key);
      currentImage = &output;
    } else {
      currentImage = &frame;
    }

    cv::imshow("Video", *currentImage);

    if (key == 's')
      saveUniqueImage(*currentImage);
  }
  printf("Terminating\n");
  delete capdev;
  return (0);
}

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
