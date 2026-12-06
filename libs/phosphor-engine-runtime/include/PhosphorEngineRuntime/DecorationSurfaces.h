// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "phosphorengineruntime_export.h"

#include <PhosphorSurface/DecorationSurfaceRegistry.h>

#include <QList>
#include <QString>

namespace PhosphorEngineRuntime {

/// The OSD surface and the four transient overlays that the engine runtime
/// draws. Accessors, not literals, because the overlays resolve their
/// decoration at these paths and the seed tree (ConfigDefaults::
/// decorationProfileTree) writes overrides at them: a typo in either decorates
/// nothing and says so nowhere.
inline QString decorationOsdPath()
{
    return QStringLiteral("osd");
}
inline QString decorationPopupSnapAssistPath()
{
    return QStringLiteral("popup.snapAssist");
}
inline QString decorationPopupZoneSelectorPath()
{
    return QStringLiteral("popup.zoneSelector");
}
inline QString decorationPopupLayoutPickerPath()
{
    return QStringLiteral("popup.layoutPicker");
}
inline QString decorationPopupCheatsheetPath()
{
    return QStringLiteral("popup.cheatsheet");
}

/// The decoration surfaces of a host of the engine runtime:
///  - the window placement states (PhosphorEngine::placementDecorationPaths),
///    which a compositor resolves and the settings edit,
///  - the OSD and the four popups that the runtime draws,
///  - the `shell` family as an open subtree. The settings store keeps the tree
///    for the desktop shell, which names its own leaves under `shell`, so the
///    store keeps every path there. The library holds the isolation of the
///    family.
/// The zone overlay is not a decoration surface: the overlay shader category
/// draws it as a full-screen canvas, not as a card.
PHOSPHORENGINERUNTIME_EXPORT QList<PhosphorSurfaceShaders::DecorationSurface> decorationSurfaces();

/// Register decorationSurfaces() with the table of this process. Call at the
/// start of main(), before the settings store reads the decoration tree.
PHOSPHORENGINERUNTIME_EXPORT void registerDecorationSurfaces();

} // namespace PhosphorEngineRuntime
