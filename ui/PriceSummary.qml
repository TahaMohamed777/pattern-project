import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

ColumnLayout {
    id: summary
    required property var controller
    property bool compact: false
    readonly property var quote: controller.paymentQuote
    readonly property var selectedOptions: Array.from(controller.chain).slice(1)
    spacing: 8

    Label {
        visible: !summary.compact
        text: qsTr("Order summary")
        color: Theme.ink
        font.pixelSize: 23
        font.weight: Font.DemiBold
    }
    Rectangle {
        Layout.fillWidth: true
        Layout.preferredHeight: summary.compact ? 166 : Math.max(158, Math.min(205, summary.width * 0.44))
        color: Theme.canvas
        radius: 3
        clip: true
        Image {
            anchors.fill: parent
            source: summary.controller.hasVehicle ? "image://cars/" + summary.controller.car.id
                + "/side/" + summary.controller.paintId + "/" + summary.controller.previewOptions : ""
            fillMode: Image.PreserveAspectCrop
            asynchronous: true
        }
    }
    Label {
        Layout.fillWidth: true
        text: summary.controller.car.name
        color: Theme.ink
        font.pixelSize: 23
        font.weight: Font.DemiBold
        wrapMode: Text.WordWrap
    }
    Label {
        objectName: summary.compact ? "" : "orderColor"
        text: qsTr("Exterior color · %1").arg(summary.controller.paintName)
        color: Theme.muted
    }
    Rectangle { Layout.fillWidth: true; implicitHeight: 1; color: Theme.border }

    Repeater {
        model: [
            { label: qsTr("Base vehicle price"), value: summary.controller.formatPrice(summary.controller.basePrice) }
        ].concat(summary.selectedOptions.map(step => ({
            label: step.label, value: "+" + summary.controller.formatPrice(step.addedCost)
        }))).concat([
            { label: qsTr("Total customization"), value: summary.controller.formatPrice(summary.controller.optionsPrice) },
            { label: qsTr("Customized vehicle"), value: summary.quote.vehicle },
            { label: summary.quote.discount ? qsTr("Cash discount") : qsTr("Additional cost"), value: summary.quote.adjustment }
        ])
        RowLayout {
            required property var modelData
            Layout.fillWidth: true
            spacing: 10
            Label {
                Layout.fillWidth: true
                text: parent.modelData.label
                color: Theme.muted
                wrapMode: Text.WordWrap
            }
            Label { text: parent.modelData.value; color: Theme.ink }
        }
    }

    Rectangle { Layout.fillWidth: true; implicitHeight: 1; color: Theme.border }
    RowLayout {
        Layout.fillWidth: true
        Label { Layout.fillWidth: true; text: qsTr("Final payable amount"); color: Theme.ink; wrapMode: Text.WordWrap }
        Label {
            objectName: summary.compact ? "confirmedPayable" : "displayedPayable"
            text: summary.quote.payable
            color: Theme.accent
            font.pixelSize: 27
            font.weight: Font.DemiBold
        }
    }
    Label {
        objectName: summary.compact ? "confirmedMonthly" : "displayedMonthly"
        Layout.fillWidth: true
        visible: summary.quote.months > 0
        text: qsTr("About %1 per month for %2 months").arg(summary.quote.monthly).arg(summary.quote.months)
        color: Theme.muted
        wrapMode: Text.WordWrap
    }
    Label {
        visible: summary.compact
        text: Theme.paymentMethods[summary.controller.paymentMethod].name
        color: Theme.muted
    }
}
