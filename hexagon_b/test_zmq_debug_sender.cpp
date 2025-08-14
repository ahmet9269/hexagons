#include <iostream>
#include <string>
#include <chrono>
#include <thread>

using namespace std;

int main() {
    cout << "=== ZeroMQ DEBUG SENDER ===" << endl;
    cout << "Testing basic functionality..." << endl;
    
    try {
        cout << "✅ Program started successfully!" << endl;
        
        // Basit bir test
        for (int i = 1; i <= 3; ++i) {
            cout << "📤 [" << i << "/3] Debug message: Test " << i << endl;
            this_thread::sleep_for(chrono::milliseconds(500));
        }
        
        cout << "🎉 Debug test completed!" << endl;
        cout << "Press Enter to continue..." << endl;
        cin.get();
        
    } catch (const exception& e) {
        cerr << "❌ Error: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}