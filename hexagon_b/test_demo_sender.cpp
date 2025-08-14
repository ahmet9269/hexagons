#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <random>
#include <iomanip>

// ZeroMQ Headers
#include "include/zmq/zmq.hpp"

// Domain Models
#include "src/domain/model/DelayCalcTrackData.hpp"

using namespace hat::domain::model;
using namespace std;

int main() {
    cout << "=======================================" << endl;
    cout << "   hexagon_b - ZeroMQ DATA SENDER    " << endl;
    cout << "=======================================" << endl;
    cout << "Target: tcp://localhost:7777" << endl;
    cout << "Sending DelayCalcTrackData to cpp_hat..." << endl;
    cout << "=======================================" << endl;
    
    try {
        // ZeroMQ Context ve Socket
        zmq::context_t context(1);
        zmq::socket_t socket(context, zmq::socket_type::push);
        
        // Connect to cpp_hat
        socket.connect("tcp://localhost:7777");
        cout << "✅ SENDER READY - Connected to cpp_hat" << endl;
        
        // Connection için bekle
        cout << "⏳ Waiting 2 seconds for connection..." << endl;
        this_thread::sleep_for(chrono::milliseconds(2000));
        cout << "---------------------------------------" << endl;
        
        // Random number generators
        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<double> vel_dist(-50.0, 50.0);
        uniform_real_distribution<double> pos_dist(-1000.0, 1000.0);
        uniform_int_distribution<int> track_id_dist(1000, 9999);
        
        for (int i = 1; i <= 15; ++i) {
            // DelayCalcTrackData oluştur
            DelayCalcTrackData track_data;
            track_data.setId(track_id_dist(gen));
            track_data.setVelocity(abs(vel_dist(gen)));
            track_data.setPosition(abs(pos_dist(gen)));
            
            // ECEF coordinates
            track_data.setXVelocityECEF(vel_dist(gen));
            track_data.setYVelocityECEF(vel_dist(gen));
            track_data.setZVelocityECEF(vel_dist(gen));
            track_data.setXPositionECEF(pos_dist(gen) * 1000);
            track_data.setYPositionECEF(pos_dist(gen) * 1000);
            track_data.setZPositionECEF(pos_dist(gen) * 1000);
            
            // Time fields
            auto current_time = chrono::duration_cast<chrono::milliseconds>(
                chrono::system_clock::now().time_since_epoch()).count();
            track_data.setUpdateTime(current_time);
            track_data.setOriginalUpdateTime(current_time - 100);
            track_data.setFirstHopSentTime(current_time - 50);
            track_data.setFirstHopDelayTime(50);
            track_data.setSecondHopSentTime(current_time);
            
            // Serialize edilmiş veri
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
            
            // Zamanı al
            auto now = chrono::system_clock::now();
            auto time_t = chrono::system_clock::to_time_t(now);
            auto ms = chrono::duration_cast<chrono::milliseconds>(now.time_since_epoch()) % 1000;
            
            cout << "📤 [" << i << "/15] SENDING DATA:" << endl;
            cout << "   Time: " << put_time(localtime(&time_t), "%H:%M:%S") << "." << setfill('0') << setw(3) << ms.count() << endl;
            cout << "   Track ID: " << track_data.getId() << endl;
            cout << "   Speed: " << fixed << setprecision(1) << track_data.getECEFSpeed() << " m/s" << endl;
            cout << "   Position: (" << fixed << setprecision(0) 
                 << track_data.getXPositionECEF() << ", "
                 << track_data.getYPositionECEF() << ", "
                 << track_data.getZPositionECEF() << ")" << endl;
            cout << "   Size: " << serialized_data.size() << " bytes" << endl;
            
            // ZeroMQ ile gönder
            zmq::message_t message(serialized_data.size());
            memcpy(message.data(), serialized_data.c_str(), serialized_data.size());
            
            auto result = socket.send(message, zmq::send_flags::none);
            
            if (result) {
                cout << "   Status: ✅ SENT successfully!" << endl;
            } else {
                cout << "   Status: ❌ FAILED to send" << endl;
            }
            
            cout << "---------------------------------------" << endl;
            
            // 1 saniye bekle
            this_thread::sleep_for(chrono::milliseconds(1000));
        }
        
        cout << "🎉 TRANSMISSION COMPLETED!" << endl;
        cout << "   Total Messages Sent: 15" << endl;
        cout << "   Data Type: DelayCalcTrackData" << endl;
        cout << "=======================================" << endl;
        
    } catch (const exception& e) {
        cout << "❌ ZeroMQ Error: " << e.what() << endl;
        return 1;
    }
    
    cout << "Press Enter to exit..." << endl;
    cin.get();
    return 0;
}