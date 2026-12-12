import QtQuick
import QtMultimedia
import Quickshell
import Quickshell.Io
import Quickshell.Wayland
ShellRoot {
  id: root
  property bool armed: false
  Timer { running: true; interval: 320; onTriggered: root.armed = true }
  // Keep the native idle timer in charge of locking. Close on the first input or lock.
  IdleMonitor {
    timeout: 1
    respectInhibitors: false
    onIsIdleChanged: if (root.armed && !isIdle) Qt.quit()
  }
  Process {
    id: state
    command: ["omarchy-shell", "lock", "isLocked"]
    stdout: StdioCollector { onStreamFinished: if (text.trim() === "true") Qt.quit() }
  }
  Timer {
    interval: 2000
    running: true
    repeat: true
    onTriggered: if (!state.running) state.running = true
  }
  Timer {
    interval: 3000
    running: Quickshell.env("SWARAJYA_TEST") === "1"
    onTriggered: Qt.quit()
  }
  Variants {
    model: Quickshell.screens
    PanelWindow {
      id: panel
      required property var modelData
      screen: modelData
      color: "#060509"
      anchors { top: true; bottom: true; left: true; right: true }
      exclusionMode: ExclusionMode.Ignore
      WlrLayershell.layer: WlrLayer.Overlay
      WlrLayershell.namespace: "swarajya-night"
      WlrLayershell.keyboardFocus: WlrKeyboardFocus.Exclusive
      Image { anchors.fill: parent; source: Qt.resolvedUrl("Night.png"); fillMode: Image.PreserveAspectFit }
      VideoOutput {
        id: display
        anchors.fill: parent
        fillMode: VideoOutput.PreserveAspectFit
        focus: true
        Keys.onPressed: event => { event.accepted = true; Qt.quit() }
      }
      MediaPlayer {
        source: Qt.resolvedUrl("saver.mp4")
        videoOutput: display
        loops: MediaPlayer.Infinite
        Component.onCompleted: play()
        onErrorOccurred: (error, message) => console.warn(message)
        onPlaybackStateChanged: if (playbackState === MediaPlayer.PlayingState) console.log("Swarajya playback started")
      }
      MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.BlankCursor
        acceptedButtons: Qt.AllButtons
        onPositionChanged: if (root.armed) Qt.quit()
        onPressed: Qt.quit()
        onWheel: Qt.quit()
      }
    }
  }
}
