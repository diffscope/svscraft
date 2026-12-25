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

#include "ColorChange.h"

#include <algorithm>

#include <QColor>
#include <QDataStream>

#include <SVSCraftGui/ColorUtils.h>

namespace SVS {

    namespace {

        template <class... Ts>
        struct Overloaded : Ts... {
            using Ts::operator()...;
        };
        template <class... Ts>
        Overloaded(Ts...) -> Overloaded<Ts...>;

        float clampUnit(double value) {
            return static_cast<float>(std::clamp(value, 0.0, 1.0));
        }

        ColorBlender::BlendMode decodeBlendMode(quint8 raw) {
            if (raw <= static_cast<quint8>(ColorBlender::BlendMode::Exclusion)) {
                return static_cast<ColorBlender::BlendMode>(raw);
            }
            return ColorBlender::BlendMode::Normal;
        }

    }

    QColor ColorFilter::apply(const QColor &color) const {
        if (!color.isValid()) {
            return color;
        }
        return std::visit(
            Overloaded{
                [&](const AlphaColorFilter &filter) -> QColor {
                    auto c = color;
                    c.setAlphaF(clampUnit(color.alphaF() * filter.factor));
                    return c;
                },
                [&](const SetAlphaColorFilter &filter) -> QColor {
                    auto c = color;
                    c.setAlphaF(clampUnit(filter.alpha));
                    return c;
                },
                [&](const SaturationColorFilter &filter) -> QColor {
                    return QColor::fromHsvF(
                        color.hsvHueF(),
                        clampUnit(color.hsvSaturationF() * filter.factor),
                        color.valueF(),
                        color.alphaF()
                    );
                },
                [&](const ValueColorFilter &filter) -> QColor {
                    return QColor::fromHsvF(
                        color.hsvHueF(),
                        color.hsvSaturationF(),
                        clampUnit(color.valueF() * filter.factor),
                        color.alphaF()
                    );
                },
                [&](const HslSaturationColorFilter &filter) -> QColor {
                    return QColor::fromHslF(
                        color.hslHueF(),
                        clampUnit(color.hslSaturationF() * filter.factor),
                        color.lightnessF(),
                        color.alphaF()
                    );
                },
                [&](const LightnessColorFilter &filter) -> QColor {
                    return QColor::fromHslF(
                        color.hslHueF(),
                        color.hslSaturationF(),
                        clampUnit(color.lightnessF() * filter.factor),
                        color.alphaF()
                    );
                },
                [&](const LighterColorFilter &filter) -> QColor {
                    if (filter.factor <= 0) {
                        return QColor(0, 0, 0, color.alpha());
                    }
                    return color.lighter(filter.factor);
                },
                [&](const OkLabLighterColorFilter &filter) -> QColor {
                    auto oklab = ColorUtils::toOkLab(color);
                    oklab.L = std::clamp(oklab.L * filter.factor, 0.0, 1.0);
                    return ColorUtils::fromOkLab(oklab);
                },
                [&](const OkLabLightnessOffsetColorFilter &filter) -> QColor {
                    auto oklab = ColorUtils::toOkLab(color);
                    oklab.L = std::clamp(oklab.L + filter.delta, 0.0, 1.0);
                    return ColorUtils::fromOkLab(oklab);
                },
                [&](const TopBlendColorFilter &filter) -> QColor {
                    if (!filter.color.isValid()) {
                        return color;
                    }
                    return QColor::fromRgba(ColorBlender::blend(filter.mode, filter.color.rgba(), color.rgba()));
                },
                [&](const BottomBlendColorFilter &filter) -> QColor {
                    if (!filter.color.isValid()) {
                        return color;
                    }
                    return QColor::fromRgba(ColorBlender::blend(filter.mode, color.rgba(), filter.color.rgba()));
                },
                [&](const MixColorFilter &filter) -> QColor {
                    if (!filter.color.isValid()) {
                        return color;
                    }
                    const double r = std::clamp(filter.ratio, 0.0, 1.0);
                    const double inv = 1.0 - r;
                    return QColor::fromRgbF(
                        clampUnit(color.redF() * inv + filter.color.redF() * r),
                        clampUnit(color.greenF() * inv + filter.color.greenF() * r),
                        clampUnit(color.blueF() * inv + filter.color.blueF() * r),
                        clampUnit(color.alphaF() * inv + filter.color.alphaF() * r)
                    );
                },
                [&](const OkLabMixColorFilter &filter) -> QColor {
                    if (!filter.color.isValid()) {
                        return color;
                    }
                    const double r = std::clamp(filter.ratio, 0.0, 1.0);
                    const double inv = 1.0 - r;
                    const auto a = ColorUtils::toOkLab(color);
                    const auto b = ColorUtils::toOkLab(filter.color);
                    return ColorUtils::fromOkLab({
                        std::clamp(a.L * inv + b.L * r, 0.0, 1.0),
                        a.a * inv + b.a * r,
                        a.b * inv + b.b * r,
                        std::clamp(a.alpha * inv + b.alpha * r, 0.0, 1.0),
                    });
                },
            },
            m_data
        );
    }

