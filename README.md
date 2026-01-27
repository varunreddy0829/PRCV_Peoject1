# CS 5330 – Project 1: Video Special Effects

## Author(s)
- Name: Varun Reddy Patlolla
- Group Member(s): Sushma Ramesh

## Submitted Files
- Source files:
  - `imgDisplay.cpp`
  - `vidDisplay.cpp`
  - `filters.cpp`
  - `filters.h`
  - `customEffects.cpp`
  - `customEffects.h`
  - `utils.cpp`
  - `utils.h`
  - `extensions.cpp`
  - `extensions.h`
  - 'Makefile'
- PDF report
- README.md and README.pdf (pdf version of this file)

## Video Links
- No external video links submitted.

## Time Travel Days
 **Yes — we are using 1 time travel day.** 

## Code Structure & Notes
- Helper functions for **Task 12** are implemented in:
  - `customEffects.cpp`
- Helper functions for the **extension components** are implemented in:
  - `extensions.cpp`
- A **generalized filter object** is implemented to support convolution-based filtering:
  - Located in `utils.cpp`
  - Used for constructing and applying multiple image filters in a reusable manner

## Additional Notes
- The project was tested on a Linux and Mac os system using OpenCV with C++ API.
- Makefile is used to compile the project. It is also submitted.
