/*
Name: Varun Reddy Patlolla
Date:

*/

#include <cstdio>
#include <cstring>
#include <string>
#include <filesystem>
#include "faceDetect.h"


#include "opencv2/opencv.hpp" //General openCV header file

#include "filter.h"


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
    cv::Mat output;
    cv::Mat grey;
    std::vector<cv::Rect> faces;
    cv::Rect last(0,0,0,0);

    cv::Mat* currentImage;

    char lastKey = 0;

    for(;;){
        *capdev >> frame;
        if(frame.empty()) break;

        char key = cv::waitKey(10);
        if(key == 'q') break;
        if(key == 'e') lastKey = 'e';
        if(key == 'v') lastKey = 'v';
        if(key == 'b') lastKey = 'b';
        if(key == 'i') lastKey = 'i';

        if(key=='f') lastKey = 'f'; //Detecting Faces key
        if(key == 'n') lastKey = 'n';  // normal display


        //Task5: Sepia Tone Filter
        if(lastKey == 'e'){
            SepiaToneFilter(frame, output);
            currentImage = &output;
        } else if(lastKey == 'v'){
            blur5x5_1(frame,output);
            currentImage = &output;
        }else if(lastKey == 'b'){
            blur5x5_2(frame,output);
            currentImage = &output;
        }else if(lastKey == 'i'){
            blurQuantize(frame,output,10);
            currentImage = &output;
        }else if(lastKey == 'f'){
            //Convert the image to greyscale
            cv::cvtColor(frame, grey,cv::COLOR_BGR2GRAY,0);

            //Detect Faces
            detectFaces(grey,faces);

            //Draw boxes around faces
            drawBoxes(frame, faces);

            // add a little smoothing by averaging the last two detections
            if( faces.size() > 0 ) {
                last.x = (faces[0].x + last.x)/2;
                last.y = (faces[0].y + last.y)/2;
                last.width = (faces[0].width + last.width)/2;
                last.height = (faces[0].height + last.height)/2;
            }
            currentImage = &frame;
        }else{
            currentImage = &frame;
        }

        cv::imshow("Video", *currentImage);

        if(key == 's') saveUniqueImage(*currentImage);
    }
    printf("Terminating\n");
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
