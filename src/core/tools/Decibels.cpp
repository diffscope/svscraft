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

#include "Decibels.h"

#include <algorithm>
#include <cmath>

namespace SVS {

    double Decibels::decibelsToGain(double decibels, double minusInfinityDb) {
        return decibels > minusInfinityDb ? std::pow(10.0, decibels * .05) : .0;
    }

    double Decibels::gainToDecibels(double gain, double minusInfinityDb) {
        return gain > .0 ? std::max(minusInfinityDb, std::log10(gain) * 20.0) : minusInfinityDb;
    }

    double Decibels::decibelsToPosition(double decibels, double c, double s) {
        Q_ASSERT(!(std::isinf(c) && std::isinf(s)));
        if (std::isinf(c))
            return c > 0 ? std::exp(decibels / s) : decibels;
        if (std::isinf(s))
            return decibels;
        const double x = (decibels - c) / s;
        return std::max(x, 0.0) + std::log1p(std::exp(-std::abs(x)));
    }

    double Decibels::positionToDecibels(double position, double c, double s) {
        Q_ASSERT(!(std::isinf(c) && std::isinf(s)));
        if (std::isinf(c))
            return c > 0 ? s * std::log(position) : position;
        if (std::isinf(s))
            return position;
        return c + s * (position + std::log1p(-std::exp(-position)));
    }

} // SVS
