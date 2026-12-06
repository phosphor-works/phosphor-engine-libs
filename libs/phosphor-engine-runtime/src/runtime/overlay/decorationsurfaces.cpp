// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#include <PhosphorEngineRuntime/DecorationSurfaces.h>

#include <PhosphorEngine/PlacementDecorationPaths.h>

namespace PhosphorEngineRuntime {

QList<PhosphorSurfaceShaders::DecorationSurface> decorationSurfaces()
{
    QList<PhosphorSurfaceShaders::DecorationSurface> rows;
    for (const QString& path : PhosphorEngine::placementDecorationPaths())
        rows.append({path});
    for (const QString& path : {decorationOsdPath(), decorationPopupSnapAssistPath(), decorationPopupZoneSelectorPath(),
                                decorationPopupLayoutPickerPath(), decorationPopupCheatsheetPath()}) {
        rows.append({path});
    }
    rows.append({PhosphorSurfaceShaders::decorationShellRootPath(), /*baselineIsolated=*/false,
                 /*openSubtree=*/true});
    return rows;
}

void registerDecorationSurfaces()
{
    PhosphorSurfaceShaders::registerDecorationSurfaces(decorationSurfaces());
}

} // namespace PhosphorEngineRuntime
