
/* Write a program to sort frames using
   appropriate sorting techniques */

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdlib>
#include <ctime>
using namespace std;

struct Frame {
    int seqNo;
    string data;
};

int main() {
    string message;
    int chunkSize;
    vector<Frame> frames;

    cout << "Enter the message to be transmitted: ";
    getline(cin, message);

    cout << "Enter the frame chunk size: ";
    cin >> chunkSize;

    if (!cin || chunkSize <= 0 || message.empty()) {
        cout << "Invalid message or chunk size!" << endl;
        return 1;
    }

    // Fragment the message into frames
    int seq = 0;

    for (size_t i = 0; i < message.length(); i += chunkSize) {
        Frame f;
        f.seqNo = seq++;
        f.data = message.substr(i, chunkSize);
        frames.push_back(f);
    }

    int n = frames.size();

    // Randomly shuffle the frames
    srand(time(0));

    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        swap(frames[i], frames[j]);
    }

    cout << "\nFrames received out of order:\n";
    cout << "Seq No\tData\n";

    for (int i = 0; i < n; i++) {
        cout << frames[i].seqNo << "\t"
             << frames[i].data << endl;
    }

    // Bubble Sort based on sequence numbers
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (frames[j].seqNo > frames[j + 1].seqNo) {
                swap(frames[j], frames[j + 1]);
            }
        }
    }

    cout << "\nFrames after sorting:\n";
    cout << "Seq No\tData\n";

    for (int i = 0; i < n; i++) {
        cout << frames[i].seqNo << "\t"
             << frames[i].data << endl;
    }

    // Reconstruct the original message
    cout << "\nReconstructed Message: ";

    for (int i = 0; i < n; i++) {
        cout << frames[i].data;
    }

    cout << endl;

    return 0;
}
