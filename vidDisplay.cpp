/*
Name: Varun Reddy Patlolla
*/

#include <cstdio>
#include <cstring>
#include <string>
#include <filesystem>


#include "opencv2/opencv.hpp" //General openCV header file


//Function Prototype
void saveUniqueImage(const cv::Mat& frame);

int main (int argc, char *argv[]){

    cv::VideoCapture *capdev; // Creating a pointer that can potentially store address to cv::VideoCapture

    //Open the video device
    capdev = new cv::VideoCapture(0); //Allocating memory on heap for cv::VideoCapture Object; Open the webcam there; capdev holds address to this heap memory
    //Check if the video device is opened or not
    if(!capdev->isOpened()){
        printf("Unable to open video device\n");
        return(-1);
    }

    // Get some Properties of the image
    cv:: Size refS((int)capdev->get(cv::CAP_PROP_FRAME_WIDTH), 
                   (int)capdev->get(cv::CAP_PROP_FRAME_HEIGHT));
    printf("Expected size: %d %d\n", refS.width, refS.height);

    cv::namedWindow("Video",1);
    cv::Mat frame;

    for(;;){
            *capdev >> frame; // (operator '>>' overloading == capdev -> read(frame)) get a new frame from the camera, treat as a stream
            if(frame.empty() ){
                printf("frame is empty\n");
                break;
            }
            cv::imshow("Video", frame);

            // See if there is a waiting keystroke
            char key = cv::waitKey(10); //Wait for a keystroke or atleast 10ms before iterating again or go to next line
            if(key == 'q') {
                break;
            }
            if(key == 's'){
                saveUniqueImage(frame);
            }

    }
    delete capdev;

    return (0);
}


/**
 * The 'saveUniqueImage' function saves the image frame to the directory with a unique filename.
 * The filename pattern is "capture_<number>.png", where number increments to avoid overwriting existing files
 * 
 * The function automatically find the next available filename to save the image.
 * 
 * @param frame [const cv::Mat&] The image to save (an openCV matrix, constant reference)
 */

void saveUniqueImage(const cv::Mat& frame){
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
