/*
Name(s): Varun Reddy Patlolla, Sushma Ramesh
Date: 2026-01-25

Description: A header file that has function prototypes for the utilities
functionality for the PRCV project. Used exclusively for the Filter class in
this project.
*/

#pragma once
#include <vector>

class Filter {
public:
  // Constructor with optional matrix parameter; defaults to built-in filter
  Filter(const std::vector<std::vector<float>> &mat = getDefaultFilter());

  // Getter for the filter matrix
  const std::vector<std::vector<float>> &matrix() const;

  int rows;
  int cols;
  float sum;

private:
  std::vector<std::vector<float>> matrix_;

  // Returns the default filter matrix
  static const std::vector<std::vector<float>> &getDefaultFilter();
};
