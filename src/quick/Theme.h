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

#ifndef SVSCRAFT_THEME_H
#define SVSCRAFT_THEME_H

#include <QColor>
#include <QFont>
#include <QJSValue>
#include <qqmlintegration.h>

#include <SVSCraftQuick/AttachedPropertyPropagator.h>

namespace SVS {

    class ColorChange;

    class ThemePrivate;

    class SVSCRAFT_QUICK_EXPORT Theme : public AttachedPropertyPropagator {
        Q_OBJECT
        QML_ELEMENT
        QML_ATTACHED(Theme)
        QML_UNCREATABLE("")

        Q_PROPERTY(QFont font READ font WRITE setFont RESET resetFont NOTIFY fontChanged)

        Q_PROPERTY(QColor accentColor READ accentColor WRITE setAccentColor RESET resetAccentColor NOTIFY accentColorChanged)
        Q_PROPERTY(QColor successColor READ successColor WRITE setSuccessColor RESET resetSuccessColor NOTIFY successColorChanged)
        Q_PROPERTY(QColor infoColor READ infoColor WRITE setInfoColor RESET resetInfoColor NOTIFY infoColorChanged)
        Q_PROPERTY(QColor warningColor READ warningColor WRITE setWarningColor RESET resetWarningColor NOTIFY warningColorChanged)
        Q_PROPERTY(QColor errorColor READ errorColor WRITE setErrorColor RESET resetErrorColor NOTIFY errorColorChanged)
        Q_PROPERTY(QColor linkColor READ linkColor WRITE setLinkColor RESET resetLinkColor NOTIFY linkColorChanged)
        Q_PROPERTY(QColor highlightColor READ highlightColor WRITE setHighlightColor RESET resetHighlightColor NOTIFY highlightColorChanged)

        Q_PROPERTY(QColor backgroundPrimaryColor READ backgroundPrimaryColor WRITE setBackgroundPrimaryColor RESET resetBackgroundPrimaryColor NOTIFY backgroundPrimaryColorChanged)
        Q_PROPERTY(QColor backgroundSecondaryColor READ backgroundSecondaryColor WRITE setBackgroundSecondaryColor RESET resetBackgroundSecondaryColor NOTIFY backgroundSecondaryColorChanged)
        Q_PROPERTY(QColor backgroundTertiaryColor READ backgroundTertiaryColor WRITE setBackgroundTertiaryColor RESET resetBackgroundTertiaryColor NOTIFY backgroundTertiaryColorChanged)
        Q_PROPERTY(QColor backgroundQuaternaryColor READ backgroundQuaternaryColor WRITE setBackgroundQuaternaryColor RESET resetBackgroundQuaternaryColor NOTIFY backgroundQuaternaryColorChanged)
        Q_PROPERTY(QColor popupBackgroundColor READ popupBackgroundColor WRITE setPopupBackgroundColor RESET resetPopupBackgroundColor NOTIFY popupBackgroundColorChanged)
        Q_PROPERTY(QColor tooltipBackgroundColor READ tooltipBackgroundColor WRITE setTooltipBackgroundColor RESET resetTooltipBackgroundColor NOTIFY tooltipBackgroundColorChanged)
        Q_PROPERTY(QColor modalOverlayColor READ modalOverlayColor WRITE setModalOverlayColor RESET resetModalOverlayColor NOTIFY modalOverlayColorChanged)
        Q_PROPERTY(QColor modelessOverlayColor READ modelessOverlayColor WRITE setModelessOverlayColor RESET resetModelessOverlayColor NOTIFY modelessOverlayColorChanged)

