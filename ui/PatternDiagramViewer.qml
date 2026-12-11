import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

Dialog {
    id: viewer
    property int stage: 0
    property real zoomFactor: 1
    readonly property var diagrams: [
        { title: qsTr("Factory Method"), file: "factory-method.svg", width: 1200, height: 736 },
        { title: qsTr("Decorator"), file: "decorator.svg", width: 1010, height: 638 },
        { title: qsTr("Strategy"), file: "strategy.svg", width: 1200, height: 736 }
    ]
    readonly property var diagram: diagrams[stage]
    readonly property bool diagramReady: diagramImage.status === Image.Ready
    objectName: "patternDiagramViewer"
    title: qsTr("%1 · UML class diagram").arg(diagram.title)
    modal: true
    focus: true
    padding: 12

    function showFor(currentStage) {
        stage = currentStage
        fitDiagram()
        open()
    }

    function fitDiagram() {
        zoomFactor = 1
        viewport.contentX = 0
        viewport.contentY = 0
    }

    background: Rectangle { color: Theme.panel; border.color: Theme.border; radius: 5 }

    header: RowLayout {
        spacing: 7

        Label {
            Layout.fillWidth: true
            Layout.leftMargin: 12
            Layout.topMargin: 8
            text: viewer.title
            color: Theme.ink
            wrapMode: Text.WordWrap
            font.pixelSize: 21
            font.weight: Font.DemiBold
        }
        ActionButton {
            objectName: "diagramZoomOut"
            Layout.topMargin: 8
            text: qsTr("−")
            Accessible.name: qsTr("Zoom out")
            enabled: viewer.zoomFactor > 1
            onClicked: viewer.zoomFactor = Math.max(1, viewer.zoomFactor - 0.25)
        }
        ActionButton {
            objectName: "diagramFit"
            Layout.topMargin: 8
            text: qsTr("Fit")
            Accessible.name: qsTr("Fit diagram to window")
            onClicked: viewer.fitDiagram()
        }
        ActionButton {
            objectName: "diagramZoomIn"
            Layout.topMargin: 8
            text: qsTr("+")
            Accessible.name: qsTr("Zoom in")
            enabled: viewer.zoomFactor < 2.5
            onClicked: viewer.zoomFactor = Math.min(2.5, viewer.zoomFactor + 0.25)
        }
        ActionButton {
            Layout.rightMargin: 12
            Layout.topMargin: 8
            text: qsTr("Close")
            onClicked: viewer.close()
        }
    }

    contentItem: Flickable {
        id: viewport
        readonly property real fitScale: Math.max(0, Math.min(
            (width - 24) / viewer.diagram.width,
            (height - 24) / viewer.diagram.height))
        contentWidth: Math.max(width, diagramImage.width + 24)
        contentHeight: Math.max(height, diagramImage.height + 24)
        boundsBehavior: Flickable.StopAtBounds
        clip: true
        ScrollBar.horizontal: ScrollBar {}
        ScrollBar.vertical: ScrollBar {}

        Image {
            id: diagramImage
            objectName: "patternDiagramImage"
            x: Math.round((viewport.contentWidth - width) / 2)
            y: Math.round((viewport.contentHeight - height) / 2)
            width: Math.round(viewer.diagram.width * viewport.fitScale * viewer.zoomFactor)
            height: Math.round(viewer.diagram.height * viewport.fitScale * viewer.zoomFactor)
            source: viewer.visible ? "qrc:/autoconfig/docs/" + viewer.diagram.file : ""
            sourceSize: Qt.size(Math.max(1, width), Math.max(1, height))
            fillMode: Image.PreserveAspectFit
            Accessible.name: viewer.title
        }

        Label {
            x: 14
            y: 14
            visible: diagramImage.status === Image.Error
            text: qsTr("Diagram could not be loaded.")
            color: Theme.ink
        }
    }
}
