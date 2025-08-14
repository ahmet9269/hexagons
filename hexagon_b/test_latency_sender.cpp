#include <iostream>
#include <chrono>
#include <thread>
#include "include/zmq/zmq.hpp"

using namespace std;

int main() {
    cout << "=== ZeroMQ LATENCY TEST SENDER ===" << endl;
    
    try {
        zmq::context_t context(1);
        zmq::socket_t socket(context, zmq::socket_type::push);
        
        // PERFORMANS OPTİMİZASYONLARI
        int linger = 0;
        socket.set(zmq::sockopt::linger, linger);
        
        int hwm = 1000;
        socket.set(zmq::sockopt::sndhwm, hwm);
        
        socket.connect("tcp://localhost:7777");
        cout << "Connected to tcp://localhost:7777" << endl;
        
        // Connection için kısa bekleme
        this_thread::sleep_for(chrono::milliseconds(100));
        
        cout << "Starting latency test..." << endl;
        
        for (int i = 1; i <= 100; ++i) {
            // Yüksek hassasiyetli zaman ölçümü
            auto send_time = chrono::high_resolution_clock::now();
            auto send_time_ms = chrono::duration_cast<chrono::nanoseconds>(
                send_time.time_since_epoch()).count();
            
            // Minimal mesaj
            string message = "PING:" + to_string(send_time_ms);
            
            zmq::message_t zmq_msg(message.size());
            memcpy(zmq_msg.data(), message.c_str(), message.size());
            
            auto result = socket.send(zmq_msg, zmq::send_flags::dontwait);
            
            if (result) {
                cout << "[" << i << "] SENT at " << send_time_ms << " ns" << endl;
            } else {
                cout << "[" << i << "] SEND FAILED" << endl;
            }
            
            // Minimal gecikme
            this_thread::sleep_for(chrono::milliseconds(100));
        }
        
        cout << "Latency test completed!" << endl;
        
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}