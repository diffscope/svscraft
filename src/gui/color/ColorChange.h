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

#ifndef SVSCRAFT_COLORCHANGE_H
#define SVSCRAFT_COLORCHANGE_H

#include <initializer_list>
#include <utility>
#include <variant>

#include <QColor>
#include <QList>
#include <QMetaObject>

#include <SVSCraftGui/ColorBlender.h>
#include <SVSCraftGui/SVSCraftGuiGlobal.h>

class QDataStream;

namespace SVS {

    struct AlphaColorFilter {
        double factor = 1.0;

        bool operator==(const AlphaColorFilter &) const = default;
    };

    struct SetAlphaColorFilter {
        double alpha = 1.0;

        bool operator==(const SetAlphaColorFilter &) const = default;
    };

    struct SaturationColorFilter {
        double factor = 1.0;

        bool operator==(const SaturationColorFilter &) const = default;
    };

    struct ValueColorFilter {
        double factor = 1.0;

        bool operator==(const ValueColorFilter &) const = default;
    };

    struct HslSaturationColorFilter {
        double factor = 1.0;

        bool operator==(const HslSaturationColorFilter &) const = default;
    };

    struct LightnessColorFilter {
        double factor = 1.0;

        bool operator==(const LightnessColorFilter &) const = default;
    };

    struct LighterColorFilter {
        int factor = 100;

        bool operator==(const LighterColorFilter &) const = default;
    };

    struct OkLabLighterColorFilter {
        double factor = 1.0;

        bool operator==(const OkLabLighterColorFilter &) const = default;
    };

    struct OkLabLightnessOffsetColorFilter {
        double delta = 0.0;

        bool operator==(const OkLabLightnessOffsetColorFilter &) const = default;
    };

    struct TopBlendColorFilter {
        QColor color;
        ColorBlender::BlendMode mode = ColorBlender::BlendMode::Normal;

        bool operator==(const TopBlendColorFilter &) const = default;
    };

    struct BottomBlendColorFilter {
        QColor color;
        ColorBlender::BlendMode mode = ColorBlender::BlendMode::Normal;

        bool operator==(const BottomBlendColorFilter &) const = default;
    };

    struct MixColorFilter {
        QColor color;
        double ratio = 0.0;

        bool operator==(const MixColorFilter &) const = default;
    };

    struct OkLabMixColorFilter {
        QColor color;
        double ratio = 0.0;

        bool operator==(const OkLabMixColorFilter &) const = default;
    };

    class SVSCRAFT_GUI_EXPORT ColorFilter {
    public:
        enum class Type : quint8 {
            Alpha,
            SetAlpha,
            Saturation,
            Value,
            HslSaturation,
            Lightness,
            Lighter,
            OkLabLighter,
            OkLabLightnessOffset,
            TopBlend,
            BottomBlend,
            Mix,
            OkLabMix,
        };

        using Variant = std::variant<
            AlphaColorFilter,
            SetAlphaColorFilter,
            SaturationColorFilter,
            ValueColorFilter,
            HslSaturationColorFilter,
            LightnessColorFilter,
            LighterColorFilter,
            OkLabLighterColorFilter,
            OkLabLightnessOffsetColorFilter,
            TopBlendColorFilter,
            BottomBlendColorFilter,
            MixColorFilter,
            OkLabMixColorFilter>;

        ColorFilter() = default;
        ColorFilter(const AlphaColorFilter &filter) : m_data(filter) {}
        ColorFilter(const SetAlphaColorFilter &filter) : m_data(filter) {}
        ColorFilter(const SaturationColorFilter &filter) : m_data(filter) {}
        ColorFilter(const ValueColorFilter &filter) : m_data(filter) {}
        ColorFilter(const HslSaturationColorFilter &filter) : m_data(filter) {}
        ColorFilter(const LightnessColorFilter &filter) : m_data(filter) {}
        ColorFilter(const LighterColorFilter &filter) : m_data(filter) {}
        ColorFilter(const OkLabLighterColorFilter &filter) : m_data(filter) {}
        ColorFilter(const OkLabLightnessOffsetColorFilter &filter) : m_data(filter) {}
        ColorFilter(const TopBlendColorFilter &filter) : m_data(filter) {}
        ColorFilter(const BottomBlendColorFilter &filter) : m_data(filter) {}
        ColorFilter(const MixColorFilter &filter) : m_data(filter) {}
        ColorFilter(const OkLabMixColorFilter &filter) : m_data(filter) {}
        explicit ColorFilter(const Variant &data) : m_data(data) {}

        Type type() const {
            return static_cast<Type>(m_data.index());
        }

        const Variant &data() const {
            return m_data;
        }

        template <typename T>
        bool holds() const {
            return std::holds_alternative<T>(m_data);
        }

        template <typename T>
        const T *getIf() const {
            return std::get_if<T>(&m_data);
        }

        template <typename Visitor>
        decltype(auto) visit(Visitor &&visitor) const {
            return std::visit(std::forward<Visitor>(visitor), m_data);
        }

        QColor apply(const QColor &color) const;

        bool operator==(const ColorFilter &) const = default;

        SVSCRAFT_GUI_EXPORT friend QDataStream &operator<<(QDataStream &stream, const ColorFilter &filter);
        SVSCRAFT_GUI_EXPORT friend QDataStream &operator>>(QDataStream &stream, ColorFilter &filter);

    private:
        Variant m_data{AlphaColorFilter{1.0}};
    };

    class SVSCRAFT_GUI_EXPORT ColorChange {
        Q_GADGET

    public:
        using value_type = ColorFilter;
        using iterator = QList<ColorFilter>::iterator;
        using const_iterator = QList<ColorFilter>::const_iterator;
        using size_type = qsizetype;

        ColorChange() = default;
        ColorChange(std::initializer_list<ColorFilter> filters) : m_filters(filters) {}
        explicit ColorChange(QList<ColorFilter> filters) : m_filters(std::move(filters)) {}

        const QList<ColorFilter> &filters() const {
            return m_filters;
        }

        bool isEmpty() const {
            return m_filters.isEmpty();
        }

        qsizetype size() const {
            return m_filters.size();
        }

        void clear() {
            m_filters.clear();
        }

        void append(const ColorFilter &filter) {
            m_filters.append(filter);
        }

        void append(const ColorChange &other) {
            m_filters.append(other.m_filters);
        }

        ColorChange composed(const ColorChange &next) const;

        const ColorFilter &at(qsizetype index) const {
            return m_filters.at(index);
        }

        const ColorFilter &operator[](qsizetype index) const {
            return m_filters[index];
        }

        iterator begin() {
            return m_filters.begin();
        }

        iterator end() {
            return m_filters.end();
        }

        const_iterator begin() const {
            return m_filters.cbegin();
        }

        const_iterator end() const {
            return m_filters.cend();
        }

        const_iterator cbegin() const {
            return m_filters.cbegin();
        }

        const_iterator cend() const {
            return m_filters.cend();
        }

        Q_INVOKABLE QColor apply(const QColor &color) const;

        bool operator==(const ColorChange &) const = default;

        SVSCRAFT_GUI_EXPORT friend QDataStream &operator<<(QDataStream &stream, const ColorChange &change);
        SVSCRAFT_GUI_EXPORT friend QDataStream &operator>>(QDataStream &stream, ColorChange &change);

    private:
        QList<ColorFilter> m_filters;
    };

}

#endif // SVSCRAFT_COLORCHANGE_H
