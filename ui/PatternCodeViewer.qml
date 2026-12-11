import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

Dialog {
    id: viewer
    required property var controller
    property var document: ({ title: "", files: [] })
    property int selectedIndex: 0
    readonly property var selectedFile: document.files[selectedIndex] || null
    objectName: "patternCodeViewer"
    title: qsTr("%1 · C++ source").arg(document.title)
    modal: true
    focus: true
    padding: 16

    function showFor(stage) {
        selectedIndex = 0
        document = controller.patternCode(stage)
        open()
    }

    background: Rectangle { color: Theme.panel; border.color: Theme.border; radius: 5 }

    header: RowLayout {
        spacing: 12
        Label {
            Layout.fillWidth: true
            Layout.leftMargin: 16
            Layout.topMargin: 10
            text: viewer.title
            color: Theme.ink
            font.pixelSize: 23
            font.weight: Font.DemiBold
        }
        ActionButton {
            Layout.rightMargin: 16
            Layout.topMargin: 10
            text: qsTr("Close")
            onClicked: viewer.close()
        }
    }

    contentItem: ColumnLayout {
        spacing: 9
        RowLayout {
            Layout.fillWidth: true
            spacing: 6
            Repeater {
                model: viewer.document.files
                ActionButton {
                    required property int index
                    required property var modelData
                    objectName: "patternSourceFile" + index
                    active: viewer.selectedIndex === index
                    text: modelData.name
                    onClicked: viewer.selectedIndex = index
                }
            }
            Item { Layout.fillWidth: true }
        }
        Label {
            Layout.fillWidth: true
            text: viewer.selectedFile ? viewer.selectedFile.path : ""
            color: Theme.muted
            font.pixelSize: 12
        }
        ScrollView {
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            TextArea {
                objectName: "patternSourceText"
                onTextChanged: {
                    deselect()
                    cursorPosition = 0
                }
                readOnly: true
                selectByMouse: true
                textFormat: TextEdit.PlainText
                wrapMode: TextEdit.NoWrap
                text: viewer.selectedFile ? viewer.selectedFile.source : ""
                color: Theme.ink
                selectionColor: Theme.accentSurface
                selectedTextColor: Theme.ink
                font.family: "Consolas"
                font.pixelSize: 14
                padding: 12
                background: Rectangle { color: Theme.canvas; border.color: Theme.border; radius: 3 }
            }
        }
    }
}
