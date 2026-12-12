import QtQuick
import Quickshell
import qs.Commons
import qs.Commons as Commons
Item {
  id: scene
  readonly property real unit: Math.min(width / 1920, height / 1080)
  property bool typing: false
  property real fieldOffset: 0
  Image {
    anchors.fill: parent
    source: Qt.resolvedUrl("lock.png")
    fillMode: Image.PreserveAspectCrop
  }
  Image {
    id: crest
    width: 368 * scene.unit
    height: width
    anchors.centerIn: parent
    anchors.verticalCenterOffset: -155 * scene.unit
    source: Qt.resolvedUrl("crest.png")
    mipmap: true
  }
  FontLoader { id: ink; source: Qt.resolvedUrl("TiroDevanagariMarathi-Regular.ttf") }
  SystemClock { id: clock; precision: SystemClock.Minutes }
  Text {
    anchors.centerIn: parent
    anchors.verticalCenterOffset: 72 * scene.unit
    color: "#ffdc94"
    font.family: ink.status === FontLoader.Ready ? ink.name : "Noto Serif Devanagari"
    font.pixelSize: Math.max(18, 76 * scene.unit)
    textFormat: Text.PlainText
    text: Qt.formatTime(clock.date, "HH:mm").replace(/[0-9]/g, d => "०१२३४५६७८९".charAt(Number(d)))
  }
  Item {
    anchors.centerIn: parent
    anchors.verticalCenterOffset: scene.fieldOffset
    width: 590
    height: 216
    opacity: scene.typing ? 0.90 : 0.26
    Behavior on opacity { NumberAnimation { duration: Style.duration(180); easing.type: Easing.OutCubic } }
    Canvas {
      anchors.fill: parent
      onPaint: {
        const ctx = getContext("2d")
        ctx.scale(1, height / width)
        const gold = ctx.createRadialGradient(width/2,width/2,20,width/2,width/2,width/2)
        gold.addColorStop(0,"#ff8a30")
        gold.addColorStop(1,"rgba(255,138,48,0)")
        ctx.fillStyle = gold
        ctx.fillRect(0,0,width,width)
      }
    }
  }
}
