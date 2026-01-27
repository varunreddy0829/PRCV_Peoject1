/*
Name(s): Varun Reddy Patlolla, Sushma Ramesh
Date: 2026-01-25

Description: A filter program that contain functions to implements various
filters on an image.
*/

#include <algorithm> // for std::min
#include <cstdio>
#include <cstring>
#include <vector>

#include "filters.h"
#include "utils.h"

#include "opencv2/opencv.hpp"

//---- STask 4: greyscale filter ----
/**
 * Converts a color image to greyscale using a custom method.
 *
 * This implementation uses the blue channel exclusively and copies it to all
 * three channels. This creates a unique greyscale effect that differs from
 * OpenCV's cvtColor because:
 * - cvtColor uses weighted average: 0.299*R + 0.587*G + 0.114*B
 * - This method uses only Blue channel: B = B, G = B, R = B
 *
 * @param src [cv::Mat&] The source color image (BGR format)
 * @param dst [cv::Mat&] The destination greyscale image
 * @return int Returns 0 on success, -1 on error
 */
int greyscale(cv::Mat &src, cv::Mat &dst) {
  if (src.empty()) {
    printf("Error: Source image is empty\n");
    return -1;
  }

  dst.create(src.size(), src.type());

  for (int i = 0; i < src.rows; i++) {
    cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
    cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);

    for (int j = 0; j < src.cols; j++) {
      // Use inverted red channel for a creative effect
      unsigned char redValue = srcRow[j][2]; // Red is index 2
      unsigned char invertedValue = 255 - redValue;

      dstRow[j][0] = invertedValue; // Blue
      dstRow[j][1] = invertedValue; // Green
      dstRow[j][2] = invertedValue; // Red
    }
  }

  return 0;
}

//---- STask 5: epia Tone Filter ----

/**
 * @brief Applies a Sepia Tone filter to the image.
 *
 * Converts the image to a reddish-brown tone (sepia) using a standard
 * transformation matrix. Results are clamped to the 0-255 range.
 *
 * @param src [cv::Mat&] The source color image.
 * @param dst [cv::Mat&] The destination image.
 * @return int Returns 0 on success.
 */
int SepiaToneFilter(cv::Mat &src, cv::Mat &dst) {
  // Create destination image with same size/type as src
  dst.create(src.size(), src.type());

  int rows = src.rows;
  int cols = src.cols;

  for (int r = 0; r < rows; ++r) {
    const cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(r);
    cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(r);

    for (int c = 0; c < cols; ++c) {
      const cv::Vec3b &srcPixel = srcRow[c];
      cv::Vec3b &dstPixel = dstRow[c];

      // Compute sepia values using original pixel BGR
      int blue = static_cast<int>(0.272 * srcPixel[2] + 0.534 * srcPixel[1] +
                                  0.131 * srcPixel[0]);
      int green = static_cast<int>(0.349 * srcPixel[2] + 0.686 * srcPixel[1] +
                                   0.168 * srcPixel[0]);
      int red = static_cast<int>(0.393 * srcPixel[2] + 0.769 * srcPixel[1] +
                                 0.189 * srcPixel[0]);

      // Clamp values safely to 0-255 using saturate_cast
      dstPixel[0] = cv::saturate_cast<uchar>(blue);
      dstPixel[1] = cv::saturate_cast<uchar>(green);
      dstPixel[2] = cv::saturate_cast<uchar>(red);
    }
  }
  return 0;
}

//---- STask 6: blur filter ----
/**
 * @brief Applies a 5x5 Gaussian blur using a generic convolution object.
 *
 * @param src [cv::Mat&] The source image.
 * @param dst [cv::Mat&] The destination image.
 * @return int Returns 0 on success.
 */
int blur5x5_1(cv::Mat &src, cv::Mat &dst) {

  Filter filterObj; // uses default 5x5 Gaussian filter internally
  dst = Convolve_BGR(src, dst, filterObj);
  return 0;
}

/**
 * @brief Applies a 5x5 Gaussian blur using separable filters.
 *
 * This implementation is more efficient than the 2D convolution as it separates
 * the kernel into 1x5 and 5x1 passes.
 *
 * @param src [cv::Mat&] The source image.
 * @param dst [cv::Mat&] The destination image.
 * @return int Returns 0 on success.
 */
