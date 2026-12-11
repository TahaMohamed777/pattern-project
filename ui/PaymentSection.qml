import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

ColumnLayout {
    id: payment
    required property var controller
    spacing: 9

    Label {
        Layout.fillWidth: true
        text: qsTr("Payment method")
        color: Theme.ink
        font.pixelSize: 23
        font.weight: Font.DemiBold
    }
    ButtonGroup { id: paymentGroup }
    Repeater {
        model: Theme.paymentMethods
        ActionButton {
            id: card
            required property int index
            required property var modelData
            readonly property var quote: payment.controller.paymentChoices[index]
            objectName: "paymentMethod" + index
            Layout.fillWidth: true
            implicitHeight: Math.max(104, contentItem.implicitHeight + topPadding + bottomPadding)
            topPadding: 12
            bottomPadding: 12
            text: modelData.name
            active: payment.controller.paymentMethod === index
            checkable: true
            checked: active
            ButtonGroup.group: paymentGroup
            Accessible.description: rate.text + " " + terms.text
            onClicked: payment.controller.selectPayment(index)

            contentItem: RowLayout {
                spacing: 12
                Rectangle {
                    Layout.preferredWidth: 42
                    Layout.preferredHeight: 42
                    Layout.alignment: Qt.AlignTop
                    radius: 3
                    color: card.active ? "#473228" : Theme.floating
                    PaymentIcon {
                        method: card.index
                        anchors.centerIn: parent
                        width: 25
                        height: 25
                    }
                }
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 4
                    Label {
                        Layout.fillWidth: true
                        text: card.text
                        color: Theme.ink
                        font.pixelSize: 16
                        font.weight: Font.DemiBold
                    }
                    Label {
                        Layout.fillWidth: true
                        text: card.modelData.description
                        wrapMode: Text.WordWrap
                        color: Theme.muted
                    }
                    Label {
                        id: rate
                        Layout.fillWidth: true
                        text: card.index === 0 ? qsTr("%1 cash discount").arg(card.quote.adjustment)
                                               : qsTr("%1 additional cost").arg(card.quote.adjustment)
                        color: Theme.accent
                        font.weight: Font.DemiBold
                        wrapMode: Text.WordWrap
                    }
                    Label {
                        id: terms
                        objectName: "paymentTerms" + card.index
                        Layout.fillWidth: true
                        visible: card.quote.months > 0
                        text: visible ? qsTr("About %1 per month for %2 months").arg(card.quote.monthly).arg(card.quote.months) : ""
                        wrapMode: Text.WordWrap
                        color: Theme.ink
                    }
                }
                Rectangle {
                    Layout.preferredWidth: 15
                    Layout.preferredHeight: 15
                    Layout.alignment: Qt.AlignTop
                    color: "transparent"
                    border.color: card.active ? Theme.accent : Theme.muted
                    radius: 8
                    Rectangle {
                        anchors.centerIn: parent
                        width: 7
                        height: 7
                        radius: 4
                        visible: card.active
                        color: Theme.accent
                    }
                }
            }
        }
    }
    Label {
        Layout.fillWidth: true
        text: qsTr("Illustrative payment terms. Amounts in USD.")
        wrapMode: Text.WordWrap
        color: Theme.muted
        font.pixelSize: 12
    }
}
