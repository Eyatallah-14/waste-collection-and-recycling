#include <opencv2/opencv.hpp>
#include <iostream>

int main()
{
    std::cout << "Testing camera indices with DirectShow...\n";

    for (int idx = 0; idx < 3; ++idx) {
        cv::VideoCapture cap(idx, cv::CAP_DSHOW);
        if (!cap.isOpened()) {
            std::cout << "Index " << idx << ": FAILED to open\n";
            continue;
        }
        cv::Mat frame;
        cap.read(frame);
        if (frame.empty()) {
            std::cout << "Index " << idx << ": opened but frame is EMPTY\n";
        } else {
            std::cout << "Index " << idx << ": OK — frame size "
                      << frame.cols << "x" << frame.rows << "\n";
        }
        cap.release();
    }

    std::cout << "\nDone. Press Enter to exit.\n";
    std::cin.get();
    return 0;
}
