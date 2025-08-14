#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <fstream>

// ZeroMQ Headers
#include "include/zmq/zmq.hpp"

using namespace std;

int main() {
    // Log file oluştur
    ofstream log_file("zmq_sender_log.txt", ios::app);
    
    cout << "=== MANUAL ZeroMQ SENDER ===" << endl;
    log_file << "=== MANUAL ZeroMQ SENDER STARTED ===" << endl;
    
    try {
        // ZeroMQ Context ve Socket
        zmq::context_t context(1);
        zmq::socket_t socket(context, zmq::socket_type::push);
        
        // Connect to receiver
        socket.connect("tcp://localhost:7777");
        cout << "Connected to tcp://localhost:7777" << endl;
        log_file << "Connected to tcp://localhost:7777" << endl;
        
        // Connection için bekle
        this_thread::sleep_for(chrono::milliseconds(1000));
        
        cout << "Starting to send messages..." << endl;
        log_file << "Starting to send messages..." << endl;
        
        for (int i = 1; i <= 20; ++i) {
            // Basit mesaj oluştur
            string message_data = "TestMessage{id:" + to_string(i) + 
                                ",time:" + to_string(chrono::duration_cast<chrono::milliseconds>(
                                    chrono::system_clock::now().time_since_epoch()).count()) + "}";
            
            // ZeroMQ ile gönder
            zmq::message_t message(message_data.size());
            memcpy(message.data(), message_data.c_str(), message_data.size());
            
            auto result = socket.send(message, zmq::send_flags::none);
            
            if (result) {
                cout << "[" << i << "] Sent: " << message_data << endl;
                log_file << "[" << i << "] Sent: " << message_data << endl;
                log_file.flush();
            } else {
                cout << "[" << i << "] Failed to send" << endl;
                log_file << "[" << i << "] Failed to send" << endl;
            }
            
            // 500ms bekle
            this_thread::sleep_for(chrono::milliseconds(500));
        }
        
        cout << "Finished sending 20 messages" << endl;
        log_file << "Finished sending 20 messages" << endl;
        
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
        log_file << "Error: " << e.what() << endl;
    }
    
    log_file.close();
    cout << "Check zmq_sender_log.txt for details" << endl;
    
    // Pause
    cout << "Press Enter to exit..." << endl;
    cin.get();
    
    return 0;
}