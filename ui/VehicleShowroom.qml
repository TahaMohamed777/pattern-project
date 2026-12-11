import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

ScrollView {
    id: showroom
    required property var controller
    property int selectedIndex: 0
    readonly property var vehicles: controller.carModels
    readonly property var selected: vehicles[selectedIndex]
    readonly property bool wide: availableWidth >= 1000
    signal buildRequested(string modelId)
    contentWidth: availableWidth
    clip: true

    function browse(direction) {
        selectedIndex = (selectedIndex + direction + vehicles.length) % vehicles.length
    }

    ColumnLayout {
        width: showroom.availableWidth
        spacing: 13

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: showroom.wide
                ? Math.max(405, Math.min(640, showroom.availableHeight - 106))
                : Math.max(348, Math.min(560, showroom.availableHeight - 78))
            color: "#131416"
            border.color: Theme.border
            clip: true

            Item {
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.margins: 1
                width: parent.width * (showroom.wide ? 0.71 : 0.63)
                clip: true

                Repeater {
                    model: showroom.vehicles
                    Image {
                        required property int index
                        required property var modelData
                        anchors.fill: parent
                        source: "image://cars/" + modelData.id + "/front/factory/-"
                        asynchronous: true
                        fillMode: showroom.wide ? Image.PreserveAspectCrop : Image.PreserveAspectFit
                        opacity: index === showroom.selectedIndex && status === Image.Ready ? 1 : 0
                        Behavior on opacity { NumberAnimation { duration: 310; easing.type: Easing.InOutQuad } }
                    }
                }
                Rectangle {
                    anchors.left: parent.left
                    anchors.top: parent.top
                    anchors.bottom: parent.bottom
                    width: showroom.wide ? 78 : 36
                    gradient: Gradient {
                        orientation: Gradient.Horizontal
                        GradientStop { position: 0; color: "#131416" }
                        GradientStop { position: 1; color: "#00131416" }
                    }
                }
            }

            ColumnLayout {
                anchors.left: parent.left
                anchors.verticalCenter: parent.verticalCenter
                anchors.leftMargin: showroom.wide ? 34 : 17
                width: parent.width * (showroom.wide ? 0.295 : 0.345)
                spacing: showroom.wide ? 13 : 7

                Label {
                    text: qsTr("Vehicle Showroom")
                    font.pixelSize: 13
                    font.letterSpacing: 2
                    font.capitalization: Font.AllUppercase
                    color: Theme.accent
                }
                Label {
                    objectName: "showroomVehicleName"
                    Layout.fillWidth: true
                    text: showroom.selected.name
                    color: Theme.ink
                    font.pixelSize: showroom.wide ? 54 : 33
                    font.weight: Font.DemiBold
                    font.letterSpacing: -1.6
                    wrapMode: Text.WordWrap
                    lineHeight: 0.94
                }
                Label {
                    Layout.fillWidth: true
                    text: showroom.selected.description
                    color: Theme.muted
                    font.pixelSize: 14
                    wrapMode: Text.WordWrap
                }
                Rectangle { Layout.fillWidth: true; implicitHeight: 1; color: Theme.border }
                GridLayout {
                    Layout.fillWidth: true
                    columns: 2
                    columnSpacing: 16
                    rowSpacing: 6

                    Label { text: qsTr("Horsepower"); color: Theme.muted }
                    Label { objectName: "showroomHorsepower"; text: qsTr("%1 hp").arg(showroom.selected.horsepower); color: Theme.ink }
                    Label { text: qsTr("Top speed"); color: Theme.muted }
                    Label { objectName: "showroomTopSpeed"; text: qsTr("%1 mph").arg(showroom.selected.topSpeedMph); color: Theme.ink }
                    Label { text: qsTr("Engine"); color: Theme.muted }
                    Label { text: showroom.selected.engine; color: Theme.ink }
                }
                Label {
                    text: qsTr("Base price · USD")
                    color: Theme.muted
                    font.pixelSize: 12
                }
                Label {
                    objectName: "showroomBasePrice"
                    text: showroom.controller.formatPrice(showroom.selected.basePrice)
                    color: Theme.ink
                    font.pixelSize: 33
                    font.weight: Font.DemiBold
                }
                ActionButton {
                    objectName: "buildYourCar"
                    Layout.fillWidth: true
                    Layout.maximumWidth: 250
                    implicitHeight: showroom.wide ? 46 : 40
                    emphasis: true
                    text: qsTr("Build Your Car")
                    onClicked: showroom.buildRequested(showroom.selected.id)
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 8
            ActionButton {
                objectName: "previousVehicle"
                text: qsTr("‹")
                Accessible.name: qsTr("Previous vehicle")
                Layout.preferredWidth: 42
                Layout.fillHeight: true
                font.pixelSize: 24
                onClicked: showroom.browse(-1)
            }
            Repeater {
                model: showroom.vehicles
                ActionButton {
                    id: modelButton
                    required property int index
                    required property var modelData
                    objectName: "showroom-" + modelData.id
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    implicitHeight: showroom.wide ? 75 : 60
                    text: modelData.name
                    active: showroom.selectedIndex === index
                    Accessible.description: active ? qsTr("Selected vehicle preview") : ""
                    onClicked: showroom.selectedIndex = index
                    contentItem: RowLayout {
                        spacing: 9
                        Image {
                            Layout.preferredWidth: showroom.wide ? 90 : 62
                            Layout.fillHeight: true
                            source: "qrc:/autoconfig/assets/cars/" + modelButton.modelData.id + "-side.jpg"
                            sourceSize.width: 180
                            fillMode: Image.PreserveAspectCrop
                            asynchronous: true
                        }
                        Label {
                            Layout.fillWidth: true
                            text: modelButton.text
                            color: Theme.ink
                            wrapMode: Text.WordWrap
                            font.weight: Font.DemiBold
                        }
                    }
                }
            }
            ActionButton {
                objectName: "nextVehicle"
                text: qsTr("›")
                Accessible.name: qsTr("Next vehicle")
                Layout.preferredWidth: 42
                Layout.fillHeight: true
                font.pixelSize: 24
                onClicked: showroom.browse(1)
            }
        }
    }
}
