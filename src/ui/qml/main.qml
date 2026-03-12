import QtQuick
import QtQuick.Window
import QtQuick.Controls
import QtQuick.Layouts

Window {
    id: root
    width: 450
    height: Screen.desktopAvailableHeight

    x: Screen.desktopAvailableWidth - width
    y: Screen.desktopAvailableHeight - height

    visible: true
    title: "CosmoWatcher"

    color: "#080b12"

    flags: Qt.FramelessWindowHint | Qt.WindowStaysOnBottomHint | Qt.Tool

    Rectangle {
        anchors.fill: parent
        color: "transparent"
        border.width: 1
        border.color: "#1a2332"

        Rectangle {
            id: errorBanner
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            height: 50
            color: "#8b0000"
            visible: false
            z: 100

            Text {
                id: errorText
                anchors.centerIn: parent
                color: "#ffffff"
                font.pixelSize: 14
                font.family: "Consolas"
                font.bold: true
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
                errorText.text = "SYS_ERR :: " + message;
                errorBanner.visible = true;
                errorTimer.restart();
            }
            function onStatusUpdated(message) {
                statusText.text = "SYS_STATUS :: " + message.toUpperCase();
            }
        }

        Column {
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.bottom: statusBar.top
            anchors.margins: 20
            spacing: 25

            // --- JWST HEADER ---
            Text {
                text: ">_ JWST_TELEMETRY"
                color: "#00f2ff"
                font.pixelSize: 18
                font.family: "Consolas"
                font.bold: true
                style: Text.Outline
                styleColor: "#005566"
            }

            // --- JWST FEED ---
            ListView {
                id: jwstView
                width: parent.width
                height: 240
                orientation: ListView.Horizontal
                model: observationModel
                spacing: 15
                clip: true

                ScrollBar.horizontal: ScrollBar {
                    id: hbar
                    policy: ScrollBar.AlwaysOn
                    contentItem: Rectangle {
                        implicitHeight: 4
                        radius: 2
                        color: hbar.pressed ? "#00f2ff" : "#005566"
                    }
                }
                MouseArea {
                    anchors.fill: parent
                    acceptedButtons: Qt.NoButton
                    onWheel: function(wheel) {
                        let step = wheel.angleDelta.y * 1.5;
                        let maxX = Math.max(0, jwstView.contentWidth - jwstView.width);

                        jwstView.contentX = Math.max(0, Math.min(jwstView.contentX - step, maxX));
                    }
                }

                delegate: Item {
                    width: 320
                    height: 240

                    Rectangle {
                        anchors.fill: parent
                        color: "#0c111a"
                        border.width: 1
                        border.color: "#1f2b3d"

                        Image {
                            id: obsImage
                            anchors.fill: parent
                            anchors.margins: 1
                            source: model.imageUrl
                            fillMode: Image.PreserveAspectCrop
                            asynchronous: true

                            opacity: status === Image.Ready ? 1 : 0
                            Behavior on opacity { NumberAnimation { duration: 300 } }
                        }

                        Rectangle {
                            anchors.bottom: parent.bottom
                            width: parent.width
                            height: 80
                            gradient: Gradient {
                                GradientStop { position: 0.0; color: "transparent" }
                                GradientStop { position: 1.0; color: "#000000" }
                            }
                        }

                        Column {
                            anchors.bottom: parent.bottom
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.margins: 10
                            spacing: 4

                            Text {
                                width: parent.width
                                text: model.details
                                color: "#ffffff"
                                font.pixelSize: 14
                                font.bold: true
                                elide: Text.ElideRight
                                maximumLineCount: 1
                            }

                            RowLayout {
                                width: parent.width
                                Text {
                                    text: "PRG:" + model.programId
                                    color: "#00f2ff"
                                    font.pixelSize: 12
                                    font.family: "Consolas"
                                }
                                Item { Layout.fillWidth: true }
                                Text {
                                    text: "ID:" + model.observationId
                                    color: "#6b7a8f"
                                    font.pixelSize: 10
                                    font.family: "Consolas"
                                }
                            }
                        }

                        MouseArea {
                            anchors.fill: parent
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                lightboxImage.source = model.imageUrl;
                                lightbox.currentDetails = model.details;
                                lightbox.currentProgramId = model.programId;
                                lightbox.currentObsId = model.observationId;
                                lightbox.visible = true;
                            }
                        }
                    }
                }
            }

            // --- ARXIV HEADER ---
            Text {
                text: ">_ ARXIV_DATALINK"
                color: "#ff8c00"
                font.pixelSize: 18
                font.family: "Consolas"
                font.letterSpacing: 2
                font.bold: true
            }

            ListView {
                id: arxivView
                width: parent.width
                height: parent.height - jwstView.height - 120
                model: arxivModel
                spacing: 20
                clip: true

                delegate: Column {
                    width: arxivView.width
                    spacing: 6

                    Text {
                        width: parent.width
                        text: model.title
                        color: "#e2e8f0"
                        font.pixelSize: 16
                        font.bold: true
                        wrapMode: Text.WordWrap
                    }

                    Text {
                        width: parent.width
                        text: model.summary
                        color: "#94a3b8"
                        font.pixelSize: 13
                        wrapMode: Text.WordWrap
                        lineHeight: 1.2
                    }

                    Text {
                        width: parent.width
                        text: "TS: " + model.published
                        color: "#475569"
                        font.pixelSize: 11
                        font.family: "Consolas"
                    }

                    Rectangle {
                        width: parent.width
                        height: 1
                        color: "#1e293b"
                        anchors.margins: { top: 10 }
                    }
                }
            }
        }
        // --- FOOTER STATUS BAR ---
        Rectangle {
            id: statusBar
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            height: 25
            color: "#0a0f18"
            border.width: 1
            border.color: "#1a2332"

            Text {
                id: statusText
                anchors.verticalCenter: parent.verticalCenter
                anchors.left: parent.left
                anchors.margins: 15
                text: "SYS_STATUS :: INITIALIZING DATALINK..."
                color: "#4ade80"
                font.pixelSize: 11
                font.family: "Consolas"
                font.bold: true
            }
        }
    }

    // --- FULLSCREEN LIGHTBOX ---
    Rectangle {
        id: lightbox
        anchors.fill: parent
        color: Qt.rgba(0, 0, 0, 0.95)
        visible: false
        z: 999

        property string currentDetails: ""
        property string currentProgramId: ""
        property string currentObsId: ""

        Image {
            id: lightboxImage
            anchors.fill: parent
            anchors.margins: 20
            fillMode: Image.PreserveAspectFit
            asynchronous: true
        }

        Rectangle {
            anchors.bottom: parent.bottom
            anchors.left: parent.left
            anchors.right: parent.right
            height: 120
            gradient: Gradient {
                GradientStop { position: 0.0; color: "transparent" }
                GradientStop { position: 0.3; color: Qt.rgba(0, 0, 0, 0.8) }
                GradientStop { position: 1.0; color: "#000000" }
            }

            Column {
                anchors.bottom: parent.bottom
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.margins: 30
                spacing: 10

                Text {
                    width: parent.width
                    text: lightbox.currentDetails
                    color: "#ffffff"
                    font.pixelSize: 18
                    font.bold: true
                    wrapMode: Text.WordWrap
                }

                RowLayout {
                    width: parent.width
                    Text {
                        text: "PRG_ID: " + lightbox.currentProgramId
                        color: "#00f2ff"
                        font.pixelSize: 14
                        font.family: "Consolas"
                    }
                    Item { Layout.fillWidth: true }
                    Text {
                        text: "SYS_ID: " + lightbox.currentObsId
                        color: "#6b7a8f"
                        font.pixelSize: 12
                        font.family: "Consolas"
                    }
                }
            }
        }

        Text {
            anchors.top: parent.top
            anchors.right: parent.right
            anchors.margins: 20
            text: "[ ESC / CLICK TO CLOSE ]"
            color: "#00f2ff"
            font.pixelSize: 14
            font.family: "Consolas"
            font.bold: true
        }

        MouseArea {
            anchors.fill: parent
            onClicked: lightbox.visible = false
        }

        focus: visible
        Keys.onEscapePressed: visible = false
    }

    DragHandler {
        onActiveChanged: if (active) root.startSystemMove()
    }
}