        Q_PROPERTY(QColor controlBorderColor READ controlBorderColor WRITE setControlBorderColor RESET resetControlBorderColor NOTIFY controlBorderColorChanged)
        Q_PROPERTY(QColor containerBorderColor READ containerBorderColor WRITE setContainerBorderColor RESET resetContainerBorderColor NOTIFY containerBorderColorChanged)
        Q_PROPERTY(QColor separatorColor READ separatorColor WRITE setSeparatorColor RESET resetSeparatorColor NOTIFY separatorColorChanged)
        Q_PROPERTY(QColor focusBorderColor READ focusBorderColor WRITE setFocusBorderColor RESET resetFocusBorderColor NOTIFY focusBorderColorChanged)
        Q_PROPERTY(QColor navigationColor READ navigationColor WRITE setNavigationColor RESET resetNavigationColor NOTIFY navigationColorChanged)
        Q_PROPERTY(QColor flatButtonHighContrastBorderColor READ flatButtonHighContrastBorderColor WRITE setFlatButtonHighContrastBorderColor RESET resetFlatButtonHighContrastBorderColor NOTIFY flatButtonHighContrastBorderColorChanged)
        Q_PROPERTY(QColor splitterColor READ splitterColor WRITE setSplitterColor RESET resetSplitterColor NOTIFY splitterColorChanged)
        Q_PROPERTY(QColor pressedSplitterColor READ pressedSplitterColor WRITE setPressedSplitterColor RESET resetPressedSplitterColor NOTIFY pressedSplitterColorChanged)
        Q_PROPERTY(QColor paneSeparatorColor READ paneSeparatorColor WRITE setPaneSeparatorColor RESET resetPaneSeparatorColor NOTIFY paneSeparatorColorChanged)
        Q_PROPERTY(QColor shadowColor READ shadowColor WRITE setShadowColor RESET resetShadowColor NOTIFY shadowColorChanged)

        Q_PROPERTY(QColor foregroundPrimaryColor READ foregroundPrimaryColor WRITE setForegroundPrimaryColor RESET resetForegroundPrimaryColor NOTIFY foregroundPrimaryColorChanged)
        Q_PROPERTY(QColor foregroundSecondaryColor READ foregroundSecondaryColor WRITE setForegroundSecondaryColor RESET resetForegroundSecondaryColor NOTIFY foregroundSecondaryColorChanged)
        Q_PROPERTY(QColor accentForegroundPrimaryColor READ accentForegroundPrimaryColor WRITE setAccentForegroundPrimaryColor RESET resetAccentForegroundPrimaryColor NOTIFY accentForegroundPrimaryColorChanged)
        Q_PROPERTY(QColor accentForegroundSecondaryColor READ accentForegroundSecondaryColor WRITE setAccentForegroundSecondaryColor RESET resetAccentForegroundSecondaryColor NOTIFY accentForegroundSecondaryColorChanged)
        Q_PROPERTY(QColor warningForegroundPrimaryColor READ warningForegroundPrimaryColor WRITE setWarningForegroundPrimaryColor RESET resetWarningForegroundPrimaryColor NOTIFY warningForegroundPrimaryColorChanged)
        Q_PROPERTY(QColor warningForegroundSecondaryColor READ warningForegroundSecondaryColor WRITE setWarningForegroundSecondaryColor RESET resetWarningForegroundSecondaryColor NOTIFY warningForegroundSecondaryColorChanged)
        Q_PROPERTY(QColor errorForegroundPrimaryColor READ errorForegroundPrimaryColor WRITE setErrorForegroundPrimaryColor RESET resetErrorForegroundPrimaryColor NOTIFY errorForegroundPrimaryColorChanged)
        Q_PROPERTY(QColor errorForegroundSecondaryColor READ errorForegroundSecondaryColor WRITE setErrorForegroundSecondaryColor RESET resetErrorForegroundSecondaryColor NOTIFY errorForegroundSecondaryColorChanged)

