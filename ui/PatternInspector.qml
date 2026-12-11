import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

Dialog {
    id: inspector
    required property var controller
    property bool showDiagram: false
    title: qsTr("Design Pattern Inspector")
    modal: false
    closePolicy: Popup.CloseOnEscape
    padding: 20
    onOpened: showDiagram = false
    background: Rectangle { color: Theme.panel; border.color: Theme.border; radius: 12 }
    header: Label {
        text: inspector.title
        padding: 20
        color: Theme.ink
        font.pixelSize: 23
        font.weight: Font.DemiBold
    }
    footer: Item {
        implicitHeight: 56
        ActionButton {
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            anchors.rightMargin: 20
            text: qsTr("Close")
            onClicked: inspector.close()
        }
    }

    contentItem: ColumnLayout {
        spacing: 12
        RowLayout {
            ActionButton {
                text: qsTr("Live decorator chain")
                active: !inspector.showDiagram
                onClicked: inspector.showDiagram = false
            }
            ActionButton {
                text: qsTr("UML class diagram")
                active: inspector.showDiagram
                onClicked: inspector.showDiagram = true
            }
        }
        Label {
            Layout.fillWidth: true
            visible: inspector.showDiagram
            text: qsTr("Both the base cars and the decorators implement Car.")
            wrapMode: Text.WordWrap
            color: Theme.muted
            font.pixelSize: 14
        }
        Image {
            Layout.fillWidth: true
            Layout.fillHeight: true
            visible: inspector.showDiagram
            source: "qrc:/autoconfig/docs/decorator.svg"
            sourceSize.width: 1040
            fillMode: Image.PreserveAspectFit
            Accessible.name: qsTr("UML diagram of Car, concrete cars, CarDecorator and concrete decorators")
        }
        ScrollView {
            id: chainScroll
            Layout.fillWidth: true
            Layout.fillHeight: true
            contentWidth: availableWidth
            clip: true
            visible: !inspector.showDiagram
            DecoratorChain {
                width: chainScroll.availableWidth
                controller: inspector.controller
            }
        }
    }
}
