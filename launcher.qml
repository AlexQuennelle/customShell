import QtQuick
import QtQuick.Window
import QtQuick.Controls

// import Shell

Item {
    id: root

    property var pos: win.position
    property real w: win.width
    property real h: win.height

    Component.onCompleted: {}

    // onFocusChanged: val => {
    //     console.log(val);
    // }

    Rectangle {
        id: container

        x: root.pos.x
        y: root.pos.y
        width: root.w
        height: root.h

        color: button.containsMouse ? "white" : "grey"

        MouseArea {
            id: button

            anchors {
                fill: parent
            }

            hoverEnabled: true
            acceptedButtons: Qt.LeftButton

            onClicked: event => {
                if (event.button === Qt.LeftButton) {
                    win.Hide();
                }
            }
        }
    }
}
