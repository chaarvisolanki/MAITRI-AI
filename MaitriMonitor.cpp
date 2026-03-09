#include <iostream>
#include <queue>
#include <string>

struct BiometricData {
    int heartRate;
    double oxygenLevel;
    std::string timestamp;
};

class MaitriMonitor {
private:
    std::queue<BiometricData> dataBuffer;
    const int MAX_SAFE_HR = 100;
    const int MIN_SAFE_HR = 50;

public:  
    void receiveData(int hr, double o2, std::string time) {
        BiometricData newData = {hr, o2, time};
        dataBuffer.push(newData);
        processLatest();
    }

    void processLatest() {
        if (!dataBuffer.empty()) {
            BiometricData current = dataBuffer.front();
            std::cout << "[" << current.timestamp << "] Processing Vitals... ";
            
            if (current.heartRate > MAX_SAFE_HR || current.heartRate < MIN_SAFE_HR) {
                std::cout << "ALERT: Abnormal Heart Rate Detected (" << current.heartRate << " bpm)!" << std::endl;
            } else {
                std::cout << "Status: Stable." << std::endl;
            }
            dataBuffer.pop(); // Clear processed data
        }
    }
};

int main() {
    MaitriMonitor basMonitor;
    
    std::cout << "--- MAITRI BAS Monitoring System Initialized ---" << std::endl;
    
    // Simulating astronaut vitals
    basMonitor.receiveData(72, 98.5, "09:15");
    basMonitor.receiveData(115, 97.0, "09:20"); // This should trigger an alert
    
    return 0;
}