        Q_PROPERTY(QColor buttonColor READ buttonColor WRITE setButtonColor RESET resetButtonColor NOTIFY buttonColorChanged)
        Q_PROPERTY(QColor textFieldColor READ textFieldColor WRITE setTextFieldColor RESET resetTextFieldColor NOTIFY textFieldColorChanged)
        Q_PROPERTY(QColor textSelectionColor READ textSelectionColor WRITE setTextSelectionColor RESET resetTextSelectionColor NOTIFY textSelectionColorChanged)
        Q_PROPERTY(QColor menuItemHoveredColor READ menuItemHoveredColor WRITE setMenuItemHoveredColor RESET resetMenuItemHoveredColor NOTIFY menuItemHoveredColorChanged)
        Q_PROPERTY(QColor tabBarColor READ tabBarColor WRITE setTabBarColor RESET resetTabBarColor NOTIFY tabBarColorChanged)
        Q_PROPERTY(QColor trackColor READ trackColor WRITE setTrackColor RESET resetTrackColor NOTIFY trackColorChanged)
        Q_PROPERTY(QColor sliderThumbColor READ sliderThumbColor WRITE setSliderThumbColor RESET resetSliderThumbColor NOTIFY sliderThumbColorChanged)
        Q_PROPERTY(QColor scrollBarColor READ scrollBarColor WRITE setScrollBarColor RESET resetScrollBarColor NOTIFY scrollBarColorChanged)
        Q_PROPERTY(QColor closeButtonHoveredColor READ closeButtonHoveredColor WRITE setCloseButtonHoveredColor RESET resetCloseButtonHoveredColor NOTIFY closeButtonHoveredColorChanged)
        Q_PROPERTY(QColor closeButtonPressedColor READ closeButtonPressedColor WRITE setCloseButtonPressedColor RESET resetCloseButtonPressedColor NOTIFY closeButtonPressedColorChanged)

        Q_PROPERTY(ColorChange controlDisabledColorChange READ controlDisabledColorChange WRITE setControlDisabledColorChange RESET resetControlDisabledColorChange NOTIFY controlDisabledColorChangeChanged)
        Q_PROPERTY(ColorChange foregroundDisabledColorChange READ foregroundDisabledColorChange WRITE setForegroundDisabledColorChange RESET resetForegroundDisabledColorChange NOTIFY foregroundDisabledColorChangeChanged)
        Q_PROPERTY(ColorChange controlHoveredColorChange READ controlHoveredColorChange WRITE setControlHoveredColorChange RESET resetControlHoveredColorChange NOTIFY controlHoveredColorChangeChanged)
        Q_PROPERTY(ColorChange foregroundHoveredColorChange READ foregroundHoveredColorChange WRITE setForegroundHoveredColorChange RESET resetForegroundHoveredColorChange NOTIFY foregroundHoveredColorChangeChanged)
        Q_PROPERTY(ColorChange controlPressedColorChange READ controlPressedColorChange WRITE setControlPressedColorChange RESET resetControlPressedColorChange NOTIFY controlPressedColorChangeChanged)
        Q_PROPERTY(ColorChange foregroundPressedColorChange READ foregroundPressedColorChange WRITE setForegroundPressedColorChange RESET resetForegroundPressedColorChange NOTIFY foregroundPressedColorChangeChanged)
        Q_PROPERTY(ColorChange controlCheckedColorChange READ controlCheckedColorChange WRITE setControlCheckedColorChange RESET resetControlCheckedColorChange NOTIFY controlCheckedColorChangeChanged)
        Q_PROPERTY(ColorChange systemButtonHoveredColorChange READ systemButtonHoveredColorChange WRITE setSystemButtonHoveredColorChange RESET resetSystemButtonHoveredColorChange NOTIFY systemButtonHoveredColorChangeChanged)
        Q_PROPERTY(ColorChange systemButtonPressedColorChange READ systemButtonPressedColorChange WRITE setSystemButtonPressedColorChange RESET resetSystemButtonPressedColorChange NOTIFY systemButtonPressedColorChangeChanged)

        Q_PROPERTY(ColorChange annotationPopupTitleColorChange READ annotationPopupTitleColorChange WRITE setAnnotationPopupTitleColorChange RESET resetAnnotationPopupTitleColorChange NOTIFY annotationPopupTitleColorChangeChanged)
        Q_PROPERTY(ColorChange annotationPopupContentColorChange READ annotationPopupContentColorChange WRITE setAnnotationPopupContentColorChange RESET resetAnnotationPopupContentColorChange NOTIFY annotationPopupContentColorChangeChanged)

