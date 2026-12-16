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

#include "DescriptiveText_p.h"
#include "DescriptiveText_p_p.h"

#include <QQmlInfo>
#include <QQuickItem>
#include <QQuickWindow>
#include <QtQml/qqml.h>
#if QT_CONFIG(accessibility)
#include <QtQuick/private/qquickaccessibleattached_p.h>
#endif
#include <QtQuickTemplates2/private/qquicktooltip_p.h>

#include <SVSCraftQuick/StatusTextContext.h>
#include <SVSCraftQuick/Theme.h>

namespace SVS {

    DescriptiveText *DescriptiveTextAttachedType::qmlAttachedProperties(QObject *object) {
        QQuickItem *item = qobject_cast<QQuickItem *>(object);
        if (!item) {
            qmlWarning(object) << "DescriptiveText should be attached to an Item";
        }
        return new DescriptiveText(item);
    }

    void DescriptiveTextPrivate::ensureStatusContexts() {
        if (!item || !item->window()) {
            return;
        }
        if (!statusContext) {
            statusContext = StatusTextContext::statusContext(item->window());
        }
        if (!contextHelpContext) {
            contextHelpContext = StatusTextContext::contextHelpContext(item->window());
        }
    }

    void DescriptiveTextPrivate::updateToolTip() {
        if (!item) {
            return;
        }
        const bool shouldShow = activated && !toolTip.isEmpty();
        if (!shouldShow && !toolTipOwned) {
            return;
        }
        if (!toolTipAttached) {
            toolTipAttached = qobject_cast<QQuickToolTipAttached *>(
                qmlAttachedPropertiesObject<QQuickToolTip>(item));
            if (!toolTipAttached) {
                return;
            }
        }
        if (!themeAttached) {
            themeAttached = Theme::get(item);
            if (themeAttached) {
                QObject::connect(themeAttached, &Theme::toolTipDelayChanged, q_ptr, [this] {
                    if (toolTipOwned && toolTipAttached && themeAttached) {
                        toolTipAttached->setDelay(themeAttached->toolTipDelay());
                    }
                });
                QObject::connect(themeAttached, &Theme::toolTipTimeoutChanged, q_ptr, [this] {
                    if (toolTipOwned && toolTipAttached && themeAttached) {
                        toolTipAttached->setTimeout(themeAttached->toolTipTimeout());
                    }
                });
            }
        }
        if (shouldShow) {
            toolTipOwned = true;
            if (themeAttached) {
                toolTipAttached->setDelay(themeAttached->toolTipDelay());
                toolTipAttached->setTimeout(themeAttached->toolTipTimeout());
            }
            toolTipAttached->setText(toolTip);
            toolTipAttached->setVisible(true);
        } else {
            toolTipAttached->setVisible(false);
            toolTipAttached->setText(toolTip);
            if (toolTip.isEmpty()) {
                toolTipOwned = false;
            }
        }
    }

    void DescriptiveTextPrivate::updateAccessibleDescription() {
#if QT_CONFIG(accessibility)
        if (!item) {
            return;
        }
        if (!bindAccessibleDescription) {
            if (accessibleOwned) {
                if (auto *accessible = qobject_cast<QQuickAccessibleAttached *>(
                        qmlAttachedPropertiesObject<QQuickAccessibleAttached>(item, false))) {
                    accessible->setDescription(savedAccessibleDescription);
                }
                savedAccessibleDescription.clear();
                accessibleOwned = false;
            }
            return;
        }
        QString description;
        if (!toolTip.isEmpty() && !statusTip.isEmpty()) {
            description = toolTip + QLatin1Char('\n') + statusTip;
        } else {
            description = !toolTip.isEmpty() ? toolTip : statusTip;
        }
        if (description.isEmpty() && !accessibleOwned) {
            auto *existing = qobject_cast<QQuickAccessibleAttached *>(
                qmlAttachedPropertiesObject<QQuickAccessibleAttached>(item, false));
            if (!existing || existing->description().isEmpty()) {
                return;
            }
        }
        auto *accessible = qobject_cast<QQuickAccessibleAttached *>(
            qmlAttachedPropertiesObject<QQuickAccessibleAttached>(item, true));
        if (!accessible) {
            return;
        }
        if (!accessibleOwned) {
            savedAccessibleDescription = accessible->description();
            accessibleOwned = true;
        }
        accessible->setDescription(description);
#endif
    }

