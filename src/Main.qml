import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    width: 1024
    height: 600
    visible: true
    title: "AgriTelemetry HMI - Field Operations Terminal"
    color: "#141714"

    readonly property color jdGreen: "#367C2B"
    readonly property color jdYellow: "#FFDE00"
    readonly property color cardBg: "#1F241F"
    readonly property color borderCol: "#3A423A"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 10

        Rectangle {
            Layout.fillWidth: true
            height: 48
            radius: 6
            color: telemetry.activeAlert.indexOf("ALERT") !== -1 ? "#8B1E1E" : jdGreen

            RowLayout {
                anchors.fill: parent
                anchors.margins: 12
                Text {
                    text: "AGRITELEMETRY HMI // 20Hz SENSOR STREAM"
                    color: jdYellow
                    font.bold: true
                    font.pixelSize: 16
                }
                Item { Layout.fillWidth: true }
                Text {
                    text: telemetry.activeAlert
                    color: "white"
                    font.bold: true
                    font.pixelSize: 14
                }
            }
        }

        GridLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            columns: 2
            rowSpacing: 10
            columnSpacing: 10

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: cardBg
                border.color: borderCol
                radius: 8

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 16
                    Text { text: "ENGINE & POWERTRAIN"; color: jdYellow; font.bold: true; font.pixelSize: 14 }
                    Text { text: telemetry.engineRpm + " RPM"; color: "white"; font.bold: true; font.pixelSize: 36 }
                    Text {
                        text: "Coolant Temp: " + telemetry.coolantTemp.toFixed(1) + " °C"
                        color: telemetry.coolantTemp > 100 ? "#FF5252" : "#B0BEB0"
                        font.pixelSize: 18
                    }
                    Item { Layout.fillHeight: true }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: cardBg
                border.color: borderCol
                radius: 8

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 16
                    Text { text: "AUTOTRAC GPS GUIDANCE"; color: jdYellow; font.bold: true; font.pixelSize: 14 }
                    Text { text: telemetry.speedKmh.toFixed(1) + " km/h"; color: "white"; font.bold: true; font.pixelSize: 36 }
                    Text {
                        text: "Cross-Track Error: " + telemetry.crossTrackErrorCm.toFixed(1) + " cm"
                        color: Math.abs(telemetry.crossTrackErrorCm) > 5.0 ? "#FF5252" : "#76FF03"
                        font.pixelSize: 18
                    }
                    Item { Layout.fillHeight: true }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: cardBg
                border.color: borderCol
                radius: 8

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 16
                    Text { text: "SPRAYER IMPLEMENT // 18m BOOM"; color: jdYellow; font.bold: true; font.pixelSize: 14 }
                    Text { text: telemetry.workedAreaHa.toFixed(2) + " ha"; color: "white"; font.bold: true; font.pixelSize: 36 }
                    Text {
                        text: telemetry.implementActive ? "STATUS: APPLYING (180 L/ha)" : "STATUS: HEADLAND STANDBY"
                        color: telemetry.implementActive ? "#76FF03" : "#B0BEB0"
                        font.pixelSize: 16
                    }
                    Item { Layout.fillHeight: true }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                color: cardBg
                border.color: borderCol
                radius: 8

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 8
                    Text { text: "OPERATOR CONTROLS & DIAGNOSTICS"; color: jdYellow; font.bold: true; font.pixelSize: 14 }

                    Button {
                        Layout.fillWidth: true
                        text: telemetry.autoSteerEngaged ? "AUTO-STEER: ENGAGED" : "AUTO-STEER: DISENGAGED"
                        onClicked: telemetry.setAutoSteerEngaged(!telemetry.autoSteerEngaged)
                    }
                    Button {
                        Layout.fillWidth: true
                        text: telemetry.implementActive ? "IMPLEMENT MASTER: ON" : "IMPLEMENT MASTER: OFF"
                        onClicked: telemetry.setImplementActive(!telemetry.implementActive)
                    }
                    RowLayout {
                        Layout.fillWidth: true
                        Button {
                            Layout.fillWidth: true
                            text: "Simulate Overheat"
                            onClicked: telemetry.injectFault()
                        }
                        Button {
                            Layout.fillWidth: true
                            text: "Ack / Clear"
                            onClicked: telemetry.clearFault()
                        }
                    }
                    Item { Layout.fillHeight: true }
                }
            }
        }
    }
}
