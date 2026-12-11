import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

Rectangle {
    id: panel
    required property var controller
    property bool inspectorAvailable: false
    signal inspectorRequested()
    readonly property var trace: controller.factoryTrace
    readonly property var decorators: Array.from(controller.chain).slice(1).map(step => step.className)
    implicitHeight: traceContent.implicitHeight + 16
    radius: 3
    color: Theme.canvas
    border.color: Theme.border

    ColumnLayout {
        id: traceContent
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.margins: 8
        spacing: 3

        RowLayout {
            Layout.fillWidth: true

            Label {
                objectName: "factoryTraceText"
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                color: Theme.ok
                text: panel.trace.vehicle
                    ? qsTr("Factory Method · %1::%2 created %3").arg(panel.trace.factory)
                        .arg(panel.trace.method).arg(panel.trace.vehicle)
                    : qsTr("Factory Method · Build a car from the showroom to see its factory call.")
            }
            ActionButton {
                visible: panel.inspectorAvailable
                implicitHeight: 30
                text: qsTr("Design Pattern Inspector")
                onClicked: panel.inspectorRequested()
            }
        }
        Label {
            objectName: "decoratorTraceText"
            visible: panel.controller.hasVehicle
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
            color: Theme.ink
            text: qsTr("Decorator · %1").arg(panel.decorators.length
                ? panel.decorators.join(" → ") : qsTr("No decorators applied"))
        }
        Label {
            objectName: "strategyTraceText"
            visible: panel.controller.hasVehicle
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
            color: Theme.muted
            text: qsTr("Strategy · %1").arg(panel.controller.paymentStrategyName)
        }
    }
}
