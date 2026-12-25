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
import QtQuick.Effects
import QtQuick.Controls.impl // NOTE: Qt Quick private API

import SVSCraft
import SVSCraft.UIComponents
import SVSCraft.UIComponents.impl

T.CheckBox {
    id: control

    implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset, implicitContentHeight + topPadding + bottomPadding, implicitIndicatorHeight + topPadding + bottomPadding)

    topPadding: 6
    bottomPadding: 6
    spacing: 6

    font: Theme.font

    DescriptiveText.statusTip: action?.DescriptiveAction.statusTip ?? ""
    DescriptiveText.contextHelpTip: action?.DescriptiveAction.contextHelpTip ?? ""
    DescriptiveText.activated: hovered

    background: Rectangle {
        color: "transparent"
        border.width: control.visualFocus ? 2 : 0
        border.color: Theme.navigationColor
        radius: 2
    }

    indicator: ButtonRectangle {
        id: indicatorRect
        control: control
        flat: false
        visualFocus: false

        implicitWidth: 16
        implicitHeight: 16
        x: control.text ? (control.mirrored ? control.width - width - control.rightPadding : control.leftPadding) : control.leftPadding + (control.availableWidth - width) / 2
        y: control.topPadding + (control.availableHeight - height) / 2
        radius: 2

        ColorImage {
            x: (parent.width - width) / 2
            y: (parent.height - height) / 2
            sourceSize.width: 16
            sourceSize.height: 16
            source: "image://fluent-system-icons/checkmark?size=16"
            opacity: color.a ? 1 : 0
            property color _baseColor: control.checkState === Qt.Checked ? Theme.foregroundColor(SVS.FL_Primary, indicatorRect.effectiveControlType) : "transparent"
            color: !control.enabled ? Theme.foregroundDisabledColorChange.apply(_baseColor) :
                   _baseColor
            Behavior on color {
                ColorAnimation {
                    duration: Theme.colorAnimationDuration
                    easing.type: Easing.OutCubic
                }
            }
        }

        Rectangle {
            width: parent.width / 2
            height: parent.height / 2
            anchors.centerIn: parent
            radius: 1
            property color _baseColor: control.checkState === Qt.PartiallyChecked ? Theme.foregroundColor(SVS.FL_Primary, indicatorRect.effectiveControlType) : "transparent"
            color: !control.enabled ? Theme.foregroundDisabledColorChange.apply(_baseColor) :
                   _baseColor
            Behavior on color {
                ColorAnimation {
                    duration: Theme.colorAnimationDuration
                    easing.type: Easing.OutCubic
                }
            }
        }
    }

    contentItem: Text {
        leftPadding: control.indicator && !control.mirrored ? control.indicator.width + control.spacing : 0
        rightPadding: control.indicator && control.mirrored ? control.indicator.width + control.spacing : 0

        text: control.text
        font: control.font
        readonly property color baseColor: Theme.foregroundColor(control.ThemedItem.foregroundLevel)
        color: !control.enabled ? Theme.foregroundDisabledColorChange.apply(baseColor) : baseColor

        Behavior on color {
            ColorAnimation {
                duration: Theme.colorAnimationDuration
                easing.type: Easing.OutCubic
            }
        }
    }
}
