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

import QtQml
import QtQuick
import QtQuick.Templates as T
import QtQuick.Controls.impl as Impl // NOTE: Qt Quick private API

import SVSCraft
import SVSCraft.UIComponents
import SVSCraft.UIComponents.impl

T.MenuBarItem {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding)

    padding: 4
    leftPadding: 8
    rightPadding: 8
    spacing: 4

    containmentMask: Item {
        x: (control.width - width) / 2
        y: (control.height - height) / 2
        width: control.width + (control.menuBar?.spacing ?? 0)
        height: Math.max(control.height, control.menuBar?.height ?? 0)
    }

    font: Theme.font

    readonly property int _effectiveControlType: control.background instanceof ButtonRectangle ? control.background.effectiveControlType : SVS.CT_Normal

    readonly property color _baseForegroundColor: Theme.foregroundColor(SVS.FL_Primary, control._effectiveControlType)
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

    DescriptiveText.statusTip: menu?.DescriptiveAction.statusTip ?? ""
    DescriptiveText.contextHelpTip: menu?.DescriptiveAction.contextHelpTip ?? ""
    DescriptiveText.activated: hovered

    contentItem: Impl.IconLabel {
        spacing: control.spacing
        mirrored: control.mirrored
        display: control.display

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
        effectiveControlType: control.enabled && (control.down || control.hovered || (control.menu?.visible ?? false)) ? SVS.CT_Accent : SVS.CT_Normal
        checked: false

        implicitWidth: 24
        implicitHeight: 24
        color: !control.enabled ? "transparent" :
               control.down && control.enabled ? Theme.controlPressedColorChange.apply(Theme.menuItemHoveredColor) :
               effectiveControlType !== SVS.CT_Normal ? Theme.controlHoveredColorChange.apply(Theme.menuItemHoveredColor) :
               "transparent"
        radius: 4
    }
}
