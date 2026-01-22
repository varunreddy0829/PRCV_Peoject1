/*
Name: Varun Reddy Patlolla
*/


#include <cstdio>
#include <cstring>


#include "opencv2/opencv.hpp" //general openCV header file

int main (int argc, char *argv[]) {

    cv::Mat src; // Creating(allocating memory for) an object of type cv::matrix
    char filename[256];

    //Checking if user provided filename
    if (argc < 2){
        printf("Usage: %s <image filename>\n", argv[0]);
        exit(-1);
    }

    //Storing FIlename
    strcpy(filename, argv[1]);

    //Reading Image
    src = cv::imread(filename);

    // Chekcing if image is read successfully
    if(src.data == NULL){
        printf("Unable to read the image %s\n",filename);
        exit(-2);
    }

    //Showing Image
    cv::imshow(filename, src);

    //Wait for a  keypress
    int k;
    do {
        k = cv::waitKey(0) ;
    } while (k != 'q' && k!= 'Q');


    cv::destroyWindow(filename);

    return (0);
}