// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <PhosphorEngine/DesktopRemap.h>
#include <PhosphorEngineRules/ContextRuleBridge.h>
#include <PhosphorRules/Rule.h>

#include <QList>

#include <functional>
#include <optional>
#include <utility>

namespace PhosphorEngineRuntime {

/// @p rules after KWin's desktop list changed by @p remap, or std::nullopt when
/// no rule changed. The rules of a desktop that moved move with it. The rules
/// of a desktop that is absent after the change keep its number, so they apply
/// again when a desktop has that number (DesktopRemap::settingTarget). Only a
/// removed desktop whose number another desktop holds now loses its context
/// settings, and its window rules are switched off. @p applies picks the rules
/// that the change reaches, as ContextRuleBridge::ContextRemap::applies does.
inline std::optional<QList<PhosphorRules::Rule>>
renumberDesktopRules(const QList<PhosphorRules::Rule>& rules, const PhosphorEngine::DesktopRemap& remap,
                     std::function<bool(const PhosphorRules::Rule&)> applies = {})
{
    return PhosphorEngineRules::ContextRuleBridge::remapContextRules(rules,
                                                                     {[&remap](int desktop) {
                                                                          return remap.settingTarget(desktop);
                                                                      },
                                                                      {},
                                                                      std::move(applies)});
}

} // namespace PhosphorEngineRuntime
