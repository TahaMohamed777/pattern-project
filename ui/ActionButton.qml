import QtQuick
import QtQuick.Controls
import AutoConfigUi

Button {
    id: action
    property bool emphasis: false
    property bool active: false
    implicitHeight: 38
    leftPadding: 14
    rightPadding: 14
    hoverEnabled: true
    font.family: Theme.family
    font.pixelSize: 13
    font.weight: action.emphasis || action.active ? Font.DemiBold : Font.Medium

    contentItem: Text {
        text: action.text
        font: action.font
        color: action.emphasis ? "#1b1014" : Theme.ink
        opacity: action.enabled ? 1 : 0.55
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }

    background: Rectangle {
        radius: 4
        color: action.emphasis ? (action.down ? "#d7a37c" : action.hovered ? "#ffd3af" : Theme.accent)
            : action.active ? Theme.accentSurface
            : action.down ? "#303236" : action.hovered ? Theme.floating : Theme.panel
        border.color: action.visualFocus ? Theme.ink : action.active ? Theme.accent : Theme.border
        border.width: action.visualFocus ? 2 : 1
        Behavior on color { ColorAnimation { duration: 135 } }
    }
}
