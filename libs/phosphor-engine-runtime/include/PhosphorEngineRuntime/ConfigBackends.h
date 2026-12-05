// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

// Configuration backend factories of the placement daemon.
//
// Each factory materializes a PhosphorConfig::JsonBackend pointed at the
// relevant config file of the app, with the per-screen path resolver attached and
// the current schema version wired for fresh-install stamping.

#include "phosphorengineruntime_export.h"

#include <PhosphorConfig/IBackend.h>
#include <PhosphorConfig/JsonBackend.h>

#include <memory>

namespace PhosphorEngineRuntime {

/// Primary user config (~/.config/phosphor-works/<app>/config.json, where <app>
/// is PhosphorPaths::appDirectoryName()).
PHOSPHORENGINERUNTIME_EXPORT std::unique_ptr<PhosphorConfig::IBackend> createDefaultConfigBackend();

/// Ephemeral window-tracking session state (~/.config/phosphor-works/<app>/session.json).
/// Separate file from config.json to avoid write contention.
PHOSPHORENGINERUNTIME_EXPORT std::unique_ptr<PhosphorConfig::IBackend> createSessionBackend();

} // namespace PhosphorEngineRuntime
