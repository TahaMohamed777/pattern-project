import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import QtQuick.Layouts
import AutoConfigUi

ApplicationWindow {
    id: window
    required property var controller
    property int stage: 0
    property string pendingModel: ""
    property bool developerMode: false
    readonly property bool wide: width >= 960

    function goToStage(nextStage) {
        if (nextStage === 0 || controller.hasVehicle) {
            stage = nextStage
            stageFade.restart()
        }
    }

    function startBuild(modelId) {
        if (controller.buildVehicle(modelId)) {
            studio.resetView()
            goToStage(1)
        }
    }
    width: 1330
    height: 840
    minimumWidth: 760
    minimumHeight: 580
    visible: true
    title: qsTr("AutoConfig")
    color: Theme.canvas
    font.family: Theme.family

    header: Rectangle {
        color: Theme.panel
        implicitHeight: headerRows.implicitHeight + 22
        ColumnLayout {
            id: headerRows
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            anchors.leftMargin: 23
            anchors.rightMargin: 23
            spacing: 9

            RowLayout {
                Layout.fillWidth: true
                spacing: 10
                Image {
                    source: "qrc:/autoconfig/assets/icons/logo.svg"
                    Layout.preferredWidth: 29
                    Layout.preferredHeight: 29
                }
                Label {
                    text: qsTr("AutoConfig")
                    color: Theme.ink
                    font.pixelSize: 24
                    font.weight: Font.DemiBold
                }
                Item { Layout.fillWidth: true }
                ActionButton { text: qsTr("Load configuration"); onClicked: openFile.open() }
                ActionButton {
                    objectName: "developerMode"
                    text: qsTr("Developer Mode")
                    active: window.developerMode
                    onClicked: window.developerMode = !window.developerMode
                }
                ActionButton {
                    objectName: "openPatternCode"
                    text: qsTr("Code")
                    onClicked: codeViewer.showFor(window.stage)
                }
                ActionButton {
                    objectName: "openPatternDiagram"
                    text: qsTr("UML Diagrams")
                    onClicked: diagramViewer.showFor(window.stage)
                }
            }
            RowLayout {
                Layout.fillWidth: true
                spacing: 7
                Repeater {
                    model: [qsTr("01. Select Vehicle"), qsTr("02. Customize"), qsTr("03. Checkout")]
                    ActionButton {
                        required property int index
                        required property string modelData
                        objectName: "stage" + index
                        Layout.fillWidth: true
                        Layout.preferredWidth: 1
                        text: modelData
                        active: window.stage === index
                        enabled: index === 0 || window.controller.hasVehicle
                        Accessible.description: active ? qsTr("Current stage") : ""
                        onClicked: window.goToStage(index)
                    }
                }
            }
            FactoryTrace {
                Layout.fillWidth: true
                visible: window.developerMode
                controller: window.controller
                inspectorAvailable: window.stage !== 0
                onInspectorRequested: inspector.open()
            }
        }
    }

    StackLayout {
        id: stageSurface
        anchors.fill: parent
        anchors.margins: 22
        currentIndex: window.stage

        VehicleShowroom {
            controller: window.controller
            onBuildRequested: modelId => {
                if (window.controller.hasVehicle) {
                    window.pendingModel = modelId
                    replaceDialog.open()
                } else {
                    window.startBuild(modelId)
                }
            }
        }
        CustomizationStudio { id: studio; controller: window.controller }
        CheckoutPage { controller: window.controller }
    }
    NumberAnimation {
        id: stageFade
        target: stageSurface
        property: "opacity"
        from: 0.62
        to: 1
        duration: 200
        easing.type: Easing.OutCubic
    }

    footer: Rectangle {
        color: Theme.panel
        visible: window.stage !== 0 || status.visible
        implicitHeight: visible ? footerRows.implicitHeight + 20 : 0

        Rectangle { anchors.left: parent.left; anchors.right: parent.right; height: 1; color: Theme.border }
        ColumnLayout {
            id: footerRows
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            anchors.leftMargin: 23
            anchors.rightMargin: 23
            spacing: 4

            Label {
                id: status
                Layout.fillWidth: true
                visible: false
                text: window.controller.message
                color: window.controller.messageIsError ? Theme.accent : Theme.ok
                wrapMode: Text.WordWrap
                Accessible.role: Accessible.AlertMessage
                Timer { id: statusTimer; interval: 6500; onTriggered: status.visible = false }
                Connections {
                    target: window.controller
                    function onMessageChanged() {
                        status.visible = true
                        statusTimer.restart()
                    }
                }
            }
            RowLayout {
                visible: window.stage !== 0
                Layout.fillWidth: true
                spacing: 9
                ActionButton {
                    objectName: "backToShowroom"
                    visible: window.stage === 1
                    text: qsTr("Back to Showroom")
                    onClicked: window.goToStage(0)
                }
                ActionButton {
                    objectName: "backToCustomization"
                    visible: window.stage === 2
                    text: qsTr("Back to Customization")
                    onClicked: window.goToStage(1)
                }
                ActionButton {
                    objectName: "resetConfiguration"
                    visible: window.stage === 1
                    text: qsTr("Reset configuration")
                    onClicked: resetDialog.open()
                }
                Item { Layout.fillWidth: true }
                ColumnLayout {
                    spacing: 0
                    Label {
                        text: window.stage === 2 ? qsTr("Final payable") : qsTr("Vehicle total")
                        color: Theme.muted
                        font.pixelSize: 11
                    }
                    Label {
                        text: window.stage === 2 ? window.controller.paymentQuote.payable
                                                : window.controller.formatPrice(window.controller.totalPrice)
                        color: Theme.ink
                        font.pixelSize: 22
                        font.weight: Font.DemiBold
                    }
                }
                ActionButton { text: qsTr("Save configuration"); onClicked: saveFile.open() }
                ActionButton {
                    objectName: "continueToCheckout"
                    visible: window.stage === 1
                    emphasis: true
                    text: qsTr("Continue to Checkout")
                    onClicked: window.goToStage(2)
                }
                ActionButton {
                    objectName: "confirmConfiguration"
                    visible: window.stage === 2
                    emphasis: true
                    text: qsTr("Confirm Configuration")
                    onClicked: confirmation.open()
                }
            }
        }
    }

    FileDialog {
        id: openFile
        title: qsTr("Open an AutoConfig configuration")
        nameFilters: [qsTr("AutoConfig configuration (*.json)")]
        onAccepted: {
            if (window.controller.load(selectedFile)) {
                studio.resetView()
                window.goToStage(1)
            }
        }
    }
    FileDialog {
        id: saveFile
        title: qsTr("Save your AutoConfig configuration")
        nameFilters: [qsTr("AutoConfig configuration (*.json)")]
        fileMode: FileDialog.SaveFile
        defaultSuffix: "json"
        onAccepted: window.controller.save(selectedFile)
    }
    Dialog {
        id: replaceDialog
        objectName: "replaceBuildDialog"
        parent: Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(window.width - 45, 440)
        title: qsTr("Start a new build?")
        modal: true
        background: Rectangle { color: Theme.panel; border.color: Theme.border; radius: 10 }
        header: Label {
            text: replaceDialog.title
            color: Theme.ink
            font.pixelSize: 20
            padding: 17
        }
        contentItem: Label {
            text: qsTr("A new build replaces your current vehicle, paint, options, and payment selection.")
            color: Theme.muted
            wrapMode: Text.WordWrap
        }
        footer: Item {
            implicitHeight: 58
            RowLayout {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                anchors.rightMargin: 17
                ActionButton { text: qsTr("Keep current build"); onClicked: replaceDialog.reject() }
                ActionButton { text: qsTr("Start new build"); emphasis: true; onClicked: replaceDialog.accept() }
            }
        }
        onAccepted: window.startBuild(window.pendingModel)
    }
    Dialog {
        id: resetDialog
        objectName: "resetBuildDialog"
        parent: Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(window.width - 45, 430)
        title: qsTr("Reset configuration?")
        modal: true
        background: Rectangle { color: Theme.panel; border.color: Theme.border; radius: 10 }
        header: Label {
            text: resetDialog.title
            padding: 17
            color: Theme.ink
            font.pixelSize: 20
        }
        contentItem: Label {
            wrapMode: Text.WordWrap
            color: Theme.muted
            text: qsTr("Restore the studio paint, clear added options, and select cash payment for this vehicle.")
        }
        footer: Item {
            implicitHeight: 58
            RowLayout {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                anchors.rightMargin: 17
                ActionButton { text: qsTr("Cancel"); onClicked: resetDialog.reject() }
                ActionButton { text: qsTr("Reset"); emphasis: true; onClicked: resetDialog.accept() }
            }
        }
        onAccepted: {
            window.controller.reset()
            studio.resetView()
        }
    }
    Dialog {
        id: confirmation
        objectName: "configurationConfirmation"
        parent: Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(window.width - 45, 650)
        height: Math.min(window.height - 64, 685)
        title: qsTr("Configuration confirmed")
        modal: true
        padding: 17
        header: Label {
            text: confirmation.title
            padding: 17
            color: Theme.accent
            font.pixelSize: 29
            font.weight: Font.DemiBold
        }
        background: Rectangle { color: Theme.panel; border.color: Theme.border; radius: 10 }
        footer: Item {
            implicitHeight: 56
            ActionButton {
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                anchors.rightMargin: 17
                text: qsTr("Close")
                onClicked: confirmation.close()
            }
        }
        contentItem: ScrollView {
            id: confirmationScroll
            contentWidth: availableWidth
            clip: true
            ColumnLayout {
                width: confirmationScroll.availableWidth
                spacing: 11
                PriceSummary { Layout.fillWidth: true; controller: window.controller; compact: true }
                Label {
                    Layout.fillWidth: true
                    text: qsTr("Your configuration is ready to save. This is an illustrative quote.")
                    color: Theme.muted
                    wrapMode: Text.WordWrap
                }
                ActionButton { text: qsTr("Save configuration"); onClicked: saveFile.open() }
            }
        }
    }
    PatternCodeViewer {
        id: codeViewer
        parent: Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(window.width - 40, 1000)
        height: Math.min(window.height - 40, 735)
        controller: window.controller
    }
    PatternDiagramViewer {
        id: diagramViewer
        parent: Overlay.overlay
        anchors.centerIn: parent
        width: Math.min(window.width - 32, 1240)
        height: Math.min(window.height - 32, 810)
    }
    PatternInspector {
        id: inspector
        parent: Overlay.overlay
        controller: window.controller
        x: window.wide ? 24 : (window.width - width) / 2
        y: Math.max(4, (window.height - height) / 2)
        width: window.wide ? Math.min(710, window.width * 0.57) : window.width - 45
        height: Math.min(window.height - 80, 660)
    }
}
