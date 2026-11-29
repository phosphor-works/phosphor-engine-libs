// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <QRect>

namespace PhosphorTiles {

/**
 * @brief The shape a lone tiled window takes on an area wider than it.
 *
 * The host lays out a lone window for every algorithm that does not declare
 * supportsSingleWindow, and fills the work area with it. On an ultrawide
 * screen that window is very wide. With a limit set, the host sizes it to the
 * limit's aspect ratio at the full height of the area, and centers it. On an
 * area as narrow as the limit or narrower, the limit does nothing.
 */
enum class AutotileSingleWindowAspect {
    Fill = 0, ///< the window fills the area
    Widescreen = 1, ///< at most 16:9
    Ultrawide = 2, ///< at most 21:9
};

constexpr int MinSingleWindowAspect = 0;
constexpr int MaxSingleWindowAspect = 2;

/// The width-to-height ratio @p aspect allows, or 0 for Fill.
constexpr qreal singleWindowAspectRatio(AutotileSingleWindowAspect aspect)
{
    switch (aspect) {
    case AutotileSingleWindowAspect::Widescreen:
        return 16.0 / 9.0;
    case AutotileSingleWindowAspect::Ultrawide:
        return 21.0 / 9.0;
    case AutotileSingleWindowAspect::Fill:
        break;
    }
    return 0.0;
}

/// The rect a lone window takes in @p area under @p aspect: @p area itself
/// when the limit is Fill or the area is no wider than the limit, else the
/// widest rect of that ratio at the full height of @p area, centered on it.
inline QRect fitSingleWindow(const QRect& area, AutotileSingleWindowAspect aspect)
{
    const qreal ratio = singleWindowAspectRatio(aspect);
    if (ratio <= 0.0 || area.height() <= 0) {
        return area;
    }
    const int width = static_cast<int>(area.height() * ratio);
    if (width <= 0 || width >= area.width()) {
        return area;
    }
    return QRect(area.x() + (area.width() - width) / 2, area.y(), width, area.height());
}

} // namespace PhosphorTiles
