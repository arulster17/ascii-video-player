#include <opencv2/opencv.hpp>
#include <iostream>
#include <chrono>
#include <thread>

using std::cout;
using std::endl;
using std::string;
//using clock = std::chrono::steady_clock;
using namespace std::chrono;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        cout << "Usage: ./app <filename>" << endl; return 1;
    }

    using clock = std::chrono::steady_clock;
    const clock::duration period = std::chrono::nanoseconds(66'666'666);
    auto next = clock::now();

    string allchars =  " `.-':_,^=;><+!rc*/z?sLTv)J7(|Fi{C}fI31tlu[neoZ5Yxjya]2ESwqkP6h9d4VpOGbUAKXHm8RD#$Bg0MNWQ%&@";
    cv::VideoCapture cap(argv[1]);
    if (!cap.isOpened()) {
        cout << "open failed" << endl; return 1;
    }

    int width  = (int)cap.get(cv::CAP_PROP_FRAME_WIDTH);
    int height = (int)cap.get(cv::CAP_PROP_FRAME_HEIGHT);
    double fps = cap.get(cv::CAP_PROP_FPS);

    cv::Mat frame;                              // BGR8 interleaved
    int fc = 0;
    while (cap.read(frame)) {

        fc++;
        if (fc % 2 != 0) continue;

        system("clear");


        // raw pointer to pixels
        const uint8_t* data = frame.data;       // size = frame.rows * frame.step

        int rows = frame.rows, cols = frame.cols, stride = frame.step;
        
        cout << endl;
        for (int y = 0; y < rows; y += 10) {
            for (int x = 0; x <= cols; x += 5) {
                auto B = data[y*stride + 3*x + 0];
                auto G = data[y*stride + 3*x + 1];
                auto R = data[y*stride + 3*x + 2];
                
                int avg = floor((B+G+R)*91.0/(765.0)); // 0-255 -> 0 to 91
                cout << allchars.at(3*(avg/3));
            }
            cout << endl;
        }
        next += period;
        auto now = clock::now();
        if (now < next) std::this_thread::sleep_until(next);

    }
    cout << "frame count: " << fc;
}