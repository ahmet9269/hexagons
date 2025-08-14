#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <random>
#include <iomanip>
#include <atomic>
#include <csignal>

// ZeroMQ Headers
#include "include/zmq/zmq.hpp"

// Domain Models
#include "src/domain/model/DelayCalcTrackData.hpp"

using namespace hat::domain::model;
using namespace std;

// Global flag for graceful shutdown
atomic<bool> running(true);

void signalHandler(int signal) {
    cout << "\n🛑 Shutdown signal received. Stopping sender..." << endl;
    running = false;
}

int main() {
    // Signal handler for graceful shutdown
    signal(SIGINT, signalHandler);
    
    cout << "=== hexagon_b CONTINUOUS ZeroMQ SENDER ===" << endl;
    cout << "📡 Periyodik DelayCalcTrackData gönderimi (saniyede 3 kere)" << endl;
    cout << "🔄 Sürekli çalışır - durdurmak için Ctrl+C basın" << endl;
    cout << "========================================" << endl;
    
    try {
        // ZeroMQ Context ve Socket
        zmq::context_t context(1);
        zmq::socket_t socket(context, zmq::socket_type::push);
        
        // Connect to cpp_hat
        socket.connect("tcp://localhost:7777");
        cout << "✅ ZeroMQ Connected to tcp://localhost:7777" << endl;
        
        // Connection için biraz bekle
        this_thread::sleep_for(chrono::milliseconds(1000));
        cout << "🚀 Starting continuous data transmission..." << endl;
        cout << "----------------------------------------" << endl;
        
        // Random number generators
        random_device rd;
        mt19937 gen(rd());
        uniform_real_distribution<double> vel_dist(-100.0, 100.0);  // -100 to +100 m/s
        uniform_real_distribution<double> pos_dist(-1000.0, 1000.0); // -1000 to +1000 meters
        uniform_int_distribution<int> track_id_dist(1000, 9999);
        
        int message_count = 0;
        auto start_time = chrono::steady_clock::now();
        
        // Saniyede 3 kere = 333.33ms interval
        const chrono::milliseconds send_interval(333);
        
        while (running) {
            auto loop_start = chrono::steady_clock::now();
            
            // DelayCalcTrackData oluştur
            DelayCalcTrackData track_data;
            track_data.setId(track_id_dist(gen));
            track_data.setVelocity(abs(vel_dist(gen)));
            track_data.setPosition(abs(pos_dist(gen)));
            
            // ECEF coordinates - gerçekçi değerler
            track_data.setXVelocityECEF(vel_dist(gen));
            track_data.setYVelocityECEF(vel_dist(gen));
            track_data.setZVelocityECEF(vel_dist(gen));
            track_data.setXPositionECEF(pos_dist(gen) * 1000); // km scale
            track_data.setYPositionECEF(pos_dist(gen) * 1000);
            track_data.setZPositionECEF(pos_dist(gen) * 1000);
            
            // Time fields - GERÇEK GECİKME ÖLÇÜMÜ İÇİN
            auto send_time = chrono::duration_cast<chrono::milliseconds>(
                chrono::system_clock::now().time_since_epoch()).count();
            
            // KRITIK: Gönderme zamanını kaydet
            track_data.setUpdateTime(send_time);                    // Şu anki zaman
            track_data.setOriginalUpdateTime(send_time - 100);      // 100ms önceki zaman
            track_data.setFirstHopSentTime(send_time);              // GÖNDERİM ZAMANI (hexagon_b)
            track_data.setFirstHopDelayTime(0);                     // Henüz gecikme yok
            track_data.setSecondHopSentTime(send_time);             // Gönderim zamanı
            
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
            
            auto result = socket.send(message, zmq::send_flags::dontwait);
            
            message_count++;
            
            if (result) {
                // Her 10 mesajda bir detaylı bilgi göster
                if (message_count % 10 == 0) {
                    cout << "📤 [" << message_count << "] ZeroMQ SENT → Track " << track_data.getId() 
                         << " - Speed: " << fixed << setprecision(1) << track_data.getECEFSpeed() << " m/s"
                         << " - 🕒 Sent Time: " << send_time << " ms"
                         << " - Pos: (" << fixed << setprecision(0) 
                         << track_data.getXPositionECEF() << ", "
                         << track_data.getYPositionECEF() << ", "
                         << track_data.getZPositionECEF() << ")" 
                         << " (" << serialized_data.size() << " bytes)" << endl;
                } else {
                    // Kısa bilgi - GÖNDERİM ZAMANI İLE
                    cout << "📡 [" << message_count << "] → Track " << track_data.getId() 
                         << " | Speed: " << fixed << setprecision(1) << track_data.getECEFSpeed() << " m/s"
                         << " | 🕒 " << send_time << " ms" << endl;
                }
            } else {
                cout << "⚠️  [" << message_count << "] Failed to send (non-blocking)" << endl;
            }
            
            // Timing statistics (her 30 mesajda bir)
            if (message_count % 30 == 0) {
                auto elapsed = chrono::steady_clock::now() - start_time;
                auto seconds = chrono::duration_cast<chrono::seconds>(elapsed).count();
                if (seconds > 0) {
                    double rate = static_cast<double>(message_count) / seconds;
                    cout << "📊 Statistics: " << message_count << " messages in " << seconds 
                         << "s (Rate: " << fixed << setprecision(2) << rate << " msg/s)" << endl;
                    cout << "----------------------------------------" << endl;
                }
            }
            
            // Saniyede 3 kere için timing
            auto loop_duration = chrono::steady_clock::now() - loop_start;
            if (loop_duration < send_interval) {
                this_thread::sleep_for(send_interval - loop_duration);
            }
        }
        
        cout << "\n🎯 Final Statistics:" << endl;
        auto total_elapsed = chrono::steady_clock::now() - start_time;
        auto total_seconds = chrono::duration_cast<chrono::seconds>(total_elapsed).count();
        if (total_seconds > 0) {
            double final_rate = static_cast<double>(message_count) / total_seconds;
            cout << "   - Total Messages: " << message_count << endl;
            cout << "   - Total Time: " << total_seconds << " seconds" << endl;
            cout << "   - Average Rate: " << fixed << setprecision(2) << final_rate << " msg/s" << endl;
        }
        
        cout << "✅ ZeroMQ Continuous Sender stopped gracefully!" << endl;
        
    } catch (const exception& e) {
        cerr << "❌ ZeroMQ Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}