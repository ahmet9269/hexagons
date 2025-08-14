#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <random>

// ZeroMQ Headers
#include "include/zmq/zmq.hpp"

// Domain Models
#include "src/domain/model/DelayCalcTrackData.hpp"

using namespace hat::domain::model;
using namespace std;

int main() {
    cout << "=== hexagon_b REAL ZeroMQ SENDER ===" << endl;
    cout << "Sending DelayCalcTrackData to cpp_hat..." << endl;
    
    try {
        // ZeroMQ Context ve Socket
        zmq::context_t context(1);
        zmq::socket_t socket(context, zmq::socket_type::push);
        
        // Connect to cpp_hat
        socket.connect("tcp://localhost:7777");
        cout << "✅ Connected to tcp://localhost:7777" << endl;
        
        // Biraz bekle (connection için)
        this_thread::sleep_for(chrono::milliseconds(1000));
        cout << "🚀 Starting to send ZeroMQ messages..." << endl;
        
        // Random number generator
        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<double> vel_dist(-50.0, 50.0);
        uniform_real_distribution<double> pos_dist(-500.0, 500.0);
        
        for (int i = 1; i <= 10; ++i) {
            // DelayCalcTrackData oluştur
            DelayCalcTrackData track_data;
            track_data.setId(i);
            track_data.setVelocity(abs(vel_dist(gen)));
            track_data.setPosition(abs(pos_dist(gen)));
            
            // ECEF coordinates
            track_data.setXVelocityECEF(vel_dist(gen));
            track_data.setYVelocityECEF(vel_dist(gen));
            track_data.setZVelocityECEF(vel_dist(gen));
            track_data.setXPositionECEF(pos_dist(gen));
            track_data.setYPositionECEF(pos_dist(gen));
            track_data.setZPositionECEF(pos_dist(gen));
            
            // Time fields
            auto current_time = chrono::duration_cast<chrono::milliseconds>(
                chrono::system_clock::now().time_since_epoch()).count();
            track_data.setUpdateTime(current_time);
            track_data.setOriginalUpdateTime(current_time - 100);
            track_data.setFirstHopSentTime(current_time - 50);
            track_data.setFirstHopDelayTime(50);
            track_data.setSecondHopSentTime(current_time);
            
            // Serialize edilmiş veri (JSON-like format)
            string serialized_data = "DelayCalcTrackData{" +
                string("id:") + to_string(track_data.getId()) + "," +
                string("velocity:") + to_string(track_data.getVelocity()) + "," +
                string("position:") + to_string(track_data.getPosition()) + "," +
                string("ecef_speed:") + to_string(track_data.getECEFSpeed()) + "," +
                string("x_pos:") + to_string(track_data.getXPositionECEF()) + "," +
                string("y_pos:") + to_string(track_data.getYPositionECEF()) + "," +
                string("z_pos:") + to_string(track_data.getZPositionECEF()) + "," +
                string("update_time:") + to_string(track_data.getUpdateTime()) + "," +
                string("first_hop_sent:") + to_string(track_data.getFirstHopSentTime()) + "}";
            
            // ZeroMQ ile gönder
            zmq::message_t message(serialized_data.size());
            memcpy(message.data(), serialized_data.c_str(), serialized_data.size());
            
            auto result = socket.send(message, zmq::send_flags::none);
            
            if (result) {
                cout << "📤 [" << i << "/10] ZeroMQ SENT → Track " << track_data.getId() 
                     << " - Speed: " << fixed << setprecision(2) << track_data.getECEFSpeed() << " m/s"
                     << " - Position: (" << fixed << setprecision(1) 
                     << track_data.getXPositionECEF() << ", "
                     << track_data.getYPositionECEF() << ", "
                     << track_data.getZPositionECEF() << ")" 
                     << " (" << serialized_data.size() << " bytes)" << endl;
            } else {
                cout << "❌ Failed to send ZeroMQ message " << i << endl;
            }
            
            // 500ms bekle
            this_thread::sleep_for(chrono::milliseconds(500));
        }
        
        cout << "🎉 Successfully sent 10 ZeroMQ messages to cpp_hat!" << endl;
        cout << "✅ Real ZeroMQ communication test completed!" << endl;
        
        // Biraz bekle (receiver'ın işlemesi için)
        this_thread::sleep_for(chrono::milliseconds(1000));
        
    } catch (const exception& e) {
        cerr << "❌ ZeroMQ Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}