        Q_PROPERTY(ColorChange dockingPanelHeaderActiveColorChange READ dockingPanelHeaderActiveColorChange WRITE setDockingPanelHeaderActiveColorChange RESET resetDockingPanelHeaderActiveColorChange NOTIFY dockingPanelHeaderActiveColorChangeChanged)
        Q_PROPERTY(QColor dockingDropGuideColor READ dockingDropGuideColor WRITE setDockingDropGuideColor RESET resetDockingDropGuideColor NOTIFY dockingDropGuideColorChanged)
        Q_PROPERTY(QColor dockingDropGuideHighlightedColor READ dockingDropGuideHighlightedColor WRITE setDockingDropGuideHighlightedColor RESET resetDockingDropGuideHighlightedColor NOTIFY dockingDropGuideHighlightedColorChanged)

        Q_PROPERTY(int colorAnimationDuration READ colorAnimationDuration WRITE setColorAnimationDuration RESET resetColorAnimationDuration NOTIFY colorAnimationDurationChanged)
        Q_PROPERTY(int visualEffectAnimationDuration READ visualEffectAnimationDuration WRITE setVisualEffectAnimationDuration RESET resetVisualEffectAnimationDuration NOTIFY visualEffectAnimationDurationChanged)

        Q_PROPERTY(int toolTipDelay READ toolTipDelay WRITE setToolTipDelay RESET resetToolTipDelay NOTIFY toolTipDelayChanged)
        Q_PROPERTY(int toolTipTimeout READ toolTipTimeout WRITE setToolTipTimeout RESET resetToolTipTimeout NOTIFY toolTipTimeoutChanged)

        Q_PROPERTY(bool doubleClickResetEnabled READ doubleClickResetEnabled WRITE setDoubleClickResetEnabled RESET resetDoubleClickResetEnabled NOTIFY doubleClickResetEnabledChanged)

        Q_PROPERTY(double splitterHandleSize READ splitterHandleSize WRITE setSplitterHandleSize RESET resetSplitterHandleSize NOTIFY splitterHandleSizeChanged)

        Q_PROPERTY(QJSValue controlColor READ controlColor NOTIFY controlColorChanged)
        Q_PROPERTY(QJSValue backgroundColor READ backgroundColor NOTIFY backgroundColorChanged)
        Q_PROPERTY(QJSValue foregroundColor READ foregroundColor NOTIFY foregroundColorChanged)
        Q_PROPERTY(QJSValue dividerStrokeColor READ dividerStrokeColor NOTIFY dividerStrokeColorChanged)

    public:
        ~Theme() override;

        static Theme *qmlAttachedProperties(QObject *object);
        static Theme *get(QObject *item);
        static Theme *defaultTheme();

        QFont font() const;
        void setFont(const QFont &font);
        void resetFont();

        QColor accentColor() const;
        void setAccentColor(const QColor &accentColor);
        void resetAccentColor();

        QColor successColor() const;
        void setSuccessColor(const QColor &successColor);
        void resetSuccessColor();

        QColor infoColor() const;
        void setInfoColor(const QColor &infoColor);
        void resetInfoColor();

        QColor warningColor() const;
        void setWarningColor(const QColor &warningColor);
        void resetWarningColor();

        QColor errorColor() const;
        void setErrorColor(const QColor &errorColor);
        void resetErrorColor();

        QColor linkColor() const;
        void setLinkColor(const QColor &linkColor);
        void resetLinkColor();

        QColor highlightColor() const;
        void setHighlightColor(const QColor &highlightColor);
        void resetHighlightColor();

        QColor backgroundPrimaryColor() const;
        void setBackgroundPrimaryColor(const QColor &backgroundPrimaryColor);
        void resetBackgroundPrimaryColor();

        QColor backgroundSecondaryColor() const;
        void setBackgroundSecondaryColor(const QColor &backgroundSecondaryColor);
        void resetBackgroundSecondaryColor();

        QColor backgroundTertiaryColor() const;
        void setBackgroundTertiaryColor(const QColor &backgroundTertiaryColor);
        void resetBackgroundTertiaryColor();