int blur5x5_2(cv::Mat &src, cv::Mat &dst) {
  // Separable filters derived from Filter class
  Filter hFilter({{1, 2, 4, 2, 1}});         // 1x5
  Filter vFilter({{1}, {2}, {4}, {2}, {1}}); // 5x1

  dst = convolution_BGR_seperable_ptr(src, hFilter, vFilter);
  return 0;
}

/**
 * @brief Performs a generalized 2D convolution on a BGR image.
 *
 * Iterates over the image pixels and applies the filter kernel defined in the
 * Filter object. Handles boundary checking and normalization.
 *
 * @param src [cv::Mat&] The source image.
 * @param dst [cv::Mat&] The destination image.
 * @param filter_obj [const Filter&] The filter kernel and properties.
 * @return cv::Mat The destination image.
 */
cv::Mat Convolve_BGR(cv::Mat &src, cv::Mat &dst, const Filter &filter_obj) {
  /*

  */
  int rows = src.rows;
  int cols = src.cols;

  auto filter = filter_obj.matrix();

  int filter_rows = filter_obj.rows;
  int filter_cols = filter_obj.cols;
  int filter_sum = filter_obj.sum;
  if (filter_sum == 0)
    filter_sum = 1;

  int padR = filter_rows / 2;
  int padC = filter_cols / 2;

  dst = cv::Mat::zeros(src.size(), src.type());

  for (int r = 2; r < rows - 2; ++r) {
    for (int c = 2; c < cols - 2; ++c) {
      float sumB = 0.0f, sumG = 0.0f, sumR = 0.0f;

      for (int i = 0; i < filter_rows; ++i) {
        for (int j = 0; j < filter_cols; ++j) {

          int ii = i + r - padR;
          int jj = j + c - padC;

          cv::Vec3b pix = src.at<cv::Vec3b>(ii, jj);
          float filter_val = filter[i][j];

          sumB += pix[0] * filter_val;
          sumG += pix[1] * filter_val;
          sumR += pix[2] * filter_val;
        }
      }
      // Normalize sums
      float clampedB = std::min(std::max(sumB / filter_sum, 0.0f), 255.0f);
      float clampedG = std::min(std::max(sumG / filter_sum, 0.0f), 255.0f);
      float clampedR = std::min(std::max(sumR / filter_sum, 0.0f), 255.0f);

      dst.at<cv::Vec3b>(r, c) =
          cv::Vec3b(static_cast<uchar>(clampedB), static_cast<uchar>(clampedG),
                    static_cast<uchar>(clampedR));
    }
  }

  return dst;
}

/**
 * @brief Performs separable convolution on a BGR image.
 *
 * Applies the horizontal filter pass followed by the vertical filter pass.
 * Uses a pointer-based approach for performance optimization.
 *
 * @param src [cv::Mat&] The source image.
 * @param hFilter [const Filter&] The horizontal filter kernel.
 * @param vFilter [const Filter&] The vertical filter kernel.
 * @return cv::Mat The destination image.
 */
