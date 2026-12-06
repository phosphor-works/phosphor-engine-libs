// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <PhosphorProtocol/ServiceConstants.h>

#include <algorithm>
#include <cmath>

namespace PhosphorEngine::SnapAssist {

/// How big the snap-assist card draws a window thumbnail, in logical pixels,
/// from the zone that the card sits in and the number of candidates that share
/// it. The engine runtime draws the card (SnapAssistContent.qml), and a
/// compositor captures each thumbnail at this size times the output scale. So a
/// burst of candidates sends small buffers, and a lone candidate in a big zone
/// on a HiDPI output is not scaled up.
///
/// The constants are the C++ twin of the card's QML sizing (`cardScaleBase`,
/// `iconSizeRatio` and `minIconSize`). Change both together. A difference costs
/// only sharpness or bytes, never correctness, and the headroom factor absorbs
/// the rounding. They live in this library, not in the D-Bus contract, because
/// only the side that draws the card and the side that captures for it read
/// them, and a compositor links this library.
inline constexpr double CardScaleBase = 0.35;
inline constexpr double IconSizeRatio = 0.6;
/// Kirigami.Units.iconSizes.small.
inline constexpr int MinIconLogicalPx = 16;
inline constexpr double ThumbnailHeadroom = 1.25;

/// The side of the square box, in device pixels, that a compositor captures a
/// snap-assist thumbnail into. At least MinIconLogicalPx, and at most
/// PhosphorProtocol::Service::SnapAssistThumbnailMaxDimension, the largest
/// thumbnail that the daemon accepts.
inline int thumbnailBoxPx(int zoneMinAxisLogicalPx, int candidateCount, double outputScale)
{
    const double cardScale = CardScaleBase / std::max(1.0, std::sqrt(double(std::max(1, candidateCount))));
    const double iconLogical =
        std::max(double(MinIconLogicalPx), double(std::max(0, zoneMinAxisLogicalPx)) * cardScale * IconSizeRatio);
    const double devicePx = iconLogical * std::max(1.0, outputScale) * ThumbnailHeadroom;
    // Clamped as a double, before the conversion: converting a double that is
    // outside int's range (a huge or infinite outputScale) is undefined, so the
    // clamp has to run while the value is still a double.
    const double boxPx = std::clamp(std::ceil(devicePx), double(MinIconLogicalPx),
                                    double(PhosphorProtocol::Service::SnapAssistThumbnailMaxDimension));
    return int(boxPx);
}

} // namespace PhosphorEngine::SnapAssist