        QColor backgroundQuaternaryColor() const;
        void setBackgroundQuaternaryColor(const QColor &backgroundQuaternaryColor);
        void resetBackgroundQuaternaryColor();

        QColor popupBackgroundColor() const;
        void setPopupBackgroundColor(const QColor &popupBackgroundColor);
        void resetPopupBackgroundColor();

        QColor tooltipBackgroundColor() const;
        void setTooltipBackgroundColor(const QColor &tooltipBackgroundColor);
        void resetTooltipBackgroundColor();

        QColor modalOverlayColor() const;
        void setModalOverlayColor(const QColor &modalOverlayColor);
        void resetModalOverlayColor();

        QColor modelessOverlayColor() const;
        void setModelessOverlayColor(const QColor &modelessOverlayColor);
        void resetModelessOverlayColor();

        QColor controlBorderColor() const;
        void setControlBorderColor(const QColor &controlBorderColor);
        void resetControlBorderColor();

        QColor containerBorderColor() const;
        void setContainerBorderColor(const QColor &containerBorderColor);
        void resetContainerBorderColor();

        QColor separatorColor() const;
        void setSeparatorColor(const QColor &separatorColor);
        void resetSeparatorColor();

        QColor focusBorderColor() const;
        void setFocusBorderColor(const QColor &focusBorderColor);
        void resetFocusBorderColor();

        QColor navigationColor() const;
        void setNavigationColor(const QColor &navigationColor);
        void resetNavigationColor();

        QColor flatButtonHighContrastBorderColor() const;
        void setFlatButtonHighContrastBorderColor(const QColor &flatButtonHighContrastBorderColor);
        void resetFlatButtonHighContrastBorderColor();

        QColor splitterColor() const;
        void setSplitterColor(const QColor &splitterColor);
        void resetSplitterColor();

        QColor pressedSplitterColor() const;
        void setPressedSplitterColor(const QColor &pressedSplitterColor);
        void resetPressedSplitterColor();

        QColor paneSeparatorColor() const;
        void setPaneSeparatorColor(const QColor &paneSeparatorColor);
        void resetPaneSeparatorColor();

        QColor shadowColor() const;
        void setShadowColor(const QColor &shadowColor);
        void resetShadowColor();

        QColor foregroundPrimaryColor() const;
        void setForegroundPrimaryColor(const QColor &foregroundPrimaryColor);
        void resetForegroundPrimaryColor();

        QColor foregroundSecondaryColor() const;
        void setForegroundSecondaryColor(const QColor &foregroundSecondaryColor);
        void resetForegroundSecondaryColor();

        QColor accentForegroundPrimaryColor() const;
        void setAccentForegroundPrimaryColor(const QColor &accentForegroundPrimaryColor);
        void resetAccentForegroundPrimaryColor();

        QColor accentForegroundSecondaryColor() const;
        void setAccentForegroundSecondaryColor(const QColor &accentForegroundSecondaryColor);
        void resetAccentForegroundSecondaryColor();

        QColor warningForegroundPrimaryColor() const;
        void setWarningForegroundPrimaryColor(const QColor &warningForegroundPrimaryColor);
        void resetWarningForegroundPrimaryColor();

        QColor warningForegroundSecondaryColor() const;
        void setWarningForegroundSecondaryColor(const QColor &warningForegroundSecondaryColor);
        void resetWarningForegroundSecondaryColor();

        QColor errorForegroundPrimaryColor() const;
        void setErrorForegroundPrimaryColor(const QColor &errorForegroundPrimaryColor);
        void resetErrorForegroundPrimaryColor();

        QColor errorForegroundSecondaryColor() const;
        void setErrorForegroundSecondaryColor(const QColor &errorForegroundSecondaryColor);
        void resetErrorForegroundSecondaryColor();

        QColor buttonColor() const;
        void setButtonColor(const QColor &buttonColor);
        void resetButtonColor();

        QColor textFieldColor() const;
        void setTextFieldColor(const QColor &textFieldColor);
        void resetTextFieldColor();

