import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

ColumnLayout {
    id: chain
    required property var controller
    readonly property var layers: Array.from(controller.chain).reverse()
    readonly property int lastStep: Math.max(0, layers.length * 2 - 2)
    readonly property int activeDepth: traceStep < layers.length ? traceStep : lastStep - traceStep
    readonly property var focusLayer: layers[activeDepth]
    property int traceStep: 0
    spacing: 11
    onLayersChanged: traceStep = 0

    function traceText() {
        if (!focusLayer)
            return ""
        if (traceStep < layers.length - 1)
            return qsTr("%1 calls getCost() on %2.").arg(focusLayer.className)
                .arg(layers[activeDepth + 1].className)
        if (traceStep === layers.length - 1)
            return qsTr("%1 returns its base price of %2.").arg(focusLayer.className)
                .arg(controller.formatPrice(focusLayer.total))
        return qsTr("%1 adds %2 and returns %3.").arg(focusLayer.className)
            .arg(controller.formatPrice(focusLayer.addedCost)).arg(controller.formatPrice(focusLayer.total))
    }

    Label {
        Layout.fillWidth: true
        text: qsTr("Follow getCost() from the outermost option into the base car, then step back out as each option adds its price.")
        color: Theme.muted
        font.pixelSize: 13
        wrapMode: Text.WordWrap
    }

    Item {
        id: scene
        Layout.fillWidth: true
        Layout.preferredHeight: 76 + Math.max(1, chain.layers.length) * 25
        readonly property real horizontalInset: Math.min(21, width * .037)
        readonly property color baseSurface: "#2d4146"
        readonly property var surfaces: ["#583a38", "#594832", "#56512d", "#3c4b38",
                                          "#364c47", "#344457", "#403f5e", "#544059"]
        readonly property var edges: ["#ce8f7e", "#cead78", "#cdba74", "#91b57e",
                                       "#74b8ab", "#82a9cf", "#a39acf", "#bd94be"]

        Repeater {
            model: chain.layers
            Rectangle {
                id: layer
                required property int index
                required property var modelData
                readonly property bool base: index === chain.layers.length - 1
                readonly property bool focused: index === chain.activeDepth
                x: index * scene.horizontalInset
                y: index * 25
                width: scene.width - x * 2
                height: scene.height - y - index * 2.5
                radius: Math.min(28, height / 2)
                color: base ? scene.baseSurface : scene.surfaces[index % scene.surfaces.length]
                border.color: focused ? "#fff0d6" : base ? "#9fc9c5" : scene.edges[index % scene.edges.length]
                border.width: focused ? 2 : 1
                Behavior on border.color { ColorAnimation { duration: 160 } }

                Label {
                    anchors.top: parent.top
                    anchors.topMargin: layer.base ? 15 : 4
                    anchors.horizontalCenter: parent.horizontalCenter
                    width: parent.width - 64
                    horizontalAlignment: Text.AlignHCenter
                    text: layer.modelData.className + "  ·  "
                        + (layer.base ? "" : "+")
                        + chain.controller.formatPrice(layer.base ? layer.modelData.total : layer.modelData.addedCost)
                    color: "#fff8ed"
                    font.pixelSize: 13
                    font.weight: Font.DemiBold
                    elide: Text.ElideRight
                }
                Label {
                    visible: !layer.base
                    anchors.top: parent.top
                    anchors.topMargin: 3
                    anchors.right: parent.right
                    anchors.rightMargin: 17
                    text: chain.traceStep < chain.layers.length ? "↓" : "↑"
                    color: layer.focused ? "#fff0d6" : "#ddcfbf"
                    font.pixelSize: 14
                }
                Label {
                    visible: layer.base
                    anchors.centerIn: parent
                    anchors.verticalCenterOffset: 11
                    width: parent.width - 24
                    horizontalAlignment: Text.AlignHCenter
                    text: layer.modelData.label
                    color: "#d6edeb"
                    font.pixelSize: 12
                    elide: Text.ElideRight
                }
                TapHandler { onTapped: chain.traceStep = layer.index }
                Accessible.role: Accessible.Button
                Accessible.name: modelData.className
                Accessible.description: base ? qsTr("Base car") : qsTr("Wraps the layer inside it")
                Accessible.onPressAction: chain.traceStep = layer.index
            }
        }
    }

    Rectangle {
        Layout.fillWidth: true
        implicitHeight: trace.implicitHeight + 23
        radius: 7
        color: Theme.floating
        border.color: Theme.border
        ColumnLayout {
            id: trace
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.margins: 11
            spacing: 6
            Label {
                Layout.fillWidth: true
                text: chain.traceText()
                color: Theme.ink
                font.pixelSize: 14
                wrapMode: Text.WordWrap
            }
            RowLayout {
                Layout.fillWidth: true
                Label {
                    Layout.fillWidth: true
                    text: qsTr("Step %1 of %2").arg(chain.traceStep + 1).arg(chain.lastStep + 1)
                    color: Theme.muted
                    font.pixelSize: 12
                }
                ActionButton {
                    text: qsTr("Previous")
                    implicitHeight: 31
                    enabled: chain.traceStep > 0
                    onClicked: chain.traceStep--
                }
                ActionButton {
                    text: qsTr("Next step")
                    implicitHeight: 31
                    enabled: chain.traceStep < chain.lastStep
                    onClicked: chain.traceStep++
                }
            }
        }
    }

    Label {
        Layout.fillWidth: true
        text: qsTr("Final vehicle total  %1").arg(chain.controller.formatPrice(chain.controller.totalPrice))
        color: Theme.ink
        font.pixelSize: 17
        font.weight: Font.DemiBold
    }
}
