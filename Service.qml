import QtQuick
import Quickshell
import Quickshell.Io

Item {
    id: root
    property var manifest: null
    readonly property string renderer: Quickshell.env("HOME") + "/.local/lib/resonance/resonance"
    readonly property bool supported: Quickshell.screens.length > 0

    Process {
        id: previewProcess
        command: [root.renderer]
        environment: ({ "QT_QPA_PLATFORM": "wayland" })
    }

    IpcHandler {
        target: "thetxeagle.resonance"

        function status(): string {
            if (!root.supported) return "use-stock"
            return Quickshell.screens.length === 1 ? "single-display" : "multi-display"
        }

        function preview(): string {
            if (!root.supported) return "No active displays"
            if (previewProcess.running) return "Already running"
            previewProcess.running = true
            return "Preview requested"
        }
    }
}