        QColor textSelectionColor() const;
        void setTextSelectionColor(const QColor &textSelectionColor);
        void resetTextSelectionColor();

        QColor menuItemHoveredColor() const;
        void setMenuItemHoveredColor(const QColor &menuItemHoveredColor);
        void resetMenuItemHoveredColor();

        QColor tabBarColor() const;
        void setTabBarColor(const QColor &tabBarColor);
        void resetTabBarColor();

        QColor trackColor() const;
        void setTrackColor(const QColor &trackColor);
        void resetTrackColor();

        QColor sliderThumbColor() const;
        void setSliderThumbColor(const QColor &sliderThumbColor);
        void resetSliderThumbColor();

        QColor scrollBarColor() const;
        void setScrollBarColor(const QColor &scrollBarColor);
        void resetScrollBarColor();

        QColor closeButtonHoveredColor() const;
        void setCloseButtonHoveredColor(const QColor &closeButtonHoveredColor);
        void resetCloseButtonHoveredColor();

        QColor closeButtonPressedColor() const;
        void setCloseButtonPressedColor(const QColor &closeButtonPressedColor);
        void resetCloseButtonPressedColor();

        ColorChange controlDisabledColorChange() const;
        void setControlDisabledColorChange(const ColorChange &controlDisabledColorChange);
        void resetControlDisabledColorChange();

        ColorChange foregroundDisabledColorChange() const;
        void setForegroundDisabledColorChange(const ColorChange &foregroundDisabledColorChange);
        void resetForegroundDisabledColorChange();

        ColorChange controlHoveredColorChange() const;
        void setControlHoveredColorChange(const ColorChange &controlHoveredColorChange);
        void resetControlHoveredColorChange();

        ColorChange foregroundHoveredColorChange() const;
        void setForegroundHoveredColorChange(const ColorChange &foregroundHoveredColorChange);
        void resetForegroundHoveredColorChange();

        ColorChange controlPressedColorChange() const;
        void setControlPressedColorChange(const ColorChange &controlPressedColorChange);
        void resetControlPressedColorChange();

        ColorChange foregroundPressedColorChange() const;
        void setForegroundPressedColorChange(const ColorChange &foregroundPressedColorChange);
        void resetForegroundPressedColorChange();

        ColorChange controlCheckedColorChange() const;
        void setControlCheckedColorChange(const ColorChange &controlCheckedColorChange);
        void resetControlCheckedColorChange();

        ColorChange systemButtonHoveredColorChange() const;
        void setSystemButtonHoveredColorChange(const ColorChange &systemButtonHoveredColorChange);
        void resetSystemButtonHoveredColorChange();

        ColorChange systemButtonPressedColorChange() const;
        void setSystemButtonPressedColorChange(const ColorChange &systemButtonPressedColorChange);
        void resetSystemButtonPressedColorChange();

        ColorChange annotationPopupTitleColorChange() const;
        void setAnnotationPopupTitleColorChange(const ColorChange &annotationPopupTitleColorChange);
        void resetAnnotationPopupTitleColorChange();

        ColorChange annotationPopupContentColorChange() const;
        void setAnnotationPopupContentColorChange(const ColorChange &annotationPopupContentColorChange);
        void resetAnnotationPopupContentColorChange();

        ColorChange dockingPanelHeaderActiveColorChange() const;
        void setDockingPanelHeaderActiveColorChange(const ColorChange &dockingPanelHeaderActiveColorChange);
        void resetDockingPanelHeaderActiveColorChange();

        QColor dockingDropGuideColor() const;
        void setDockingDropGuideColor(const QColor &dockingDropGuideColor);
        void resetDockingDropGuideColor();

        QColor dockingDropGuideHighlightedColor() const;
        void setDockingDropGuideHighlightedColor(const QColor &dockingDropGuideHighlightedColor);
        void resetDockingDropGuideHighlightedColor();

        int colorAnimationDuration() const;
        void setColorAnimationDuration(int colorAnimationDuration);
        void resetColorAnimationDuration();

