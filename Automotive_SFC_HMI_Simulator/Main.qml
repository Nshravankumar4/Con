import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: window
    width: 900
    height: 650
    visible: true
    title: "Automotive SFC → Qt → QML Simulator"
    color: "#101820"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16

        Label {
            text: "AUTOMOTIVE HMI · SFC SIGNAL SIMULATOR"
            color: "#8bd5ff"
            font.pixelSize: 20
            font.bold: true
        }
        Label {
            text: sfcClient.initialized ? "SFC CLIENT: INITIALIZED" : "SFC CLIENT: NOT INITIALIZED"
            color: sfcClient.initialized ? "#6ee7a8" : "#ffcf70"
            font.bold: true
        }
        GridLayout {
            Layout.fillWidth: true
            columns: 3
            rowSpacing: 12
            columnSpacing: 12
            Repeater {
                model: [
                    { title: "SPEED", value: hmiController.speed + " km/h" },
                    { title: "FUEL", value: hmiController.fuel + " %" },
                    { title: "ENGINE TEMP", value: hmiController.engineTemp + " °C" },
                    { title: "WARNING", value: hmiController.warning ? "ACTIVE" : "OFF" },
                    { title: "IMAGE UID", value: hmiController.uid.toString() },
                    { title: "OUTPUT", value: hmiController.hardwareOutputEnabled ? "ENABLED" : "BLOCKED" }
                ]
                delegate: Rectangle {
                    required property var modelData
                    Layout.fillWidth: true
                    Layout.preferredHeight: 105
                    radius: 12
                    color: "#1d2b36"
                    border.color: modelData.title === "WARNING" && hmiController.warning ? "#ff5c5c" : "#385064"
                    Column {
                        anchors.centerIn: parent
                        spacing: 8
                        Label {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: modelData.title
                            color: "#a9bdcc"
                            font.pixelSize: 13
                        }
                        Label {
                            anchors.horizontalCenter: parent.horizontalCenter
                            text: modelData.value
                            color: modelData.title === "WARNING" && hmiController.warning ? "#ff7777" : "white"
                            font.pixelSize: 24
                            font.bold: true
                        }
                    }
                }
            }
        }
        Rectangle { Layout.fillWidth: true; height: 1; color: "#385064" }
        Label { text: "SEND A SIMULATED SFC SIGNAL"; color: "white"; font.bold: true; font.pixelSize: 17 }
        GridLayout {
            Layout.fillWidth: true
            columns: 2
            Label { text: "Signal name"; color: "#c7d5df" }
            TextField { id: signalField; Layout.fillWidth: true; text: "SPEED"; selectByMouse: true }
            Label { text: "Integer value"; color: "#c7d5df" }
            TextField { id: valueField; Layout.fillWidth: true; text: "80"; inputMethodHints: Qt.ImhDigitsOnly; selectByMouse: true }
        }
        RowLayout {
            Layout.fillWidth: true
            Button {
                text: "SFC SET / SEND"
                onClicked: {
                    var value = parseInt(valueField.text)
                    if (!isNaN(value))
                        sfcClient.setValue(signalField.text.trim().toUpperCase(), value)
                }
            }
            Button { text: "SFC UPDATE CYCLE"; onClicked: sfcClient.update() }
            Button {
                text: "SFC GET"
                onClicked: getResult.text = signalField.text.toUpperCase() + " = " + sfcClient.getValue(signalField.text.trim().toUpperCase())
            }
        }
        RowLayout {
            Layout.fillWidth: true
            Button {
                text: hmiController.hardwareOutputEnabled ? "Simulate output failure" : "Restore HMI output"
                onClicked: hmiController.setHardwareOutputEnabled(!hmiController.hardwareOutputEnabled)
            }
            Label { id: getResult; Layout.fillWidth: true; color: "#8bd5ff"; text: "GET result appears here"; wrapMode: Text.Wrap }
        }
        Label {
            Layout.fillWidth: true
            text: "Trace path: SFC Set → valueUpdated signal → Qt slot → HMI properties → QML binding"
            color: "#a9bdcc"; wrapMode: Text.Wrap
        }
        Label {
            Layout.fillWidth: true
            text: "This is a local simulator, not the proprietary Hyundai Mobis ALTON/SFC SDK or real vehicle hardware."
            color: "#ffcf70"; wrapMode: Text.Wrap; font.pixelSize: 12
        }
        Connections {
            target: hmiController
            function onSpeedChanged() { hmiController.logFromQml("Speed property changed; displayed value = " + hmiController.speed) }
            function onFuelChanged() { hmiController.logFromQml("Fuel property changed; displayed value = " + hmiController.fuel) }
            function onWarningChanged() { hmiController.logFromQml("Warning property changed; active = " + hmiController.warning) }
            function onUidChanged() { hmiController.logFromQml("UID property changed; UID = " + hmiController.uid) }
        }
    }
}
