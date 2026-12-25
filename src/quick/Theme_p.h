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

#ifndef SVSCRAFT_THEME_P_H
#define SVSCRAFT_THEME_P_H

#include <SVSCraftQuick/Theme.h>

#include <QColor>
#include <QVariant>

#include <SVSCraftGui/ColorChange.h>
#include <SVSCraftQuick/AttachedPropertyPropagatorProperties.h>

class QQmlEngine;
class QJSEngine;

namespace SVS {

    class ThemePrivate : public AttachedPropertyPropagatorProperties {
    public:
        struct DefaultTag {};
        static Theme defaultTheme;

        inline explicit ThemePrivate(Theme *theme)
            : AttachedPropertyPropagatorProperties(theme, defaultTheme.properties()) {
        }

        inline ThemePrivate(Theme *theme, DefaultTag) : AttachedPropertyPropagatorProperties(theme, nullptr, {
            {"font", {}},
            {"accentColor", QVariant::fromValue(QColor(0x5566ff))},
            {"successColor", QVariant::fromValue(QColor(0x5566ff))},
            {"infoColor", QVariant::fromValue(QColor(0x5566ff))},
            {"warningColor", QVariant::fromValue(QColor(0xcb8743))},
            {"errorColor", QVariant::fromValue(QColor(0xcc4455))},
            {"linkColor", QVariant::fromValue(QColor(0x5566ff))},
            {"highlightColor", QVariant::fromValue(QColor(0xb28300))},

            {"backgroundPrimaryColor", QVariant::fromValue(QColor(0x212124))},
            {"backgroundSecondaryColor", QVariant::fromValue(QColor(0x232427))},
            {"backgroundTertiaryColor", QVariant::fromValue(QColor(0x252629))},
            {"backgroundQuaternaryColor", QVariant::fromValue(QColor(0x313235))},
            {"popupBackgroundColor", QVariant::fromValue(QColor(0x333437))},
            {"tooltipBackgroundColor", QVariant::fromValue(QColor(0x313235))},
            {"modalOverlayColor", QVariant::fromValue(QColor::fromRgba(0x80101113))},
            {"modelessOverlayColor", QVariant::fromValue(QColor::fromRgba(0x1f101113))},

            {"controlBorderColor", QVariant::fromValue(QColor(0x4a4b4c))},
            {"containerBorderColor", QVariant::fromValue(QColor(0x4a4b4c))},
            {"separatorColor", QVariant::fromValue(QColor(0x4a4b4c))},
            {"focusBorderColor", QVariant::fromValue(QColor(0x5566ff))},
            {"navigationColor", QVariant::fromValue(QColor(0xffffff))},
            {"flatButtonHighContrastBorderColor", QVariant::fromValue(QColor(Qt::transparent))},
            {"splitterColor", QVariant::fromValue(QColor(0x121315))},
            {"pressedSplitterColor", QVariant::fromValue(QColor(0x5566ff))},
            {"paneSeparatorColor", QVariant::fromValue(QColor(0x343538))},
            {"shadowColor", QVariant::fromValue(QColor(0x101113))},

            {"foregroundPrimaryColor", QVariant::fromValue(QColor(0xdadada))},
            {"foregroundSecondaryColor", QVariant::fromValue(QColor::fromRgba(0xa0dadada))},
            {"accentForegroundPrimaryColor", QVariant::fromValue(QColor(0xfcfcfc))},
            {"accentForegroundSecondaryColor", QVariant::fromValue(QColor::fromRgba(0xa0fcfcfc))},
            {"warningForegroundPrimaryColor", QVariant::fromValue(QColor(0xfcfcfc))},
            {"warningForegroundSecondaryColor", QVariant::fromValue(QColor::fromRgba(0xa0fcfcfc))},
            {"errorForegroundPrimaryColor", QVariant::fromValue(QColor(0xfcfcfc))},
            {"errorForegroundSecondaryColor", QVariant::fromValue(QColor::fromRgba(0xa0fcfcfc))},

            {"buttonColor", QVariant::fromValue(QColor(0x333437))},
            {"textFieldColor", QVariant::fromValue(QColor(0x27282b))},
            {"textSelectionColor", QVariant::fromValue(QColor(0x5566ff))},
            {"menuItemHoveredColor", QVariant::fromValue(QColor(0x5566ff))},
            {"tabBarColor", QVariant::fromValue(QColor(0x333437))},
            {"trackColor", QVariant::fromValue(QColor(0x333437))},
            {"sliderThumbColor", QVariant::fromValue(QColor(0xdadada))},
            {"scrollBarColor", QVariant::fromValue(QColor::fromRgba(0x7f7f7f7f))},
            {"closeButtonHoveredColor", QVariant::fromValue(QColor(0xe81123))},
            {"closeButtonPressedColor", QVariant::fromValue(QColor(0x9e1e2a))},

            {"controlDisabledColorChange", QVariant::fromValue(ColorChange{TopBlendColorFilter{QColor::fromRgba(0x33000000)}})},
            {"foregroundDisabledColorChange", QVariant::fromValue(ColorChange{AlphaColorFilter{0.5}})},
            {"controlHoveredColorChange", QVariant::fromValue(ColorChange{TopBlendColorFilter{QColor::fromRgba(0x1affffff)}})},
            {"foregroundHoveredColorChange", QVariant::fromValue(ColorChange{})},
            {"controlPressedColorChange", QVariant::fromValue(ColorChange{})},
            {"foregroundPressedColorChange", QVariant::fromValue(ColorChange{AlphaColorFilter{0.8}})},
            {"controlCheckedColorChange", QVariant::fromValue(ColorChange{TopBlendColorFilter{QColor::fromRgba(0x1affffff)}})},
            {"systemButtonHoveredColorChange", QVariant::fromValue(ColorChange{AlphaColorFilter{0.2}})},
            {"systemButtonPressedColorChange", QVariant::fromValue(ColorChange{AlphaColorFilter{0.1}})},

            {"annotationPopupTitleColorChange", QVariant::fromValue(ColorChange{AlphaColorFilter{0.72}, BottomBlendColorFilter{QColor(0x212124)}})},
            {"annotationPopupContentColorChange", QVariant::fromValue(ColorChange{AlphaColorFilter{0.16}, BottomBlendColorFilter{QColor(0x212124)}})},

            {"dockingPanelHeaderActiveColorChange", QVariant::fromValue(ColorChange{TopBlendColorFilter{QColor::fromRgba(0x265566ff)}})},
            {"dockingDropGuideColor", QVariant::fromValue(QColor::fromRgba(0x29dadada))},
            {"dockingDropGuideHighlightedColor", QVariant::fromValue(QColor::fromRgba(0x405566ff))},

            {"colorAnimationDuration", 250},
            {"visualEffectAnimationDuration", 250},
            {"toolTipDelay", 1000},
            {"toolTipTimeout", -1},
            {"doubleClickResetEnabled", true},
            {"splitterHandleSize", 1}
        }) {
        }

    };
}


#endif // SVSCRAFT_THEME_P_H
