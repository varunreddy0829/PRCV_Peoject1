/*
Name(s): Varun Reddy Patlolla, Sushma Ramesh
Date: 2026-01-25

Description: A simple image display program that reads an image from a file and
displays it in a window.
*/

#include <cstdio>
#include <cstring>

#include "opencv2/opencv.hpp" //general openCV header file

/**
 * @brief Main function for the image display program.
 *
 * Reads an image file provided as a command-line argument and displays it in a
 * window. Waits for the user to press 'q' or 'Q' to exit.
 *
 * @param argc Number of command-line arguments.
 * @param argv Array of command-line arguments. argv[1] is expected to be the
 * image filename.
 * @return int Returns 0 on success, -1 if usage is incorrect, -2 if image
 * cannot be read.
 */
int main(int argc, char *argv[]) {

  cv::Mat src; // Creating(allocating memory for) an object of type cv::matrix
  char filename[256];

  // Checking if user provided filename
  if (argc < 2) {
    printf("Usage: %s <image filename>\n", argv[0]);
    exit(-1);
  }

  // Storing FIlename
  strcpy(filename, argv[1]);

  // Reading Image
  src = cv::imread(filename);

  // Chekcing if image is read successfully
  if (src.data == NULL) {
    printf("Unable to read the image %s\n", filename);
    exit(-2);
  }

  // Showing Image
  cv::imshow(filename, src);

  // Wait for a  keypress
  int k;
  do {
    k = cv::waitKey(0);
  } while (k != 'q' && k != 'Q');

  cv::destroyWindow(filename);

  return (0);
}