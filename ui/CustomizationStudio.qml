import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

ScrollView {
    id: studio
    required property var controller
    property string category: "Exterior"
    readonly property bool wide: availableWidth >= 700
    contentWidth: availableWidth
    clip: true

    function resetView() {
        category = "Exterior"
        gallery.view = "front"
        contentItem.contentY = 0
    }

    ColumnLayout {
        width: studio.availableWidth
        spacing: 12

        Label {
            text: qsTr("Car Customization")
            color: Theme.ink
            font.pixelSize: 31
            font.weight: Font.DemiBold
        }

        GridLayout {
            Layout.fillWidth: true
            columns: studio.wide ? 2 : 1
            rowSpacing: 12
            columnSpacing: 14

            Gallery {
                id: gallery
                controller: studio.controller
                Layout.fillWidth: true
                Layout.preferredWidth: studio.wide ? studio.availableWidth * 0.68 : studio.availableWidth
                Layout.preferredHeight: studio.availableWidth >= 920
                    ? Math.max(500, Math.min(640, studio.availableHeight - 58)) : 432
                Layout.alignment: Qt.AlignTop
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredWidth: studio.wide ? studio.availableWidth * 0.32 : studio.availableWidth
                Layout.minimumWidth: 220
                Layout.alignment: Qt.AlignTop
                implicitHeight: options.implicitHeight + 30
                color: Theme.panel
                border.color: Theme.border
                radius: 4

                ColumnLayout {
                    id: options
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.margins: 15
                    spacing: 11

                    GridLayout {
                        Layout.fillWidth: true
                        columns: 2
                        rowSpacing: 5
                        columnSpacing: 5
                        Repeater {
                            model: ["Exterior", "Interior", "Technology", "Performance"]
                            ActionButton {
                                required property string modelData
                                objectName: "category-" + modelData
                                Layout.fillWidth: true
                                Layout.preferredWidth: 1
                                implicitHeight: 34
                                leftPadding: 7
                                rightPadding: 7
                                text: modelData
                                active: studio.category === modelData
                                onClicked: studio.category = modelData
                            }
                        }
                    }
                    FeaturePanel {
                        Layout.fillWidth: true
                        controller: studio.controller
                        category: studio.category
                        onFeatureSelected: featureId => gallery.revealFeature(featureId)
                    }
                    Rectangle { Layout.fillWidth: true; implicitHeight: 1; color: Theme.border }
                    Label {
                        text: qsTr("Selected features")
                        font.weight: Font.DemiBold
                        font.pixelSize: 16
                        color: Theme.ink
                    }
                    Label {
                        visible: studio.controller.chain.length <= 1
                        text: qsTr("No options selected")
                        color: Theme.muted
                    }
                    Repeater {
                        model: Array.from(studio.controller.chain).slice(1)
                        RowLayout {
                            required property var modelData
                            Layout.fillWidth: true
                            Label {
                                Layout.fillWidth: true
                                text: parent.modelData.label
                                color: Theme.muted
                                wrapMode: Text.WordWrap
                            }
                            Label {
                                text: "+" + studio.controller.formatPrice(parent.modelData.addedCost)
                                color: Theme.ink
                            }
                        }
                    }
                }
            }
        }
    }
}
