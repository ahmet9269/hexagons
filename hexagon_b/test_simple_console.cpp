#include <iostream>
#include <chrono>
#include <thread>

using namespace std;

int main() {
    cout << "=== BASIT CONSOLE TEST ===" << endl;
    cout << "Bu mesaj gorunuyor mu?" << endl;
    
    for (int i = 1; i <= 5; ++i) {
        cout << "Test mesaji " << i << " - Zaman: " << chrono::duration_cast<chrono::milliseconds>(
            chrono::system_clock::now().time_since_epoch()).count() << endl;
        this_thread::sleep_for(chrono::milliseconds(1000));
    }
    
    cout << "Test tamamlandi! Enter'a basin..." << endl;
    cin.get();
    return 0;
}