cv::Mat convolution_BGR_seperable_ptr(cv::Mat &src, const Filter &hFilter,
                                      const Filter &vFilter) {
  int rows = src.rows;
  int cols = src.cols;

  cv::Mat temp = cv::Mat::zeros(src.size(), src.type());
  cv::Mat dst = cv::Mat::zeros(src.size(), src.type());

  const auto &hk = hFilter.matrix()[0];
  const auto &vk = vFilter.matrix();

  int hsum = hFilter.sum;
  int vsum = vFilter.sum;

  /* ---------- Horizontal pass ---------- */
  for (int r = 0; r < rows; r++) {
    const cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(r);
    cv::Vec3b *tmpRow = temp.ptr<cv::Vec3b>(r);

    // copy boundaries
    for (int c = 0; c < 2; c++)
      tmpRow[c] = srcRow[c];
    for (int c = cols - 2; c < cols; c++)
      tmpRow[c] = srcRow[c];

    for (int c = 2; c < cols - 2; c++) {
      for (int ch = 0; ch < 3; ch++) {
        int sum = hk[0] * srcRow[c - 2][ch] + hk[1] * srcRow[c - 1][ch] +
                  hk[2] * srcRow[c][ch] + hk[3] * srcRow[c + 1][ch] +
                  hk[4] * srcRow[c + 2][ch];

        tmpRow[c][ch] = sum / hsum;
      }
    }
  }

  /* ---------- Vertical pass ---------- */
  for (int c = 0; c < cols; c++) {
    for (int r = 0; r < 2; r++)
      dst.ptr<cv::Vec3b>(r)[c] = temp.ptr<cv::Vec3b>(r)[c];
    for (int r = rows - 2; r < rows; r++)
      dst.ptr<cv::Vec3b>(r)[c] = temp.ptr<cv::Vec3b>(r)[c];

    for (int r = 2; r < rows - 2; r++) {
      cv::Vec3b &out = dst.ptr<cv::Vec3b>(r)[c];

      for (int ch = 0; ch < 3; ch++) {
        int sum = vk[0][0] * temp.ptr<cv::Vec3b>(r - 2)[c][ch] +
                  vk[1][0] * temp.ptr<cv::Vec3b>(r - 1)[c][ch] +
                  vk[2][0] * temp.ptr<cv::Vec3b>(r)[c][ch] +
                  vk[3][0] * temp.ptr<cv::Vec3b>(r + 1)[c][ch] +
                  vk[4][0] * temp.ptr<cv::Vec3b>(r + 2)[c][ch];

        out[ch] = sum / vsum;
      }
    }
  }

  return dst;
}

// -----------------Task 7------------------
/**
 * Sobel X filter: detects vertical edges (positive right)
 * Horizontal: [-1 0 1]
 * Vertical: [1 2 1]
 * Combined: [-1 0 1; -2 0 2; -1 0 1]
 */
int sobelX3x3(cv::Mat &src, cv::Mat &dst) {
  if (src.empty()) {
    printf("Error: Source image is empty\n");
    return -1;
  }

  // Create destination as 16-bit signed short
  dst.create(src.size(), CV_16SC3);
  dst = cv::Scalar(0, 0, 0);

  // Separable filters
  int horizontal[3] = {-1, 0, 1};
  int vertical[3] = {1, 2, 1};

  // Temporary image for horizontal pass
  cv::Mat temp(src.size(), CV_16SC3, cv::Scalar(0, 0, 0));

  // Horizontal pass: [-1 0 1]
  for (int i = 0; i < src.rows; i++) {
    cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
    cv::Vec3s *tempRow = temp.ptr<cv::Vec3s>(i);

    for (int j = 1; j < src.cols - 1; j++) {
      for (int c = 0; c < 3; c++) {
        int sum = 0;
        for (int k = -1; k <= 1; k++) {
          sum += srcRow[j + k][c] * horizontal[k + 1];
        }
        tempRow[j][c] = sum;
      }
    }
  }

  // Vertical pass: [1 2 1]
  for (int i = 1; i < temp.rows - 1; i++) {
    cv::Vec3s *dstRow = dst.ptr<cv::Vec3s>(i);

    for (int j = 0; j < temp.cols; j++) {
      for (int c = 0; c < 3; c++) {
        int sum = 0;
        for (int k = -1; k <= 1; k++) {
          sum += temp.ptr<cv::Vec3s>(i + k)[j][c] * vertical[k + 1];
        }
        dstRow[j][c] = sum / 4; // Normalize by sum of vertical filter
      }
    }
  }

  return 0;
}

/**
 * Sobel Y filter: detects horizontal edges (positive up)
 * Horizontal: [1 2 1]
 * Vertical: [1 0 -1]
 * Combined: [1 2 1; 0 0 0; -1 -2 -1]
 */
