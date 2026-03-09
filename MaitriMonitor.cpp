#include <iostream>
#include <queue>
#include <vector>
#include <string>

struct BiometricData {
    int heartRate;
    double oxygenLevel;
    int severity; // 1 (Low) to 10 (Critical)
    std::string timestamp;

    // Overloading the < operator so the priority_queue knows how to rank data
    bool operator<(const BiometricData& other) const {
        return severity < other.severity; // Higher severity gets higher priority
    }
};

class MaitriMonitor {
private:
    std::priority_queue<BiometricData> emergencyBuffer;

public:
    void receiveData(int hr, double o2, int sev, std::string time) {
        BiometricData newData = {hr, o2, sev, time};
        emergencyBuffer.push(newData);
        std::cout << "Data Logged [" << time << "] - Severity Level: " << sev << std::endl;
    }

    void processNextEmergency() {
        if (!emergencyBuffer.empty()) {
            BiometricData topIssue = emergencyBuffer.top();
            std::cout << "\n>>> MISSION CONTROL ACTION REQUIRED <<<" << std::endl;
            std::cout << "Handling Priority Event (Severity " << topIssue.severity << "):" << std::endl;
            std::cout << "Vitals: HR " << topIssue.heartRate << " bpm, O2 " << topIssue.oxygenLevel << "%" << std::endl;
            
            emergencyBuffer.pop();
        } else {
            std::cout << "No pending emergencies." << std::endl;
        }
    }
};

int main() {
    MaitriMonitor maitri;

    // 1. A normal reading comes in first
    maitri.receiveData(72, 98.0, 1, "09:30");

    // 2. A critical O2 drop happens later but is MUCH more important
    maitri.receiveData(65, 85.0, 10, "09:35");

    // 3. A moderate heart rate spike
    maitri.receiveData(110, 97.5, 5, "09:40");

    std::cout << "\n--- Starting Emergency Processing ---" << std::endl;

    // Even though the O2 drop (Severity 10) came in 2nd, it will be processed 1st!
    maitri.processNextEmergency(); 
    maitri.processNextEmergency(); 

    return 0;
}