import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

Rectangle {
    id: gallery
    required property var controller
    property string view: "front"
    readonly property var angles: [
        { id: "front", label: "Front" }, { id: "side", label: "Side" },
        { id: "rear", label: "Rear" }, { id: "interior", label: "Interior" }
    ]
    readonly property string carId: String(controller.car.id)
    readonly property string imageUrl: "image://cars/" + gallery.carId + "/" + gallery.view
        + "/" + gallery.controller.paintId + "/" + gallery.controller.previewOptions

    function revealFeature(id) {
        if (["leather", "ambient", "gps", "audio"].includes(id)) {
            view = "interior"
        } else if (id === "wheels" || id === "performance") {
            view = "side"
        } else if (view === "interior") {
            view = "front"
        }
    }

    color: Theme.panel
    border.color: Theme.border
    radius: 4

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: gallery.width >= 530 ? 16 : 11
        spacing: gallery.width >= 530 ? 13 : 8

        RowLayout {
            Layout.fillWidth: true
            spacing: 12
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 3
                Label {
                    Layout.fillWidth: true
                    text: gallery.controller.car.name
                    font.family: Theme.family
                    font.pixelSize: gallery.width < 530 ? 28 : 35
                    font.weight: Font.DemiBold
                    color: Theme.ink
                    elide: Text.ElideRight
                }
                Label {
                    Layout.fillWidth: true
                    text: qsTr("Live vehicle preview")
                    color: Theme.muted
                    font.pixelSize: 13
                    wrapMode: Text.WordWrap
                }
            }
            Label {
                text: gallery.controller.formatPrice(gallery.controller.totalPrice)
                color: Theme.ink
                font.pixelSize: 22
                font.weight: Font.DemiBold
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.minimumHeight: 195
            color: "#131419"
            radius: 3
            clip: true
            Image {
                id: photo
                objectName: "liveVehiclePhoto"
                anchors.centerIn: parent
                width: Math.min(parent.width, parent.height * 2.35)
                height: parent.height
                source: gallery.imageUrl
                fillMode: gallery.view === "interior"
                    ? Image.PreserveAspectFit : Image.PreserveAspectCrop
                asynchronous: true
                opacity: status === Image.Ready ? 1 : 0
                Behavior on opacity { NumberAnimation { duration: 230; easing.type: Easing.OutCubic } }
            }
            Label {
                anchors.centerIn: parent
                visible: photo.status === Image.Error
                text: qsTr("Preview unavailable")
                color: Theme.muted
            }
            BusyIndicator {
                anchors.centerIn: parent
                running: photo.status === Image.Loading
                visible: running
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 5
            Repeater {
                model: gallery.angles
                ActionButton {
                    required property var modelData
                    Layout.fillWidth: true
                    objectName: "view-" + modelData.id
                    leftPadding: 5
                    rightPadding: 5
                    text: modelData.label
                    active: gallery.view === modelData.id
                    onClicked: gallery.view = modelData.id
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 5
            Label {
                text: qsTr("Paint")
                color: Theme.muted
                font.pixelSize: 13
            }
            Repeater {
                model: gallery.controller.paintChoices
                Button {
                    id: swatchButton
                    required property var modelData
                    readonly property bool active: gallery.controller.paintId === modelData.id
                    objectName: "paint-" + modelData.id
                    implicitWidth: gallery.width < 510 ? 29 : 34
                    implicitHeight: implicitWidth
                    padding: 5
                    hoverEnabled: true
                    Accessible.name: modelData.name
                    Accessible.description: active ? qsTr("Selected") : ""
                    ToolTip.text: modelData.name
                    ToolTip.visible: hovered
                    onClicked: gallery.controller.selectPaint(modelData.id)
                    contentItem: Rectangle {
                        radius: width / 2
                        color: swatchButton.modelData.swatch
                        border.color: "#697580"
                    }
                    background: Rectangle {
                        radius: width / 2
                        color: swatchButton.hovered ? Theme.floating : "transparent"
                        border.color: swatchButton.active || swatchButton.visualFocus ? Theme.ink : "transparent"
                        border.width: 2
                    }
                }
            }
            Label {
                Layout.fillWidth: true
                text: gallery.controller.paintName
                Accessible.name: gallery.view === "interior"
                    ? qsTr("%1, with coordinated cabin accents").arg(text) : text
                color: Theme.ink
                elide: Text.ElideRight
                font.pixelSize: 13
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 7
            Repeater {
                model: [
                    { label: "Layout", value: gallery.controller.car.layout },
                    { label: "Engine", value: gallery.controller.car.engine },
                    { label: "Drive", value: gallery.controller.car.drive }
                ]
                Rectangle {
                    id: spec
                    required property var modelData
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    implicitHeight: 52
                    border.color: Theme.border
                    color: Theme.floating
                    radius: 5
                    ColumnLayout {
                        anchors.fill: parent
                        anchors.margins: 7
                        spacing: 1
                        Label {
                            text: spec.modelData.label
                            color: Theme.muted
                            font.pixelSize: 11
                        }
                        Label {
                            Layout.fillWidth: true
                            text: spec.modelData.value
                            color: Theme.ink
                            font.pixelSize: gallery.width < 480 ? 11 : 13
                            font.weight: Font.DemiBold
                            elide: Text.ElideRight
                        }
                    }
                }
            }
        }
    }
}
