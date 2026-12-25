// SPDX-FileCopyrightText: OpenVPI
// SPDX-License-Identifier: LGPL-3.0-or-later

import QtQuick

import SVSCraft.UIComponents

DockingDropIndicatorTemplate {
    id: control
    required property var region
    property bool highlighted: false
    readonly property rect area: region?.rect ?? Qt.rect(0, 0, 0, 0)
    polygon: region?.polygon ?? []
    inset: 2
    color: highlighted ? Theme.dockingDropGuideHighlightedColor : Theme.dockingDropGuideColor
    Accessible.ignored: true
}