        int visualEffectAnimationDuration() const;
        void setVisualEffectAnimationDuration(int visualEffectAnimationDuration);
        void resetVisualEffectAnimationDuration();

        int toolTipDelay() const;
        void setToolTipDelay(int toolTipDelay);
        void resetToolTipDelay();

        int toolTipTimeout() const;
        void setToolTipTimeout(int toolTipTimeout);
        void resetToolTipTimeout();

        bool doubleClickResetEnabled() const;
        void setDoubleClickResetEnabled(bool doubleClickResetEnabled);
        void resetDoubleClickResetEnabled();

        double splitterHandleSize() const;
        void setSplitterHandleSize(double splitterHandleSize);
        void resetSplitterHandleSize();

        QJSValue controlColor() const;
        QJSValue backgroundColor() const;
        QJSValue foregroundColor() const;
        QJSValue dividerStrokeColor() const;

    signals:
        void fontChanged();
        void accentColorChanged();
        void successColorChanged();
        void infoColorChanged();
        void warningColorChanged();
        void errorColorChanged();
        void linkColorChanged();
        void highlightColorChanged();
        void backgroundPrimaryColorChanged();
        void backgroundSecondaryColorChanged();
        void backgroundTertiaryColorChanged();
        void backgroundQuaternaryColorChanged();
        void popupBackgroundColorChanged();
        void tooltipBackgroundColorChanged();
        void modalOverlayColorChanged();
        void modelessOverlayColorChanged();
        void controlBorderColorChanged();
        void containerBorderColorChanged();
        void separatorColorChanged();
        void focusBorderColorChanged();
        void navigationColorChanged();
        void flatButtonHighContrastBorderColorChanged();
        void splitterColorChanged();
        void pressedSplitterColorChanged();
        void paneSeparatorColorChanged();
        void shadowColorChanged();
        void foregroundPrimaryColorChanged();
        void foregroundSecondaryColorChanged();
        void accentForegroundPrimaryColorChanged();
        void accentForegroundSecondaryColorChanged();
        void warningForegroundPrimaryColorChanged();
        void warningForegroundSecondaryColorChanged();
        void errorForegroundPrimaryColorChanged();
        void errorForegroundSecondaryColorChanged();
        void buttonColorChanged();
        void textFieldColorChanged();
        void textSelectionColorChanged();
        void menuItemHoveredColorChanged();
        void tabBarColorChanged();
        void trackColorChanged();
        void sliderThumbColorChanged();
        void scrollBarColorChanged();
        void closeButtonHoveredColorChanged();
        void closeButtonPressedColorChanged();
        void controlDisabledColorChangeChanged();
        void foregroundDisabledColorChangeChanged();
        void controlHoveredColorChangeChanged();
        void foregroundHoveredColorChangeChanged();
        void controlPressedColorChangeChanged();
        void foregroundPressedColorChangeChanged();
        void controlCheckedColorChangeChanged();
        void systemButtonHoveredColorChangeChanged();
        void systemButtonPressedColorChangeChanged();
        void annotationPopupTitleColorChangeChanged();
        void annotationPopupContentColorChangeChanged();
        void dockingPanelHeaderActiveColorChangeChanged();
        void dockingDropGuideColorChanged();
        void dockingDropGuideHighlightedColorChanged();
        void colorAnimationDurationChanged();
        void visualEffectAnimationDurationChanged();
        void toolTipDelayChanged();
        void toolTipTimeoutChanged();
        void doubleClickResetEnabledChanged();
        void splitterHandleSizeChanged();

        void controlColorChanged();
        void backgroundColorChanged();
        void foregroundColorChanged();
        void dividerStrokeColorChanged();

    protected:
        AttachedPropertyPropagatorProperties *properties() const override;
        void propertyValueChanged(const QString &property) override;

    private:
        friend class ThemePrivate;
        explicit Theme(QObject *parent = nullptr);
        explicit Theme(QPrivateSignal);
        QScopedPointer<ThemePrivate> d;

    };

}

#endif // SVSCRAFT_THEME_H
