// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

// The host's config history. The runtime declares the keys of the config file,
// but each host has its own history of earlier shapes of that file. The host
// keeps the migration steps (PhosphorConfig::MigrationStep, run by
// PhosphorConfig::MigrationRunner against ConfigKeys::versionKey()) and tells
// the runtime two things through this registration: the schema version that
// its config files carry now, and the function that brings an older file up
// to that version.
//
// A key at the config root whose name starts with an underscore is the host's
// migration scratch data, except the version key itself. The schema does not
// declare such a key, and Settings::purgeStaleKeys and reset() keep it. The
// host's migration removes it when it is done with it.

#include "phosphorengineruntime_export.h"

namespace PhosphorEngineRuntime {

struct ConfigMigrationHost
{
    /// The schema version of the host's config files now. The settings schema
    /// and the config backends stamp it on each file that they write. A host
    /// with no history keeps 1.
    int schemaVersion = 1;
    /// Brings the host's config files up to schemaVersion. The runtime calls
    /// it before it opens a config file of its own (the owning Settings
    /// constructor). Returns false when the migration failed. Null when the
    /// host has nothing to migrate.
    bool (*ensureConfig)() = nullptr;
};

/// Install the host's config history. Call once at startup, before the first
/// Settings, config backend or cachedSettingsSchema(). The cached schema keeps
/// the version that it was built with, so a host installed after something
/// read the version logs a warning.
PHOSPHORENGINERUNTIME_EXPORT void setConfigMigrationHost(const ConfigMigrationHost& host);
/// The installed history. Version 1 and no migration when the host set none.
PHOSPHORENGINERUNTIME_EXPORT const ConfigMigrationHost& configMigrationHost();
/// The schema version of the installed history.
PHOSPHORENGINERUNTIME_EXPORT int configSchemaVersion();
/// Run the host's migration. True when there is none.
PHOSPHORENGINERUNTIME_EXPORT bool ensureHostConfig();

} // namespace PhosphorEngineRuntime