    QDataStream &operator<<(QDataStream &stream, const ColorFilter &filter) {
        stream << static_cast<quint8>(filter.type());
        std::visit(
            Overloaded{
                [&](const AlphaColorFilter &f) { stream << f.factor; },
                [&](const SetAlphaColorFilter &f) { stream << f.alpha; },
                [&](const SaturationColorFilter &f) { stream << f.factor; },
                [&](const ValueColorFilter &f) { stream << f.factor; },
                [&](const HslSaturationColorFilter &f) { stream << f.factor; },
                [&](const LightnessColorFilter &f) { stream << f.factor; },
                [&](const LighterColorFilter &f) { stream << f.factor; },
                [&](const OkLabLighterColorFilter &f) { stream << f.factor; },
                [&](const OkLabLightnessOffsetColorFilter &f) { stream << f.delta; },
                [&](const TopBlendColorFilter &f) { stream << f.color << static_cast<quint8>(f.mode); },
                [&](const BottomBlendColorFilter &f) { stream << f.color << static_cast<quint8>(f.mode); },
                [&](const MixColorFilter &f) { stream << f.color << f.ratio; },
                [&](const OkLabMixColorFilter &f) { stream << f.color << f.ratio; },
            },
            filter.m_data
        );
        return stream;
    }

    QDataStream &operator>>(QDataStream &stream, ColorFilter &filter) {
        quint8 rawType = 0;
        stream >> rawType;
        switch (static_cast<ColorFilter::Type>(rawType)) {
            case ColorFilter::Type::Alpha: {
                AlphaColorFilter f;
                stream >> f.factor;
                filter.m_data = f;
                break;
            }
            case ColorFilter::Type::SetAlpha: {
                SetAlphaColorFilter f;
                stream >> f.alpha;
                filter.m_data = f;
                break;
            }
            case ColorFilter::Type::Saturation: {
                SaturationColorFilter f;
                stream >> f.factor;
                filter.m_data = f;
                break;
            }
            case ColorFilter::Type::Value: {
                ValueColorFilter f;
                stream >> f.factor;
                filter.m_data = f;
                break;
            }
            case ColorFilter::Type::HslSaturation: {
                HslSaturationColorFilter f;
                stream >> f.factor;
                filter.m_data = f;
                break;
            }
            case ColorFilter::Type::Lightness: {
                LightnessColorFilter f;
                stream >> f.factor;
                filter.m_data = f;
                break;
            }
            case ColorFilter::Type::Lighter: {
                LighterColorFilter f;
                stream >> f.factor;
                filter.m_data = f;
                break;
            }
            case ColorFilter::Type::OkLabLighter: {
                OkLabLighterColorFilter f;
                stream >> f.factor;
                filter.m_data = f;
                break;
            }
            case ColorFilter::Type::OkLabLightnessOffset: {
                OkLabLightnessOffsetColorFilter f;
                stream >> f.delta;
                filter.m_data = f;
                break;
            }
            case ColorFilter::Type::TopBlend: {
                TopBlendColorFilter f;
                quint8 rawMode = 0;
                stream >> f.color >> rawMode;
                f.mode = decodeBlendMode(rawMode);
                filter.m_data = f;
                break;
            }
            case ColorFilter::Type::BottomBlend: {
                BottomBlendColorFilter f;
                quint8 rawMode = 0;
                stream >> f.color >> rawMode;
                f.mode = decodeBlendMode(rawMode);
                filter.m_data = f;
                break;
            }
            case ColorFilter::Type::Mix: {
                MixColorFilter f;
                stream >> f.color >> f.ratio;
                filter.m_data = f;
                break;
            }
            case ColorFilter::Type::OkLabMix: {
                OkLabMixColorFilter f;
                stream >> f.color >> f.ratio;
                filter.m_data = f;
                break;
            }
            default: {
                stream.setStatus(QDataStream::ReadCorruptData);
                filter.m_data = AlphaColorFilter{1.0};
                break;
            }
        }
        return stream;
    }

    ColorChange ColorChange::composed(const ColorChange &next) const {
        ColorChange result = *this;
        result.append(next);
        return result;
    }

    QColor ColorChange::apply(const QColor &color) const {
        if (!color.isValid()) {
            return color;
        }
        auto c = color;
        for (const auto &f : m_filters) {
            c = f.apply(c);
        }
        return c;
    }

    QDataStream &operator<<(QDataStream &stream, const ColorChange &change) {
        return stream << change.m_filters;
    }

    QDataStream &operator>>(QDataStream &stream, ColorChange &change) {
        return stream >> change.m_filters;
    }

}

#include "moc_ColorChange.cpp"
