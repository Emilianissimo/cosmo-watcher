import QtQuick
import QtQuick.Window
import QtQuick.Controls

Window {
    id: root
    width: 400
    height: 700
    visible: true
    title: "CosmoWatcher"
    color: "transparent"

    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnBottomHint | Qt.Tool

    Rectangle {
        anchors.fill: parent
        anchors.margins: 10
        color: Qt.rgba(.05, .05, .1, .7)
        radius: 15
        border.width: 1
        border.color: Qt.rgba(1, 1, 1, .1)

        Rectangle {
            id: errorBanner
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.margins: 10
            height: 40
            color: "#cc0000"
            radius: 5
            visible: false
            z: 100

            Text {
                id: errorText
                anchors.centerIn: parent
                color: "white"
                font.pixelSize: 12
            }

            Timer {
                id: errorTimer
                interval: 5000
                onTriggered: errorBanner.visible = false
            }
        }

        Connections {
            target: engine
            function onGlobalError(message) {
                errorText.text = message;
                errorBanner.visible = true;
                errorTimer.restart();
            }
        }

        Column {
            anchors.fill: parent
            anchors.margins: 15
            spacing: 20

            // --- JWST ---
            Text {
                text: "JAMES WEBB SPACE TELESCOPE"
                color: "#00f2ff"
                font.pixelSize: 12
                font.bold: true
            }

            ListView {
                id: jwstView
                width: parent.width
                height: 100
                orientation: ListView.Horizontal
                model: observationModel
                spacing: 10
                clip: true

                delegate: Item {
                    width: 260
                    height: 180

                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: 5
                        radius: 10
                        clip: true
                        color: "#1a1a1a"

                        Image {
                            anchors.fill: parent
                            source: model.imageUrl
                            fillMode: Image.PreserveAspectCrop
                            asynchronous: true

                            opacity: status === Image.Ready ? 1 : 0
                            Behavior on opacity { NumberAnimation { duration: 500 } }
                        }

                        Rectangle {
                            anchors.bottom: parent.bottom
                            width: parent.width
                            height: 65
                            color: Qt.rgba(0, 0, 0, 0.7)

                            Column {
                                anchors.fill: parent
                                anchors.margins: 8
                                spacing: 2

                                Text {
                                    width: parent.width
                                    text: model.details
                                    color: "white"
                                    font.pixelSize: 11
                                    font.bold: true
                                    elide: Text.ElideRight
                                    maximumLineCount: 1
                                }

                                Text {
                                    text: "Program: " + model.programId
                                    color: "#00f2ff"
                                    font.pixelSize: 10
                                }

                                Text {
                                    text: "Obs ID: " + model.observationId
                                    color: "#aaa"
                                    font.pixelSize: 9
                                    font.family: "Consolas"
                                }
                            }
                        }

                        Rectangle {
                            anchors.fill: parent
                            radius: 10
                            color: "transparent"
                            border.width: 1
                            border.color: Qt.rgba(1, 1, 1, 0.1)
                        }
                    }
                }
            }

            // --- ArXiv ---
            Text {
                text: "LATEST ARXIV PREPRINTS"
                color: "#ff8c00"
                font.pixelSize: 12
                font.letterSpacing: 2
                font.bold: true
            }

            ListView {
                id: arxivView
                width: parent.width
                height: parent.height - jwstView.height - 100
                model: arxivModel
                spacing: 15
                clip: true

                delegate: Column {
                    width: arxivView.width
                    spacing: 4

                    Text {
                        width: parent.width
                        text: model.title
                        color: "white"
                        font.pixelSize: 14
                        font.bold: true
                        wrapMode: Text.WordWrap
                    }

                    Text {
                        width: parent.width
                        text: model.summary
                        color: "white"
                        font.pixelSize: 12
                        wrapMode: Text.WordWrap
                    }

                    Text {
                        width: parent.width
                        text: model.published
                        color: "#888"
                        font.pixelSize: 10
                    }

                    Rectangle {
                        width: parent.width
                        height: 1
                        color: Qt.rgba(1, 1, 1, .05)
                    }
                }
            }
        }
    }

    DragHandler {
        onActiveChanged: if (active) root.startSystemMove()
    }
}
