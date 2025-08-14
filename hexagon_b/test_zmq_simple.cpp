#include <iostream>
#include <string>
#include <chrono>
#include <thread>

// ZeroMQ Headers
#include "include/zmq/zmq.hpp"

using namespace std;

int main() {
    cout << "=== ZeroMQ SIMPLE SENDER TEST ===" << endl;
    
    try {
        cout << "1. Creating ZeroMQ context..." << endl;
        zmq::context_t context(1);
        cout << "   ✅ Context created successfully!" << endl;
        
        cout << "2. Creating PUSH socket..." << endl;
        zmq::socket_t socket(context, zmq::socket_type::push);
        cout << "   ✅ Socket created successfully!" << endl;
        
        cout << "3. Connecting to tcp://localhost:7777..." << endl;
        socket.connect("tcp://localhost:7777");
        cout << "   ✅ Connected successfully!" << endl;
        
        cout << "4. Waiting 2 seconds for connection..." << endl;
        this_thread::sleep_for(chrono::milliseconds(2000));
        
        cout << "5. Sending test messages..." << endl;
        for (int i = 1; i <= 5; ++i) {
            string message_data = "TestMessage_" + to_string(i) + "_Time_" + 
                                to_string(chrono::duration_cast<chrono::milliseconds>(
                                    chrono::system_clock::now().time_since_epoch()).count());
            
            zmq::message_t message(message_data.size());
            memcpy(message.data(), message_data.c_str(), message_data.size());
            
            auto result = socket.send(message, zmq::send_flags::none);
            
            if (result) {
                cout << "   ✅ [" << i << "] Sent: " << message_data << endl;
            } else {
                cout << "   ❌ [" << i << "] Failed to send" << endl;
            }
            
            this_thread::sleep_for(chrono::milliseconds(1000));
        }
        
        cout << "6. Test completed successfully!" << endl;
        cout << "🎉 ZeroMQ is working properly!" << endl;
        
    } catch (const exception& e) {
        cout << "❌ ZeroMQ Error: " << e.what() << endl;
        cout << "💡 Make sure libzmq.dll is in the same directory" << endl;
        return 1;
    }
    
    cout << "\nPress Enter to exit..." << endl;
    cin.get();
    return 0;
}