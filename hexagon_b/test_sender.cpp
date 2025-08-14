#include <iostream>
#include <chrono>

// Domain model test
#include "src/domain/model/DelayCalcTrackData.hpp"

using namespace hat::domain::model;

int main() {
    std::cout << "=== HaT-B Sender Test ===" << std::endl;
    
    try {
        // DelayCalcTrackData oluştur ve test et
        auto now = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()).count();
        
        DelayCalcTrackData test_data(
            1,                  // id
            25.5,               // velocity
            500.0,              // position
            now,                // time_field
            150,                // track_id
            15.0, 20.0, 5.0,    // velocity ECEF
            200.0, 300.0, 100.0, // position ECEF
            now,                // update_time
            now - 200,          // original_update_time
            now - 100,          // first_hop_sent_time
            now - 80,           // first_hop_delay_time
            now - 50            // second_hop_sent_time
        );
        
        std::cout << "✓ DelayCalcTrackData created successfully!" << std::endl;
        std::cout << "  Track ID: " << test_data.getTrackId() << std::endl;
        std::cout << "  ECEF Speed: " << test_data.getECEFSpeed() << " m/s" << std::endl;
        std::cout << "  Valid: " << (test_data.isValid() ? "Yes" : "No") << std::endl;
        
        std::cout << "\n🎯 hexagon_b Ready to Send Data!" << std::endl;
        std::cout << "📡 Target: cpp_hat system (port 7777)" << std::endl;
        std::cout << "📊 Data Model: DelayCalcTrackData" << std::endl;
        
        std::cout << "\n=== Next Steps ===" << std::endl;
        std::cout << "1. Run cpp_hat (receiver) first:" << std::endl;
        std::cout << "   cd ../cpp_hat && ./hat_app" << std::endl;
        std::cout << "2. Then run hexagon_b (sender):" << std::endl;
        std::cout << "   ./hat_b_app" << std::endl;
        
        return 0;
        
    } catch (const std::exception& e) {
        std::cerr << "❌ Error: " << e.what() << std::endl;
        return 1;
    }
}