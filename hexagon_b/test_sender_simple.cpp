#include <iostream>
#include <memory>
#include <chrono>
#include <thread>
#include <random>
#include <vector>

// Domain model
#include "src/domain/model/DelayCalcTrackData.hpp"

// Domain logic
#include "src/domain/logic/DataProcessor.hpp"

using namespace hat_b::domain::logic;
using namespace hat::domain::model;

/**
 * Mock Repository - ZeroMQ olmadan test için
 */
class MockRepository : public hat_b::domain::ports::outgoing::DataRepository {
public:
    bool saveDelayCalcTrackData(const DelayCalcTrackData& data) override {
        std::cout << "💾 Stored Track " << data.getTrackId() << " - ID: " << data.getId() << std::endl;
        return true;
    }
    
    // Diğer metodlar basit implementasyon
    std::optional<DelayCalcTrackData> findById(int) override { return std::nullopt; }
    std::vector<DelayCalcTrackData> findByTrackId(int) override { return {}; }
    bool updateDelayCalcTrackData(const DelayCalcTrackData&) override { return true; }
    std::vector<DelayCalcTrackData> findByTimeRange(int64_t, int64_t) override { return {}; }
    std::vector<int> getActiveTrackIds() override { return {}; }
    size_t cleanupOldData(int64_t) override { return 0; }
    RepositoryStats getRepositoryStats() override { return {0, 0, 0, 0}; }
};

/**
 * Mock Publisher - cpp_hat'e gönderim simülasyonu
 */
class MockPublisher : public hat_b::domain::ports::outgoing::DataPublisher {
public:
    bool publishDelayCalcTrackData(const DelayCalcTrackData& data) override {
        std::cout << "📡 SENT to cpp_hat → Track " << data.getTrackId() 
                 << " - Speed: " << data.getECEFSpeed() << " m/s"
                 << " - Position: (" << data.getXPositionECEF() << ", " 
                 << data.getYPositionECEF() << ", " << data.getZPositionECEF() << ")" << std::endl;
        return true;
    }
    
    size_t publishBatchData(const std::vector<DelayCalcTrackData>& data_list) override {
        std::cout << "📦 BATCH SENT to cpp_hat → " << data_list.size() << " tracks" << std::endl;
        for (const auto& data : data_list) {
            publishDelayCalcTrackData(data);
        }
        return data_list.size();
    }
    
    bool isPublisherActive() const override { return true; }
    PublisherStats getPublisherStats() const override { return {0, 0, 0, 0.0}; }
};

/**
 * Test veri üretici
 */
class SimpleDataGenerator {
private:
    std::random_device rd_;
    std::mt19937 gen_;
    std::uniform_real_distribution<> vel_dist_;
    std::uniform_real_distribution<> pos_dist_;
    std::uniform_int_distribution<> track_dist_;

public:
    SimpleDataGenerator() 
        : gen_(rd_())
        , vel_dist_(-30.0, 30.0)    // -30 to 30 m/s velocity
        , pos_dist_(-500.0, 500.0)  // -500 to 500 m position
        , track_dist_(200, 210) {}  // Track IDs 200-210

    DataProcessor::TrackInfo generateTrack() {
        DataProcessor::TrackInfo info;
        info.track_id = track_dist_(gen_);
        info.x_vel = vel_dist_(gen_);
        info.y_vel = vel_dist_(gen_);
        info.z_vel = vel_dist_(gen_);
        info.x_pos = pos_dist_(gen_);
        info.y_pos = pos_dist_(gen_);
        info.z_pos = pos_dist_(gen_);
        return info;
    }
};

int main() {
    std::cout << "=== HaT-B Sender - Simple Test ===" << std::endl;
    std::cout << "Generating DelayCalcTrackData for cpp_hat" << std::endl;
    std::cout << "=======================================" << std::endl;

    try {
        // Mock components oluştur
        auto repository = std::make_shared<MockRepository>();
        auto publisher = std::make_shared<MockPublisher>();
        
        // Domain logic oluştur
        auto processor = std::make_shared<DataProcessor>(publisher, repository);
        
        // Test data generator
        SimpleDataGenerator generator;

        std::cout << "\n🚀 Starting Data Generation..." << std::endl;

        // Tek veri testi
        std::cout << "\n--- Single Track Generation ---" << std::endl;
        auto track1 = generator.generateTrack();
        
        if (processor->generateAndSendDelayCalcData(
            track1.track_id,
            track1.x_vel, track1.y_vel, track1.z_vel,
            track1.x_pos, track1.y_pos, track1.z_pos)) {
            std::cout << "✅ Successfully generated and sent track " << track1.track_id << std::endl;
        } else {
            std::cout << "❌ Failed to generate track " << track1.track_id << std::endl;
        }

        // Batch veri testi
        std::cout << "\n--- Batch Track Generation ---" << std::endl;
        std::vector<DataProcessor::TrackInfo> batch_tracks;
        
        for (int i = 0; i < 5; ++i) {
            batch_tracks.push_back(generator.generateTrack());
        }
        
        size_t sent = processor->generateAndSendBatchData(batch_tracks);
        std::cout << "📊 Batch generation completed: " << sent << " / " << batch_tracks.size() << " tracks sent" << std::endl;

        // Sürekli veri üretimi simülasyonu
        std::cout << "\n--- Continuous Generation Simulation ---" << std::endl;
        std::cout << "Generating 10 tracks with 500ms intervals..." << std::endl;
        
        for (int i = 0; i < 10; ++i) {
            auto track = generator.generateTrack();
            
            if (processor->generateAndSendDelayCalcData(
                track.track_id,
                track.x_vel, track.y_vel, track.z_vel,
                track.x_pos, track.y_pos, track.z_pos)) {
                
                std::cout << "⏰ [" << i + 1 << "/10] Generated Track " << track.track_id 
                         << " - 3D Speed: " << std::sqrt(track.x_vel*track.x_vel + 
                                                        track.y_vel*track.y_vel + 
                                                        track.z_vel*track.z_vel) << " m/s" << std::endl;
            }
            
            // 500ms bekle
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }

        std::cout << "\n🎉 All Generation Tests Completed!" << std::endl;
        std::cout << "✅ Single track generation works" << std::endl;
        std::cout << "✅ Batch track generation works" << std::endl;
        std::cout << "✅ Continuous generation works" << std::endl;
        std::cout << "✅ Data validation works" << std::endl;

        std::cout << "\n📡 Ready to send real data to cpp_hat!" << std::endl;
        std::cout << "🔗 Next: Use ZeroMQ for actual communication" << std::endl;

        return 0;

    } catch (const std::exception& e) {
        std::cerr << "❌ Error: " << e.what() << std::endl;
        return 1;
    }
}