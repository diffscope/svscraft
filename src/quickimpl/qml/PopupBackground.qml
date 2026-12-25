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

import SVSCraft
import SVSCraft.UIComponents

Item {
    id: backgroundItem
    property T.Popup control: null
    property color color: Theme.backgroundColor(backgroundItem.control?.ThemedItem.backgroundLevel ?? SVS.BL_Primary)
    property color borderColor: Theme.containerBorderColor
    property real borderWidth: 1
    RectangularShadow {
        anchors.fill: backgroundArea
        radius: backgroundArea.radius
        color: Theme.shadowColor
    }
    Rectangle {
        id: backgroundArea
        anchors.fill: parent
        color: backgroundItem.color
        border.color: backgroundItem.borderColor
        border.width: backgroundItem.borderWidth
        radius: 4
    }
}
