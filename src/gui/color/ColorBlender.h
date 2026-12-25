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

#ifndef SVSCRAFT_COLORBLENDER_H
#define SVSCRAFT_COLORBLENDER_H

#include <cmath>

#include <QColor>

#include <SVSCraftGui/SVSCraftGuiGlobal.h>

namespace SVS {

    struct ColorBlender {
        enum class BlendMode : quint8 {
            Normal,
            Multiply,
            Screen,
            Overlay,
            Darken,
            Lighten,
            ColorDodge,
            ColorBurn,
            HardLight,
            SoftLight,
            Difference,
            Exclusion,
        };

        struct Normal {
            inline constexpr int operator()(int cb, int cs) const {
                return cs;
            }
        };
        struct Multiply {
            inline constexpr int operator()(int cb, int cs) const {
                return pn(cb * cs);
            }
        };
        struct Screen {
            inline constexpr int operator()(int cb, int cs) const {
                return cb + cs - pn(cb * cs);
            }
        };
        struct Overlay {
            inline constexpr int operator()(int cb, int cs) const {
                if (cb & 0x80) {
                    cb = cb << 1 & ~0x80;
                    return cb + cs - pn(cb * cs);
                } else {
                    return pn((cb << 1) * cs);
                }

            }
        };
        struct Darken {
            inline constexpr int operator()(int cb, int cs) const {
                return qMin(cb, cs);
            }
        };
        struct Lighten {
            inline constexpr int operator()(int cb, int cs) const {
                return qMax(cb, cs);
            }
        };
        struct ColorDodge {
            inline constexpr int operator()(int cb, int cs) const {
                if (cb == 0)
                    return 0;
                if (cs == 0xff)
                    return 0xff;
                return qMin(0xff, static_cast<int>(cb / (255.0f - cs) * 255.0f));
            }
        };
        struct ColorBurn {
            inline constexpr int operator()(int cb, int cs) const {
                if (cs == 0)
                    return 0;
                if (cb == 0xff)
                    return 0xff;
                return 0xff - qMin(0xff, static_cast<int>((255.0f - cb) * 255.0f / cs));
            }
        };
        struct HardLight {
            inline constexpr int operator()(int cb, int cs) const {
                if (cs & 0x80) {
                    cs = cs << 1 & ~0x80;
                    return cb + cs - pn(cb * cs);
                } else {
                    return pn(cb * (cs << 1));
                }
            }
        };
        struct SoftLight {
            inline constexpr int operator()(int cb, int cs) const {
                if (cs & 0x80) {
                    float cbn = cb / 255.0f;
                    int d = static_cast<int>((cbn <= 0.25f ? ((16 * cbn - 12) * cbn + 4) * cbn : std::sqrt(cbn)) * 255.0f);
                    return cb + pn((cs << 1 & ~0x80) * (d - cb));
                } else {
                    return cb - pn(pn((0xff - (cs << 1)) * cb) * (0xff - cb));
                }
            }
        };
        struct Difference {
            inline constexpr int operator()(int cb, int cs) const {
                return qAbs(cb - cs);
            }
        };
        struct Exclusion {
            inline constexpr int operator()(int cb, int cs) const {
                return cb + cs - 2 * pn(cb * cs);
            }
        };


        inline constexpr static QRgb compositePremultiplied(QRgb source, QRgb backdrop) {
            return qRgba(
                qRed(source) + pn(qRed(backdrop) * (0xff - qAlpha(source))),
                qGreen(source) + pn(qGreen(backdrop) * (0xff - qAlpha(source))),
                qBlue(source) + pn(qBlue(backdrop) * (0xff - qAlpha(source))),
                qAlpha(source) + pn(qAlpha(backdrop) * (0xff - qAlpha(source)))
            );
        }

        inline static QRgb composite(QRgb source, QRgb backdrop) {
            return qUnpremultiply(compositePremultiplied(qPremultiply(source), qPremultiply(backdrop)));
        }

        template <typename Blender>
        inline static QRgb blend(QRgb source, QRgb backdrop) {
            Blender b;
            source = qRgba(
                pn((0xff - qAlpha(backdrop)) * qRed(source)) + pn(qAlpha(backdrop) * b(qRed(backdrop), qRed(source))),
                pn((0xff - qAlpha(backdrop)) * qGreen(source)) + pn(qAlpha(backdrop) * b(qGreen(backdrop), qGreen(source))),
                pn((0xff - qAlpha(backdrop)) * qBlue(source)) + pn(qAlpha(backdrop) * b(qBlue(backdrop), qBlue(source))),
                qAlpha(source)
            );
            return composite(source, backdrop);
        }

        inline static QRgb blend(BlendMode mode, QRgb source, QRgb backdrop) {
            switch (mode) {
                case BlendMode::Normal:
                    return blend<Normal>(source, backdrop);
                case BlendMode::Multiply:
                    return blend<Multiply>(source, backdrop);
                case BlendMode::Screen:
                    return blend<Screen>(source, backdrop);
                case BlendMode::Overlay:
                    return blend<Overlay>(source, backdrop);
                case BlendMode::Darken:
                    return blend<Darken>(source, backdrop);
                case BlendMode::Lighten:
                    return blend<Lighten>(source, backdrop);
                case BlendMode::ColorDodge:
                    return blend<ColorDodge>(source, backdrop);
                case BlendMode::ColorBurn:
                    return blend<ColorBurn>(source, backdrop);
                case BlendMode::HardLight:
                    return blend<HardLight>(source, backdrop);
                case BlendMode::SoftLight:
                    return blend<SoftLight>(source, backdrop);
                case BlendMode::Difference:
                    return blend<Difference>(source, backdrop);
                case BlendMode::Exclusion:
                    return blend<Exclusion>(source, backdrop);
            }
            return blend<Normal>(source, backdrop);
        }

    private:
        inline constexpr static int pn(int x) {
            return (x + (x >> 8) + 0x80) >> 8;
        }

    };

}

#endif // SVSCRAFT_COLORBLENDER_H
