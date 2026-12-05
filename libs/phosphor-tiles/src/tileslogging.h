// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

// Tiles-local logging categories.  Distinct names from the daemon-side
// lcAutotile category so we don't collide at link time — daemon and library
// each own their own log filtering knob (the daemon's own category and
// org.phosphor.tiles).

#include <QLoggingCategory>

namespace PhosphorTiles {

Q_DECLARE_LOGGING_CATEGORY(lcTilesLib)

} // namespace PhosphorTiles
