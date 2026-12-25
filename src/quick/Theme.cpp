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

#include "Theme.h"
#include "Theme_p.h"

#include <QFont>
#include <QQmlComponent>
#include <QQmlEngine>

#include <SVSCraftQml/private/SVSQmlNamespace_p.h>

#define IMPLEMENTATION(property, getFunc, setFunc, resetFunc) SVS_ATTACHED_PROPERTY_PROPAGATOR_IMPLEMENTATION(Theme, property, getFunc, setFunc, resetFunc)

namespace SVS {

    static const char themeHelperPropertyName[] = "_svscraft_ThemeHelper";

    static void initializeThemeHelper(QQmlEngine *engine) {
        QQmlComponent component(engine, "SVSCraft.UIComponents.impl", "ThemeHelper");
        if (component.isError()) {
            qFatal() << component.errorString();
        }
        auto helper = component.create();
        if (!helper) {
            qFatal() << component.errorString();
        }
        helper->setParent(engine);
        engine->setProperty(themeHelperPropertyName, QVariant::fromValue(helper));
    }

    static QObject *getHelper(QQmlEngine *engine) {
        if (!engine)
            return nullptr;
        if (!engine->property(themeHelperPropertyName).value<QObject *>())
            initializeThemeHelper(engine);
        return engine->property(themeHelperPropertyName).value<QObject *>();
    }

    Theme *Theme::qmlAttachedProperties(QObject *object) {
        return new Theme(object);
    }
    QJSValue Theme::controlColor() const {
        auto helper = getHelper(qmlEngine(parent()));
        QVariant ret;
        QMetaObject::invokeMethod(helper, "controlColor", qReturnArg(ret), QVariant::fromValue(this));
        return ret.value<QJSValue>();
    }
    QJSValue Theme::backgroundColor() const {
        auto helper = getHelper(qmlEngine(parent()));
        QVariant ret;
        QMetaObject::invokeMethod(helper, "backgroundColor", qReturnArg(ret), QVariant::fromValue(this));
        return ret.value<QJSValue>();
    }
    QJSValue Theme::foregroundColor() const {
        auto helper = getHelper(qmlEngine(parent()));
        QVariant ret;
        QMetaObject::invokeMethod(helper, "foregroundColor", qReturnArg(ret), QVariant::fromValue(this));
        return ret.value<QJSValue>();
    }
    QJSValue Theme::dividerStrokeColor() const {
        auto helper = getHelper(qmlEngine(parent()));
        QVariant ret;
        QMetaObject::invokeMethod(helper, "dividerStrokeColor", qReturnArg(ret), QVariant::fromValue(this));
        return ret.value<QJSValue>();
    }

    AttachedPropertyPropagatorProperties *Theme::properties() const {
        return d.data();
    }
    void Theme::propertyValueChanged(const QString &property) {
        if (property == QLatin1String("buttonColor") ||
            property == QLatin1String("accentColor") ||
            property == QLatin1String("warningColor") ||
            property == QLatin1String("errorColor")) {
            Q_EMIT controlColorChanged();
        } else if (property == QLatin1String("backgroundPrimaryColor") ||
                   property == QLatin1String("backgroundSecondaryColor") ||
                   property == QLatin1String("backgroundTertiaryColor") ||
                   property == QLatin1String("backgroundQuaternaryColor")) {
            Q_EMIT backgroundColorChanged();
        } else if (property == QLatin1String("foregroundPrimaryColor") ||
                   property == QLatin1String("foregroundSecondaryColor") ||
                   property == QLatin1String("accentForegroundPrimaryColor") ||
                   property == QLatin1String("accentForegroundSecondaryColor") ||
                   property == QLatin1String("warningForegroundPrimaryColor") ||
                   property == QLatin1String("warningForegroundSecondaryColor") ||
                   property == QLatin1String("errorForegroundPrimaryColor") ||
                   property == QLatin1String("errorForegroundSecondaryColor")) {
            Q_EMIT foregroundColorChanged();
        } else if (property == QLatin1String("splitterColor") ||
                   property == QLatin1String("containerBorderColor") ||
                   property == QLatin1String("paneSeparatorColor")) {
            Q_EMIT dividerStrokeColorChanged();
        }
    }
    Theme::Theme(QObject *parent) : AttachedPropertyPropagator(parent), d(new ThemePrivate(this)) {
        initialize();
    }
    Theme::Theme(QPrivateSignal) : d(new ThemePrivate(this, ThemePrivate::DefaultTag{})) {
        initialize();
    }
    Theme::~Theme() = default;
    Theme *Theme::get(QObject *item) {
        return qobject_cast<Theme *>(qmlAttachedPropertiesObject<Theme>(item));
    }
    Theme ThemePrivate::defaultTheme = Theme(Theme::QPrivateSignal{});
    Theme *Theme::defaultTheme() {
        return &ThemePrivate::defaultTheme;
    }

