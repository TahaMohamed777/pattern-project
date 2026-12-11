pragma Singleton
import QtQuick

QtObject {
    readonly property color canvas: "#101113"
    readonly property color panel: "#18191c"
    readonly property color floating: "#222428"
    readonly property color border: "#36383c"
    readonly property color ink: "#f4f2ef"
    readonly property color muted: "#b6b8bd"
    readonly property color accent: "#efbb90"
    readonly property color accentSurface: "#352820"
    readonly property color ok: "#b6d9c4"
    readonly property string family: "Segoe UI"
    readonly property var paymentMethods: [
        { name: qsTr("Cash Payment"), description: qsTr("Pay the full amount upfront.") },
        { name: qsTr("Installment Payment"), description: qsTr("Spread the cost across monthly installments.") },
        { name: qsTr("Bank Financing"), description: qsTr("Choose a longer monthly payment term.") }
    ]
}
