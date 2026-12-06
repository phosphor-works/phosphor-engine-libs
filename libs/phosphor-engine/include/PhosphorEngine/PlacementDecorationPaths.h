// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <QString>
#include <QStringList>

namespace PhosphorEngine {

/// The decoration surface path of a window in each placement state. A
/// compositor picks the path from the state that the placement engines give a
/// window, and resolves the window's decoration (border, corners and surface
/// pack chain) at it. The paths share the `window` parent, so a decoration at
/// `window` styles each state and a decoration at a leaf overrides one state.
///
/// Plain strings, so that a compositor plugin that links only this library can
/// name them. A host registers them with the decoration surface table of
/// phosphor-surface (PhosphorEngineRuntime::decorationSurfaces() does it for a
/// host of the engine runtime).

/// A window that a tiling or scrolling engine places.
inline QString decorationWindowTiledPath()
{
    return QStringLiteral("window.tiled");
}

/// A window that the snapping engine placed in a zone.
inline QString decorationWindowSnappedPath()
{
    return QStringLiteral("window.snapped");
}

/// A window that no engine places.
inline QString decorationWindowFloatingPath()
{
    return QStringLiteral("window.floating");
}

/// The three paths above, in that order.
inline QStringList placementDecorationPaths()
{
    return {decorationWindowTiledPath(), decorationWindowSnappedPath(), decorationWindowFloatingPath()};
}

} // namespace PhosphorEngine
