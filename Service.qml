import QtQuick
import Quickshell
import Quickshell.Io

Item {
    id: root
    property var manifest: null
    readonly property string renderer: Quickshell.env("HOME") + "/.local/lib/resonance/resonance"
    readonly property bool supported: Quickshell.screens.length === 1

    Process {
        id: previewProcess
        command: [root.renderer]
        environment: ({ "QT_QPA_PLATFORM": "wayland" })
    }

    IpcHandler {
        target: "thetxeagle.resonance"

        function status(): string {
            return root.supported ? "single-display" : "use-stock"
        }

        function preview(): string {
            if (!root.supported) return "One active screen required"
            if (previewProcess.running) return "Already running"
            previewProcess.running = true
            return "Preview requested"
        }
    }
}