    IMPLEMENTATION(font, font, setFont, resetFont)

    IMPLEMENTATION(accentColor, accentColor, setAccentColor, resetAccentColor)
    IMPLEMENTATION(successColor, successColor, setSuccessColor, resetSuccessColor)
    IMPLEMENTATION(infoColor, infoColor, setInfoColor, resetInfoColor)
    IMPLEMENTATION(warningColor, warningColor, setWarningColor, resetWarningColor)
    IMPLEMENTATION(errorColor, errorColor, setErrorColor, resetErrorColor)
    IMPLEMENTATION(linkColor, linkColor, setLinkColor, resetLinkColor)
    IMPLEMENTATION(highlightColor, highlightColor, setHighlightColor, resetHighlightColor)

    IMPLEMENTATION(backgroundPrimaryColor, backgroundPrimaryColor, setBackgroundPrimaryColor, resetBackgroundPrimaryColor)
    IMPLEMENTATION(backgroundSecondaryColor, backgroundSecondaryColor, setBackgroundSecondaryColor, resetBackgroundSecondaryColor)
    IMPLEMENTATION(backgroundTertiaryColor, backgroundTertiaryColor, setBackgroundTertiaryColor, resetBackgroundTertiaryColor)
    IMPLEMENTATION(backgroundQuaternaryColor, backgroundQuaternaryColor, setBackgroundQuaternaryColor, resetBackgroundQuaternaryColor)
    IMPLEMENTATION(popupBackgroundColor, popupBackgroundColor, setPopupBackgroundColor, resetPopupBackgroundColor)
    IMPLEMENTATION(tooltipBackgroundColor, tooltipBackgroundColor, setTooltipBackgroundColor, resetTooltipBackgroundColor)
    IMPLEMENTATION(modalOverlayColor, modalOverlayColor, setModalOverlayColor, resetModalOverlayColor)
    IMPLEMENTATION(modelessOverlayColor, modelessOverlayColor, setModelessOverlayColor, resetModelessOverlayColor)

    IMPLEMENTATION(controlBorderColor, controlBorderColor, setControlBorderColor, resetControlBorderColor)
    IMPLEMENTATION(containerBorderColor, containerBorderColor, setContainerBorderColor, resetContainerBorderColor)
    IMPLEMENTATION(separatorColor, separatorColor, setSeparatorColor, resetSeparatorColor)
    IMPLEMENTATION(focusBorderColor, focusBorderColor, setFocusBorderColor, resetFocusBorderColor)
    IMPLEMENTATION(navigationColor, navigationColor, setNavigationColor, resetNavigationColor)
    IMPLEMENTATION(flatButtonHighContrastBorderColor, flatButtonHighContrastBorderColor, setFlatButtonHighContrastBorderColor, resetFlatButtonHighContrastBorderColor)
    IMPLEMENTATION(splitterColor, splitterColor, setSplitterColor, resetSplitterColor)
    IMPLEMENTATION(pressedSplitterColor, pressedSplitterColor, setPressedSplitterColor, resetPressedSplitterColor)
    IMPLEMENTATION(paneSeparatorColor, paneSeparatorColor, setPaneSeparatorColor, resetPaneSeparatorColor)
    IMPLEMENTATION(shadowColor, shadowColor, setShadowColor, resetShadowColor)

    IMPLEMENTATION(foregroundPrimaryColor, foregroundPrimaryColor, setForegroundPrimaryColor, resetForegroundPrimaryColor)
    IMPLEMENTATION(foregroundSecondaryColor, foregroundSecondaryColor, setForegroundSecondaryColor, resetForegroundSecondaryColor)
    IMPLEMENTATION(accentForegroundPrimaryColor, accentForegroundPrimaryColor, setAccentForegroundPrimaryColor, resetAccentForegroundPrimaryColor)
    IMPLEMENTATION(accentForegroundSecondaryColor, accentForegroundSecondaryColor, setAccentForegroundSecondaryColor, resetAccentForegroundSecondaryColor)
    IMPLEMENTATION(warningForegroundPrimaryColor, warningForegroundPrimaryColor, setWarningForegroundPrimaryColor, resetWarningForegroundPrimaryColor)
    IMPLEMENTATION(warningForegroundSecondaryColor, warningForegroundSecondaryColor, setWarningForegroundSecondaryColor, resetWarningForegroundSecondaryColor)
    IMPLEMENTATION(errorForegroundPrimaryColor, errorForegroundPrimaryColor, setErrorForegroundPrimaryColor, resetErrorForegroundPrimaryColor)
    IMPLEMENTATION(errorForegroundSecondaryColor, errorForegroundSecondaryColor, setErrorForegroundSecondaryColor, resetErrorForegroundSecondaryColor)

