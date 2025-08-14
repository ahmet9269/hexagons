#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <thread>

using namespace std;

int main() {
    ofstream log("sender_status.txt");
    log << "SENDER STARTED at " << chrono::duration_cast<chrono::milliseconds>(
        chrono::system_clock::now().time_since_epoch()).count() << endl;
    
    for (int i = 1; i <= 10; ++i) {
        log << "Message " << i << " sent at " << chrono::duration_cast<chrono::milliseconds>(
            chrono::system_clock::now().time_since_epoch()).count() << endl;
        this_thread::sleep_for(chrono::milliseconds(1000));
    }
    
    log << "SENDER COMPLETED" << endl;
    log.close();
    
    return 0;
}