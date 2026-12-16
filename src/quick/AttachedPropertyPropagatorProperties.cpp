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

#include "AttachedPropertyPropagatorProperties.h"

#include <atomic>

#include <QMetaProperty>

#include <SVSCraftQuick/AttachedPropertyPropagator.h>

namespace SVS {

    static quint64 nextSnapshotId() {
        static std::atomic<quint64> counter{1};
        return counter.fetch_add(1, std::memory_order_relaxed);
    }

    static bool variantEquals(const QVariant &a, const QVariant &b) {
        auto t = a.metaType();
        if (t != b.metaType()) {
            return false;
        }
        if (!t.isValid()) {
            return true;
        }
        return t.equals(a.data(), b.data());
    }

    AttachedPropertyPropagatorProperties::AttachedPropertyPropagatorProperties(
        AttachedPropertyPropagator *propagator,
        AttachedPropertyPropagatorProperties *defaultProperties,
        const QVariantMap &initialProperties)
        : m_propagator(propagator),
          m_defaultProperties(defaultProperties) {
        if (initialProperties.isEmpty() && defaultProperties) {
            m_m = defaultProperties->m_m;
            m_snapshotId = defaultProperties->m_snapshotId;
        } else {
            m_m = initialProperties;
            m_snapshotId = nextSnapshotId();
        }
        if (!propagator->attachedParent() && defaultProperties) {
            defaultProperties->m_rootPropagators.insert(propagator);
        }
    }

    AttachedPropertyPropagatorProperties::~AttachedPropertyPropagatorProperties() {
        if (m_defaultProperties) {
            m_defaultProperties->m_rootPropagators.remove(m_propagator);
        }
    }

    void AttachedPropertyPropagatorProperties::setValue(const QString &property, const QVariant &value) {
        m_explicitSetProperties.insert(property);
        if (variantEquals(value, m_m.value(property))) {
            return;
        }
        const quint64 oldSnapshotId = m_snapshotId;
        m_m.insert(property, value);
        m_snapshotId = nextSnapshotId();
        propagateAndNotify(property, oldSnapshotId);
    }

    void AttachedPropertyPropagatorProperties::resetValue(const QString &property) {
        if (m_explicitSetProperties.remove(property)) {
            inherit(property);
        }
    }

    void AttachedPropertyPropagatorProperties::propagateAndNotify(const QString &property, quint64 oldSnapshotId) const {
        auto q = m_propagator;
        for (auto child : q->attachedChildren()) {
            child->properties()->inherit(property, oldSnapshotId);
        }
        for (auto child : m_rootPropagators) {
            child->properties()->inherit(property, oldSnapshotId);
        }
        auto i = q->metaObject()->indexOfProperty(property.toUtf8());
        q->metaObject()->property(i).notifySignal().invoke(q);
        q->propertyValueChanged(property);
    }

    void AttachedPropertyPropagatorProperties::inherit(const QString &property, quint64 parentOldSnapshotId) {
        auto q = m_propagator;
        if (m_explicitSetProperties.contains(property)) {
            return;
        }
        auto parent = q->attachedParent() ? q->attachedParent()->properties() : m_defaultProperties;
        if (!parent) {
            return;
        }
        if (m_explicitSetProperties.isEmpty() && parentOldSnapshotId != 0 && m_snapshotId == parentOldSnapshotId) {
            const quint64 myOldSnapshotId = m_snapshotId;
            m_m = parent->m_m;
            m_snapshotId = parent->m_snapshotId;
            propagateAndNotify(property, myOldSnapshotId);
            return;
        }
        if (m_explicitSetProperties.isEmpty() && m_snapshotId == parent->m_snapshotId) {
            return;
        }
        auto v = parent->getValue(property);
        if (variantEquals(v, m_m.value(property))) {
            return;
        }
        m_m.insert(property, v);
        m_snapshotId = nextSnapshotId();
        propagateAndNotify(property);
    }

    void AttachedPropertyPropagatorProperties::inheritAll() {
        auto q = m_propagator;
        auto parent = q->attachedParent() ? q->attachedParent()->properties() : m_defaultProperties;
        if (!parent) {
            return;
        }
        if (m_explicitSetProperties.isEmpty() && m_snapshotId == parent->m_snapshotId) {
            return;
        }
        QStringList propertiesChanged;
        if (m_explicitSetProperties.isEmpty()) {
            for (auto p = parent->m_m.keyValueBegin(); p != parent->m_m.keyValueEnd(); ++p) {
                const auto &[property, parentValue] = *p;
                if (!variantEquals(m_m.value(property), parentValue)) {
                    propertiesChanged.append(property);
                }
            }
            m_m = parent->m_m;
            m_snapshotId = parent->m_snapshotId;
        } else {
            for (auto p = parent->m_m.keyValueBegin(); p != parent->m_m.keyValueEnd(); ++p) {
                const auto &[property, parentValue] = *p;
                if (m_explicitSetProperties.contains(property)) {
                    continue;
                }
                if (!variantEquals(m_m.value(property), parentValue)) {
                    propertiesChanged.append(property);
                    m_m.insert(property, parentValue);
                }
            }
            if (!propertiesChanged.isEmpty()) {
                m_snapshotId = nextSnapshotId();
            }
        }
        for (const auto &property : propertiesChanged) {
            propagateAndNotify(property);
        }
    }

}
