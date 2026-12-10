#pragma once

#include <QObject>
#include <QString>
#include <atomic>
#include <thread>

class TelemetryController : public QObject {
    Q_OBJECT
    Q_PROPERTY(int engineRpm READ engineRpm NOTIFY telemetryUpdated)
    Q_PROPERTY(double speedKmh READ speedKmh NOTIFY telemetryUpdated)
    Q_PROPERTY(double coolantTemp READ coolantTemp NOTIFY telemetryUpdated)
    Q_PROPERTY(double crossTrackErrorCm READ crossTrackErrorCm NOTIFY telemetryUpdated)
    Q_PROPERTY(double workedAreaHa READ workedAreaHa NOTIFY telemetryUpdated)
    Q_PROPERTY(bool autoSteerEngaged READ autoSteerEngaged WRITE setAutoSteerEngaged NOTIFY stateChanged)
    Q_PROPERTY(bool implementActive READ implementActive WRITE setImplementActive NOTIFY stateChanged)
    Q_PROPERTY(QString activeAlert READ activeAlert NOTIFY alertChanged)

public:
    explicit TelemetryController(QObject* parent = nullptr);
    ~TelemetryController() override;

    int engineRpm() const { return m_engineRpm; }
    double speedKmh() const { return m_speedKmh; }
    double coolantTemp() const { return m_coolantTemp; }
    double crossTrackErrorCm() const { return m_crossTrackErrorCm; }
    double workedAreaHa() const { return m_workedAreaHa; }
    bool autoSteerEngaged() const { return m_autoSteerEngaged; }
    bool implementActive() const { return m_implementActive; }
    QString activeAlert() const { return m_activeAlert; }

    Q_INVOKABLE void setAutoSteerEngaged(bool engaged);
    Q_INVOKABLE void setImplementActive(bool active);
    Q_INVOKABLE void injectFault();
    Q_INVOKABLE void clearFault();

signals:
    void telemetryUpdated();
    void stateChanged();
    void alertChanged();

private slots:
    void onSensorSample(int rpm, double speed, double temp, double xte, double deltaHa);

private:
    void sensorAcquisitionLoop();

    std::atomic<bool> m_running{false};
    std::atomic<bool> m_faultInjected{false};
    std::thread m_workerThread;

    int m_engineRpm{1450};
    double m_speedKmh{12.4};
    double m_coolantTemp{86.0};
    double m_crossTrackErrorCm{1.2};
    double m_workedAreaHa{14.80};
    bool m_autoSteerEngaged{true};
    bool m_implementActive{true};
    QString m_activeAlert{"SYSTEM NOMINAL - RTK GPS LOCK"};
};
