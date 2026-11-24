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

#ifndef SVSCRAFT_DECIBELS_H
#define SVSCRAFT_DECIBELS_H

#include <SVSCraftCore/SVSCraftCoreGlobal.h>

namespace SVS {

    class SVSCRAFT_CORE_EXPORT Decibels {
    public:
        static double decibelsToGain(double decibels, double minusInfinityDb = -96);
        static double gainToDecibels(double gain, double minusInfinityDb = -96);
        static double decibelsToPosition(double decibels, double c = 0, double s = 15);
        static double positionToDecibels(double position, double c = 0, double s = 15);
    };

} // SVS

#endif // SVSCRAFT_DECIBELS_H
