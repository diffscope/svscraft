import QtQml
import QtQuick
import QtQuick.Templates as T

import SVSCraft
import SVSCraft.UIComponents
import SVSCraft.UIComponents.impl

Rectangle {
    required property Item control

    property bool flat: control.flat || control.ThemedItem.flat
    property bool checked: control.checked || control.checkState === Qt.PartiallyChecked
    property bool visualFocus: control.visualFocus
    property bool down: control.down
    property bool hovered: control.hovered
    readonly property bool selected: !!control.highlighted || !!control.checkable && checked
    readonly property int fillType: {
        const type = control.ThemedItem.controlType
        if (selected)
            return !flat && type === SVS.CT_Normal ? SVS.CT_Accent : type
        return control.checkable ? SVS.CT_Normal : type
    }
    property bool hasAccentBackground: fillType !== SVS.CT_Normal
                            && (!flat || control.enabled && (selected || down || hovered))
    readonly property color baseColor: {
        const color = Theme.controlColor(fillType)
        return flat && selected && fillType === SVS.CT_Normal
            ? Theme.controlCheckedColorChange.apply(color) : color
    }
    readonly property color idleColor: transparentIf(flat && !selected, baseColor)

    function transparentIf(condition, color) {
        return condition ? Qt.rgba(color.r, color.g, color.b, 0) : color
    }

    color: {
        if (!control.enabled)
            return transparentIf(flat, Theme.controlDisabledColorChange.apply(idleColor))
        if (down)
            return Theme.controlPressedColorChange.apply(baseColor)
        if (hovered)
            return Theme.controlHoveredColorChange.apply(baseColor)
        return idleColor
    }
    border.color: visualFocus ? Theme.navigationColor :
            Theme.flatButtonHighContrastBorderColor.a === 0 || ((!control.enabled || !hovered) && !down && !checked && !control.highlighted) ? Theme.borderColor :
            Theme.flatButtonHighContrastBorderColor
    border.width: visualFocus ? 2 : flat && (((!control.enabled || !hovered) && !down && !checked && !control.highlighted) || Theme.flatButtonHighContrastBorderColor.a === 0) ? 0 : 1

    Behavior on color {
        ColorAnimation {
            duration: Theme.colorAnimationDuration
            easing.type: Easing.OutCubic
        }
    }

    Behavior on border.color {
        ColorAnimation {
            duration: Theme.colorAnimationDuration
            easing.type: Easing.OutCubic
        }
    }
}