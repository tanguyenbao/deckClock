import QtQuick

// Stand-in data for the UI review. The C++ backend will expose the same names.
QtObject {
    id: demo

    property int transport: 0               // 0 Wi-Fi, 1 BLE
    property bool connected: true
    readonly property string statusText: connected ? "Connected to deckclock.local (192.168.1.42)" : "Not connected"
    property string address: "deckclock.local"
    property var devices: ["DeckClock (BLE, -58 dBm)"]
    property string token: ""
    property int deviceIndex: 0
    property bool autoConnect: true
    readonly property bool hasTray: false

    property string clockTime: "10:42:07"
    property string nowPlaying: "Artist - Song title"
    property bool playing: true
    property int cpu: 23
    property int gpu: 41
    property int ram: 58
    property int disk: 67
    property string lastSent: "10:42:07"
    property var logLines: ["TX time 1797482527 420", "RX key play", "TX music Song title", "TX pc 23 52 48 41 58 67"]

    property bool startWithWindows: true
    property bool startMinimized: false
    property bool keepScreenOn: false
    property bool closeToTray: true
    property bool sendPcTime: true
    property int uploadPercent: -1          // -1 = no upload running

    readonly property ListModel shortcuts: ListModel {
        ListElement { label: "Chrome"; program: "C:\\Program Files\\Google\\Chrome\\Application\\chrome.exe"; arguments: "--profile-directory=Default" }
        ListElement { label: "VS Code"; program: "C:\\Programs\\Microsoft VS Code\\Code.exe"; arguments: "" }
        ListElement { label: "Spotify"; program: "C:\\Programs\\Spotify\\Spotify.exe"; arguments: "" }
        ListElement { label: "Explorer"; program: "C:\\Windows\\explorer.exe"; arguments: "" }
        ListElement { label: "Steam"; program: "C:\\Program Files (x86)\\Steam\\steam.exe"; arguments: "-silent" }
        ListElement { label: "Discord"; program: "C:\\Programs\\Discord\\Update.exe"; arguments: "--processStart Discord.exe" }
        ListElement { label: ""; program: ""; arguments: "" }
    }
    readonly property ListModel alarms: ListModel {
        ListElement { hour: 7; minute: 30; label: "Wake up"; days: 62; active: true }
        ListElement { hour: 9; minute: 0; label: "Weekend"; days: 65; active: false }
        ListElement { hour: 22; minute: 30; label: "Sleep"; days: 127; active: true }
    }

    function connectBoard() { connected = true }
    function disconnectBoard() { connected = false }
    function scan() {}
    function browseProgram(index) {}
    function testShortcut(index) {}
    function saveShortcuts() {}
    function chooseFirmware() { uploadPercent = 45 }
    function addAlarm() { alarms.append({ hour: 8, minute: 0, label: "New alarm", days: 62, active: true }) }
    function removeAlarm(index) { alarms.remove(index) }
}
