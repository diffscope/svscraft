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

#ifndef SVSCRAFT_DESCRIPTIVETEXT_P_P_H
#define SVSCRAFT_DESCRIPTIVETEXT_P_P_H

#include <SVSCraftQuick/private/DescriptiveText_p.h>

#include <QPointer>

#include <SVSCraftQuick/StatusTextContext.h>
#include <SVSCraftQuick/Theme.h>

class QQuickToolTipAttached;

namespace SVS {
    class DescriptiveTextAttachedType : public QObject {
        Q_OBJECT
        QML_NAMED_ELEMENT(DescriptiveText)
        QML_ATTACHED(DescriptiveText)
    public:
        static DescriptiveText *qmlAttachedProperties(QObject *object);
    };

    class DescriptiveTextPrivate {
        Q_DECLARE_PUBLIC(DescriptiveText)
    public:
        DescriptiveText *q_ptr{};
        QQuickItem *item{};
        bool activated = false;
        bool bindAccessibleDescription = false;
        bool toolTipOwned = false;
        bool accessibleOwned = false;
        QString savedAccessibleDescription;
        QString toolTip;
        QString statusTip;
        QString contextHelpTip;

        QPointer<StatusTextContext> statusContext;
        QPointer<StatusTextContext> contextHelpContext;
        QPointer<QQuickToolTipAttached> toolTipAttached;
        QPointer<Theme> themeAttached;

        void ensureStatusContexts();
        void updateToolTip();
        void updateAccessibleDescription();
    };
}

#endif // SVSCRAFT_DESCRIPTIVETEXT_P_P_H