    IMPLEMENTATION(buttonColor, buttonColor, setButtonColor, resetButtonColor)
    IMPLEMENTATION(textFieldColor, textFieldColor, setTextFieldColor, resetTextFieldColor)
    IMPLEMENTATION(textSelectionColor, textSelectionColor, setTextSelectionColor, resetTextSelectionColor)
    IMPLEMENTATION(menuItemHoveredColor, menuItemHoveredColor, setMenuItemHoveredColor, resetMenuItemHoveredColor)
    IMPLEMENTATION(tabBarColor, tabBarColor, setTabBarColor, resetTabBarColor)
    IMPLEMENTATION(trackColor, trackColor, setTrackColor, resetTrackColor)
    IMPLEMENTATION(sliderThumbColor, sliderThumbColor, setSliderThumbColor, resetSliderThumbColor)
    IMPLEMENTATION(scrollBarColor, scrollBarColor, setScrollBarColor, resetScrollBarColor)
    IMPLEMENTATION(closeButtonHoveredColor, closeButtonHoveredColor, setCloseButtonHoveredColor, resetCloseButtonHoveredColor)
    IMPLEMENTATION(closeButtonPressedColor, closeButtonPressedColor, setCloseButtonPressedColor, resetCloseButtonPressedColor)

    IMPLEMENTATION(controlDisabledColorChange, controlDisabledColorChange, setControlDisabledColorChange, resetControlDisabledColorChange)
    IMPLEMENTATION(foregroundDisabledColorChange, foregroundDisabledColorChange, setForegroundDisabledColorChange, resetForegroundDisabledColorChange)
    IMPLEMENTATION(controlHoveredColorChange, controlHoveredColorChange, setControlHoveredColorChange, resetControlHoveredColorChange)
    IMPLEMENTATION(foregroundHoveredColorChange, foregroundHoveredColorChange, setForegroundHoveredColorChange, resetForegroundHoveredColorChange)
    IMPLEMENTATION(controlPressedColorChange, controlPressedColorChange, setControlPressedColorChange, resetControlPressedColorChange)
    IMPLEMENTATION(foregroundPressedColorChange, foregroundPressedColorChange, setForegroundPressedColorChange, resetForegroundPressedColorChange)
    IMPLEMENTATION(controlCheckedColorChange, controlCheckedColorChange, setControlCheckedColorChange, resetControlCheckedColorChange)
    IMPLEMENTATION(systemButtonHoveredColorChange, systemButtonHoveredColorChange, setSystemButtonHoveredColorChange, resetSystemButtonHoveredColorChange)
    IMPLEMENTATION(systemButtonPressedColorChange, systemButtonPressedColorChange, setSystemButtonPressedColorChange, resetSystemButtonPressedColorChange)

    IMPLEMENTATION(annotationPopupTitleColorChange, annotationPopupTitleColorChange, setAnnotationPopupTitleColorChange, resetAnnotationPopupTitleColorChange)
    IMPLEMENTATION(annotationPopupContentColorChange, annotationPopupContentColorChange, setAnnotationPopupContentColorChange, resetAnnotationPopupContentColorChange)

    IMPLEMENTATION(dockingPanelHeaderActiveColorChange, dockingPanelHeaderActiveColorChange, setDockingPanelHeaderActiveColorChange, resetDockingPanelHeaderActiveColorChange)
    IMPLEMENTATION(dockingDropGuideColor, dockingDropGuideColor, setDockingDropGuideColor, resetDockingDropGuideColor)
    IMPLEMENTATION(dockingDropGuideHighlightedColor, dockingDropGuideHighlightedColor, setDockingDropGuideHighlightedColor, resetDockingDropGuideHighlightedColor)

    IMPLEMENTATION(colorAnimationDuration, colorAnimationDuration, setColorAnimationDuration, resetColorAnimationDuration)
    IMPLEMENTATION(visualEffectAnimationDuration, visualEffectAnimationDuration, setVisualEffectAnimationDuration, resetVisualEffectAnimationDuration)

    IMPLEMENTATION(toolTipDelay, toolTipDelay, setToolTipDelay, resetToolTipDelay)
    IMPLEMENTATION(toolTipTimeout, toolTipTimeout, setToolTipTimeout, resetToolTipTimeout)

    IMPLEMENTATION(doubleClickResetEnabled, doubleClickResetEnabled, setDoubleClickResetEnabled, resetDoubleClickResetEnabled)

    IMPLEMENTATION(splitterHandleSize, splitterHandleSize, setSplitterHandleSize, resetSplitterHandleSize)

}

#include "moc_Theme.cpp"