int sobelY3x3(cv::Mat &src, cv::Mat &dst) {
  if (src.empty()) {
    printf("Error: Source image is empty\n");
    return -1;
  }

  // Create destination as 16-bit signed short
  dst.create(src.size(), CV_16SC3);
  dst = cv::Scalar(0, 0, 0);

  // Separable filters
  int horizontal[3] = {1, 2, 1};
  int vertical[3] = {1, 0, -1};

  // Temporary image for horizontal pass
  cv::Mat temp(src.size(), CV_16SC3, cv::Scalar(0, 0, 0));

  // Horizontal pass: [1 2 1]
  for (int i = 0; i < src.rows; i++) {
    cv::Vec3b *srcRow = src.ptr<cv::Vec3b>(i);
    cv::Vec3s *tempRow = temp.ptr<cv::Vec3s>(i);

    for (int j = 1; j < src.cols - 1; j++) {
      for (int c = 0; c < 3; c++) {
        int sum = 0;
        for (int k = -1; k <= 1; k++) {
          sum += srcRow[j + k][c] * horizontal[k + 1];
        }
        tempRow[j][c] = sum;
      }
    }
  }

  // Vertical pass: [1 0 -1]
  for (int i = 1; i < temp.rows - 1; i++) {
    cv::Vec3s *dstRow = dst.ptr<cv::Vec3s>(i);

    for (int j = 0; j < temp.cols; j++) {
      for (int c = 0; c < 3; c++) {
        int sum = 0;
        for (int k = -1; k <= 1; k++) {
          sum += temp.ptr<cv::Vec3s>(i + k)[j][c] * vertical[k + 1];
        }
        dstRow[j][c] = sum / 4; // Normalize by sum of horizontal filter
      }
    }
  }

  return 0;
}
//----------------Task 8------------------
/**
 * Calculate gradient magnitude from Sobel X and Y.
 * Magnitude = sqrt(sx*sx + sy*sy)
 */
/**
 * @brief Calculates the gradient magnitude from horizontal and vertical Sobel
 * images.
 *
 * Computes Euclidean distance: magnitude = sqrt(sx^2 + sy^2).
 *
 * @param sx [cv::Mat&] The Sobel X gradient image (16-bit signed).
 * @param sy [cv::Mat&] The Sobel Y gradient image (16-bit signed).
 * @param dst [cv::Mat&] The output magnitude image (8-bit unsigned).
 * @return int Returns 0 on success, -1 on empty input.
 */
int magnitude(cv::Mat &sx, cv::Mat &sy, cv::Mat &dst) {
  if (sx.empty() || sy.empty()) {
    printf("Error: Input images are empty\n");
    return -1;
  }

  // Create destination as 8-bit unsigned char
  dst.create(sx.size(), CV_8UC3);

  for (int i = 0; i < sx.rows; i++) {
    cv::Vec3s *sxRow = sx.ptr<cv::Vec3s>(i);
    cv::Vec3s *syRow = sy.ptr<cv::Vec3s>(i);
    cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(i);

    for (int j = 0; j < sx.cols; j++) {
      for (int c = 0; c < 3; c++) {
        float mag = sqrt(sxRow[j][c] * sxRow[j][c] + syRow[j][c] * syRow[j][c]);
        // Clamp to 0-255 range
        dstRow[j][c] = cv::saturate_cast<uchar>(mag);
      }
    }
  }

  return 0;
}
// ----------------Task 9--------------------

/**
 * @brief Applies a blur followed by color quantization.
 *
 * Reduces the number of distinct colors in the image associated with spatial
 * blurring, creating a posterized or cartoon-like effect.
 *
 * @param src [cv::Mat&] The source image.
 * @param dst [cv::Mat&] The destination image.
 * @param levels [int] The number of quantization levels per channel.
 * @return int Returns 0 on success.
 */
int blurQuantize(cv::Mat &src, cv::Mat &dst, int levels) {
  // Step 1: blur the image first
  cv::Mat blurred;
  blur5x5_2(src, blurred);

  dst.create(src.size(), src.type());

  int rows = blurred.rows;
  int cols = blurred.cols;

  // bucket size
  int b = 255 / levels;
  if (b == 0)
    b = 1;

  for (int r = 0; r < rows; r++) {
    const cv::Vec3b *srcRow = blurred.ptr<cv::Vec3b>(r);
    cv::Vec3b *dstRow = dst.ptr<cv::Vec3b>(r);

    for (int c = 0; c < cols; c++) {
      for (int ch = 0; ch < 3; ch++) {
        int x = srcRow[c][ch];
        int xt = x / b;
        int xf = xt * b;

        dstRow[c][ch] = cv::saturate_cast<uchar>(xf);
      }
    }
  }

  return 0;
}