    DescriptiveText::DescriptiveText(QQuickItem *parent) : QObject(parent), d_ptr(new DescriptiveTextPrivate) {
        Q_D(DescriptiveText);
        d->q_ptr = this;
        d->item = parent;

        if (!parent) {
            return;
        }

        connect(parent, &QQuickItem::windowChanged, this, [this](QQuickWindow *window) {
            Q_D(DescriptiveText);
            if (!d->activated) {
                d->statusContext = nullptr;
                d->contextHelpContext = nullptr;
                return;
            }
            StatusTextContext *oldStatusContext = d->statusContext;
            StatusTextContext *oldContextHelpContext = d->contextHelpContext;

            StatusTextContext *newStatusContext = window ? StatusTextContext::statusContext(window) : nullptr;
            StatusTextContext *newContextHelpContext = window ? StatusTextContext::contextHelpContext(window) : nullptr;

            d->statusContext = newStatusContext;
            d->contextHelpContext = newContextHelpContext;

            if (oldStatusContext && oldStatusContext != newStatusContext) {
                oldStatusContext->pop(this);
            }
            if (oldContextHelpContext && oldContextHelpContext != newContextHelpContext) {
                oldContextHelpContext->pop(this);
            }

            if (newStatusContext && !d->statusTip.isEmpty()) {
                newStatusContext->push(this, d->statusTip);
            }
            if (newContextHelpContext && !d->contextHelpTip.isEmpty()) {
                newContextHelpContext->push(this, d->contextHelpTip);
            }
        });
    }

    DescriptiveText::~DescriptiveText() {
        Q_D(DescriptiveText);
        if (d->toolTipOwned && d->toolTipAttached) {
            d->toolTipAttached->setVisible(false);
        }
        if (d->statusContext) {
            d->statusContext->pop(this);
        }
        if (d->contextHelpContext) {
            d->contextHelpContext->pop(this);
        }
    }

    bool DescriptiveText::activated() const {
        Q_D(const DescriptiveText);
        return d->activated;
    }

    void DescriptiveText::setActivated(bool activated) {
        Q_D(DescriptiveText);
        if (d->activated != activated) {
            d->activated = activated;
            if (d->activated) {
                d->ensureStatusContexts();
                if (!d->statusTip.isEmpty() && d->statusContext) {
                    d->statusContext->push(this, d->statusTip);
                }
                if (!d->contextHelpTip.isEmpty() && d->contextHelpContext) {
                    d->contextHelpContext->push(this, d->contextHelpTip);
                }
            } else {
                if (d->statusContext) {
                    d->statusContext->pop(this);
                }
                if (d->contextHelpContext) {
                    d->contextHelpContext->pop(this);
                }
            }
            d->updateToolTip();
            Q_EMIT activatedChanged();
        }
    }

    QString DescriptiveText::toolTip() const {
        Q_D(const DescriptiveText);
        return d->toolTip;
    }

    void DescriptiveText::setToolTip(const QString &toolTip) {
        Q_D(DescriptiveText);
        if (d->toolTip != toolTip) {
            d->toolTip = toolTip;
            d->updateToolTip();
            d->updateAccessibleDescription();
            Q_EMIT toolTipChanged();
        }
    }

    QString DescriptiveText::statusTip() const {
        Q_D(const DescriptiveText);
        return d->statusTip;
    }

    void DescriptiveText::setStatusTip(const QString &statusTip) {
        Q_D(DescriptiveText);
        if (d->statusTip != statusTip) {
            d->statusTip = statusTip;
            if (d->activated && !d->statusTip.isEmpty()) {
                d->ensureStatusContexts();
                if (d->statusContext) {
                    d->statusContext->update(this, d->statusTip);
                }
            }
            d->updateAccessibleDescription();
            Q_EMIT statusTipChanged();
        }
    }

    QString DescriptiveText::contextHelpTip() const {
        Q_D(const DescriptiveText);
        return d->contextHelpTip;
    }

    void DescriptiveText::setContextHelpTip(const QString &contextHelpTip) {
        Q_D(DescriptiveText);
        if (d->contextHelpTip != contextHelpTip) {
            d->contextHelpTip = contextHelpTip;
            if (d->activated && !d->contextHelpTip.isEmpty()) {
                d->ensureStatusContexts();
                if (d->contextHelpContext) {
                    d->contextHelpContext->update(this, d->contextHelpTip);
                }
            }
            Q_EMIT contextHelpTipChanged();
        }
    }

    bool DescriptiveText::bindAccessibleDescription() const {
        Q_D(const DescriptiveText);
        return d->bindAccessibleDescription;
    }

    void DescriptiveText::setBindAccessibleDescription(bool bindAccessibleDescription) {
        Q_D(DescriptiveText);
        if (d->bindAccessibleDescription != bindAccessibleDescription) {
            d->bindAccessibleDescription = bindAccessibleDescription;
            d->updateAccessibleDescription();
            Q_EMIT bindAccessibleDescriptionChanged();
        }
    }

}
