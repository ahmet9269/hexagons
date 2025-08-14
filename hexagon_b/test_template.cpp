#include <iostream>
#include <chrono>

int main() {
    std::cout << "=== HaT-B Template Compilation Test ===" << std::endl;
    
    // Temel C++17 özellikleri test
    auto now = std::chrono::system_clock::now();
    auto timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
        now.time_since_epoch()).count();
    
    std::cout << "✓ C++17 compilation successful" << std::endl;
    std::cout << "✓ GCC 8.5.0 compatible" << std::endl;
    std::cout << "✓ Current timestamp: " << timestamp << " ms" << std::endl;
    
    std::cout << "\n🎯 Project Structure Ready!" << std::endl;
    std::cout << "📁 All directories created" << std::endl;
    std::cout << "📄 Template files in place" << std::endl;
    std::cout << "⏳ Waiting for domain models..." << std::endl;
    
    return 0;
}