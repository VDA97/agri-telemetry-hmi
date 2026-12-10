#include "TelemetryController.h"
#include <chrono>
#include <cmath>
#include <random>

TelemetryController::TelemetryController(QObject* parent) : QObject(parent) {
    m_running = true;
    m_workerThread = std::thread(&TelemetryController::sensorAcquisitionLoop, this);
}

TelemetryController::~TelemetryController() {
    m_running = false;
    if (m_workerThread.joinable()) {
        m_workerThread.join();
    }
}

void TelemetryController::setAutoSteerEngaged(bool engaged) {
    if (m_autoSteerEngaged != engaged) {
        m_autoSteerEngaged = engaged;
        emit stateChanged();
    }
}

void TelemetryController::setImplementActive(bool active) {
    if (m_implementActive != active) {
        m_implementActive = active;
        emit stateChanged();
    }
}

void TelemetryController::injectFault() {
    m_faultInjected = true;
    m_activeAlert = "ALERT [ERR-110]: HIGH COOLANT TEMP (>102 C)";
    emit alertChanged();
}

void TelemetryController::clearFault() {
    m_faultInjected = false;
    m_activeAlert = "SYSTEM NOMINAL - RTK GPS LOCK";
    emit alertChanged();
}

void TelemetryController::sensorAcquisitionLoop() {
    std::mt19937 rng(42);
    std::uniform_real_distribution<double> noise(-1.0, 1.0);
    double phase = 0.0;

    while (m_running) {
        std::this_thread::sleep_for(std::chrono::milliseconds(50)); // 20 Hz sampling rate
        phase += 0.1;

        int baseRpm = m_implementActive ? 1820 : 1150;
        int rpm = baseRpm + static_cast<int>(noise(rng) * 18);
        double speed = m_implementActive ? (14.2 + noise(rng) * 0.3) : (6.5 + noise(rng) * 0.2);
        double temp = m_faultInjected ? (104.5 + noise(rng) * 0.6) : (87.0 + std::sin(phase * 0.2) * 1.5);
        double xte = m_autoSteerEngaged ? (std::sin(phase) * 1.8) : (std::sin(phase * 0.5) * 18.5);
        double deltaHa = m_implementActive ? (speed * 1000.0 * 18.0 / 3600.0 / 10000.0) * 0.05 : 0.0;

        QMetaObject::invokeMethod(
            this,
            [this, rpm, speed, temp, xte, deltaHa]() {
                onSensorSample(rpm, speed, temp, xte, deltaHa);
            },
            Qt::QueuedConnection
        );
    }
}

void TelemetryController::onSensorSample(int rpm, double speed, double temp, double xte, double deltaHa) {
    m_engineRpm = rpm;
    m_speedKmh = speed;
    m_coolantTemp = temp;
    m_crossTrackErrorCm = xte;
    m_workedAreaHa += deltaHa;
    emit telemetryUpdated();
}
