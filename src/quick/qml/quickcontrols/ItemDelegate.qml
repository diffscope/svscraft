/******************************************************************************
 * Copyright (c) 2025 OpenVPI                                                 *
 *                                                                            *
 * This file is part of SVSCraft                                              *
 *                                                                            *
 * SVSCraft is free software: you can redistribute it and/or modify it under  *
 * the terms of the GNU Lesser General Public License as published by the     *
 * Free Software Foundation, either version 3 of the License, or (at your     *
 * option) any later version.                                                 *
 *                                                                            *
 * SVSCraft is distributed in the hope that it will be useful, but WITHOUT    *
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or      *
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public        *
 * License for more details.                                                  *
 *                                                                            *
 * You should have received a copy of the GNU Lesser General Public License   *
 * along with SVSCraft. If not, see <https://www.gnu.org/licenses/>.          *
 ******************************************************************************/

import QtQuick
import QtQuick.Templates as T
import QtQuick.Controls.impl as Impl

import SVSCraft
import SVSCraft.UIComponents
import SVSCraft.UIComponents.impl

T.ItemDelegate {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding, implicitIndicatorHeight + topPadding + bottomPadding)

    padding: 8
    spacing: 4

    font: Theme.font

    readonly property int effectiveControlType: control.background instanceof ButtonRectangle ? control.background.effectiveControlType : SVS.CT_Normal

    readonly property color _baseForegroundColor: Theme.foregroundColor(control.ThemedItem.foregroundLevel, control.effectiveControlType)
    readonly property color _foregroundColor: !control.enabled ? Theme.foregroundDisabledColorChange.apply(_baseForegroundColor) :
                                              control.down ? Theme.foregroundPressedColorChange.apply(_baseForegroundColor) :
                                              control.hovered ? Theme.foregroundHoveredColorChange.apply(_baseForegroundColor) :
                                              _baseForegroundColor

    icon.width: 16
    icon.height: 16
    icon.color: control._foregroundColor
    Behavior on icon.color {
        ColorAnimation {
            duration: Theme.colorAnimationDuration
            easing.type: Easing.OutCubic
        }
    }

    DescriptiveText.statusTip: action?.DescriptiveAction.statusTip ?? ""
    DescriptiveText.contextHelpTip: action?.DescriptiveAction.contextHelpTip ?? ""
    DescriptiveText.activated: hovered

    contentItem: Impl.IconLabel {
        spacing: control.spacing
        mirrored: control.mirrored
        display: control.display
        alignment: control.display === Impl.IconLabel.IconOnly || control.display === Impl.IconLabel.TextUnderIcon ? Qt.AlignCenter : Qt.AlignLeft

        icon: control.icon
        text: control.text
        font: control.font
        color: control._foregroundColor
        Behavior on color {
            ColorAnimation {
                duration: Theme.colorAnimationDuration
                easing.type: Easing.OutCubic
            }
        }
    }

    background: ButtonRectangle {
        control: control
        flat: true
        implicitWidth: 100
        implicitHeight: 28
        effectiveControlType: control.highlighted && (control.enabled || !control.ThemedItem.flat) ? SVS.CT_Accent : SVS.CT_Normal
        readonly property color fillColor: control.highlighted ? Theme.menuItemHoveredColor : Theme.buttonColor
        color: {
            if (!control.enabled)
                return control.ThemedItem.flat ? "transparent" : Theme.controlDisabledColorChange.apply(fillColor)
            if (control.down)
                return Theme.controlPressedColorChange.apply(fillColor)
            if (control.hovered)
                return Theme.controlHoveredColorChange.apply(fillColor)
            return control.highlighted || !control.ThemedItem.flat ? fillColor : "transparent"
        }
        radius: 4
    }
}
