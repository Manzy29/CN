#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

int main()
{
    int current_queue = 0;
    int min_th = 5;
    int max_th = 15;
    int max_capacity = 20;

    srand(time(0));
    cout << "--- Starting RED Traffic Simulation ---\n\n";

    for (int i = 1; i <= 25; i++)
    {
        cout << "Packet #" << i
             << " (Current Queue: " << current_queue << ") -> ";
        if (current_queue >= max_capacity)
        {
            cout << "DROPPED (Buffer is full!)\n";
        }
        else if (current_queue < min_th)
        {
            current_queue++;
            cout << "ENQUEUED (Queue is safe)\n";
        }
        else if (current_queue > max_th)
        {
            cout << "DROPPED (Queue is too high!)\n";
        }
        else
        {
            int random_drop = rand() % 2;

            if (random_drop == 1)
            {
                cout << "DROPPED (Random Early Detection)\n";
            }
            else
            {
                current_queue++;
                cout << "ENQUEUED (Lucky random pass)\n";
            }
        }
        if (i % 2 == 0 && current_queue > 0)
        {
            current_queue--;
        }
    }

    return 0;
}
