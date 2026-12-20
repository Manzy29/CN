#include <iostream>
#include <algorithm>

using namespace std;

void leaky_bucket() {
    int bucket_size, output_rate, n;
    
    cout << "\n--- LEAKY BUCKET ALGORITHM ---" << endl;
    cout << "Enter bucket size: ";
    cin >> bucket_size;
    cout << "Enter output rate: ";
    cin >> output_rate;
    cout << "Enter number of packets: ";
    cin >> n;

    int bucket = 0;

    for (int i = 0; i < n; i++) {
        int packet;
        cout << "Enter size of packet " << i + 1 << ": ";
        cin >> packet;

        cout << "\nPacket " << i + 1 << " size = " << packet << endl;

        if (bucket + packet > bucket_size) {
            cout << "Packet discarded - Bucket overflow!" << endl;
        } else {
            bucket += packet;
            cout << "Packet added to bucket." << endl;
            cout << "Bucket contains: " << bucket << endl;
        }

        int sent = min(bucket, output_rate);
        bucket -= sent;
        cout << "Packet sent: " << sent << endl;
        cout << "Remaining in bucket: " << bucket << endl;
    }

    // Empty remaining bucket contents after processing input packets
    while (bucket > 0) {
        int sent = min(bucket, output_rate);
        bucket -= sent;
        cout << "\nPacket sent: " << sent << endl;
        cout << "Remaining in bucket: " << bucket << endl;
    }
}

void token_bucket() {
    int bucket_size, token_rate, n;

    cout << "\n--- TOKEN BUCKET ALGORITHM ---" << endl;
    cout << "Enter bucket size: ";
    cin >> bucket_size;
    cout << "Enter token generation rate: ";
    cin >> token_rate;
    cout << "Enter number of packets: ";
    cin >> n;

    int tokens = bucket_size;

    for (int i = 0; i < n; i++) {
        int packet;
        cout << "Enter size of packet " << i + 1 << ": ";
        cin >> packet;

        tokens = min(bucket_size, tokens + token_rate);
        cout << "\nPacket " << i + 1 << " size = " << packet << endl;
        cout << "Available tokens: " << tokens << endl;

        if (packet <= tokens) {
            tokens -= packet;
            cout << "Packet transmitted." << endl;
            cout << "Remaining tokens: " << tokens << endl;
        } else {
            cout << "Packet cannot be transmitted - Not enough tokens." << endl;
        }
    }
}

int main() {
    int choice;

    while (true) {
        cout << "\n========== CONGESTION CONTROL ==========" << endl;
        cout << "1. Leaky Bucket" << endl;
        cout << "2. Token Bucket" << endl;
        cout << "3. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 1) {
            leaky_bucket();
        } else if (choice == 2) {
            token_bucket();
        } else if (choice == 3) {
            cout << "Program terminated." << endl;
            break;
        } else {
            cout << "Invalid choice!" << endl;
        }
    }

    return 0;
}
