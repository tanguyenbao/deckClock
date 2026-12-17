pragma Singleton
import QtQuick

// Colors and sizes taken from the Stitch HTML export.
QtObject {
    readonly property string fontFamily: "Segoe UI"
    readonly property color text: "#eceef1"
    readonly property color muted: "#a3aab4"
    readonly property color outline: "#6f7681"
    readonly property color cardBorder: "#44474a"
    readonly property color field: "#050607"
    readonly property color ink: "#0c0d10"

    readonly property Gradient windowFill: Gradient {
        GradientStop { position: 0.0; color: "#15171b" }
        GradientStop { position: 1.0; color: "#0c0d10" }
    }
    readonly property Gradient cardFill: Gradient {
        GradientStop { position: 0.0; color: "#17191e" }
        GradientStop { position: 1.0; color: "#0d0e11" }
    }
    readonly property Gradient darkFill: Gradient {
        GradientStop { position: 0.0; color: "#30343b" }
        GradientStop { position: 0.48; color: "#15171b" }
        GradientStop { position: 0.8; color: "#0c0d10" }
        GradientStop { position: 1.0; color: "#1a1c21" }
    }
    readonly property Gradient silverFill: Gradient {
        GradientStop { position: 0.0; color: "#f7f8fa" }
        GradientStop { position: 0.48; color: "#cdd1d8" }
        GradientStop { position: 0.78; color: "#a3a9b3" }
        GradientStop { position: 1.0; color: "#d9dce2" }
    }
}
