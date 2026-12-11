import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import AutoConfigUi

ScrollView {
    id: checkout
    required property var controller
    readonly property bool wide: availableWidth >= 700
    contentWidth: availableWidth
    clip: true

    ColumnLayout {
        width: checkout.availableWidth
        spacing: 13
        Label {
            text: qsTr("Payment and Checkout")
            color: Theme.ink
            font.pixelSize: 31
            font.weight: Font.DemiBold
        }

        GridLayout {
            Layout.fillWidth: true
            columns: checkout.wide ? 2 : 1
            columnSpacing: 14
            rowSpacing: 13
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredWidth: checkout.wide ? checkout.availableWidth * 0.44 : checkout.availableWidth
                Layout.alignment: Qt.AlignTop
                implicitHeight: payments.implicitHeight + 34
                color: Theme.panel
                border.color: Theme.border
                radius: 4
                PaymentSection {
                    id: payments
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.margins: 17
                    controller: checkout.controller
                }
            }
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredWidth: checkout.wide ? checkout.availableWidth * 0.56 : checkout.availableWidth
                Layout.alignment: Qt.AlignTop
                implicitHeight: order.implicitHeight + 34
                color: Theme.panel
                border.color: Theme.border
                radius: 4
                PriceSummary {
                    id: order
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.margins: 17
                    controller: checkout.controller
                }
            }
        }
    }
}
