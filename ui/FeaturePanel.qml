import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

ColumnLayout {
    id: optionsPanel
    required property var controller
    required property string category
    signal featureSelected(string featureId)
    readonly property var selectedCategory: Array.from(controller.options).filter(option => option.category === category)
    spacing: 11

    Label {
        text: optionsPanel.category
        color: Theme.ink
        font.pixelSize: 21
        font.weight: Font.DemiBold
    }
    Repeater {
        model: optionsPanel.selectedCategory
        Rectangle {
            id: optionCard
            required property var modelData
            Layout.fillWidth: true
            implicitHeight: detailsBlock.implicitHeight + 26
            border.color: modelData.selected ? Theme.accent : Theme.border
            color: modelData.selected ? Theme.accentSurface : Theme.floating
            radius: 4
            Behavior on color { ColorAnimation { duration: 165 } }

            ColumnLayout {
                id: detailsBlock
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                anchors.margins: 13
                spacing: 8
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 9
                    Image {
                        source: "qrc:/autoconfig/assets/icons/" + optionCard.modelData.icon + ".svg"
                        Layout.preferredWidth: 24
                        Layout.preferredHeight: 24
                        sourceSize: Qt.size(32, 32)
                    }
                    Label {
                        Layout.fillWidth: true
                        text: optionCard.modelData.name
                        color: Theme.ink
                        font.pixelSize: 15
                        font.weight: Font.DemiBold
                        wrapMode: Text.WordWrap
                    }
                    Label {
                        text: "+" + optionsPanel.controller.formatPrice(optionCard.modelData.cost)
                        color: Theme.ink
                        font.pixelSize: 14
                        font.weight: Font.DemiBold
                    }
                }
                Label {
                    Layout.fillWidth: true
                    text: optionCard.modelData.description
                    color: Theme.muted
                    font.pixelSize: 13
                    wrapMode: Text.WordWrap
                }
                ActionButton {
                    objectName: "feature-" + optionCard.modelData.id
                    Layout.alignment: Qt.AlignRight
                    implicitHeight: 31
                    text: optionCard.modelData.selected ? qsTr("Selected · Remove") : qsTr("Add")
                    Accessible.name: (optionCard.modelData.selected ? qsTr("Remove ") : qsTr("Add ")) + optionCard.modelData.name
                    active: optionCard.modelData.selected
                    onClicked: {
                        const id = optionCard.modelData.id
                        const enabled = !optionCard.modelData.selected
                        if (enabled)
                            optionsPanel.featureSelected(id)
                        optionsPanel.controller.setFeature(id, enabled)
                    }
                }
            }
        }
    }
}
