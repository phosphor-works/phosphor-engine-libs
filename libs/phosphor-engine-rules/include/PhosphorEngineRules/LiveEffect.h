// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <PhosphorRules/RuleAction.h>

#include <QList>
#include <QString>

#include <functional>

#include "phosphorenginerules_export.h"

namespace PhosphorEngineRules {

/// True when @p actions carry at least one `Tag::Effect` action that can
/// actually take effect, delegating the event verdict to @p eventIsLive.
///
/// Splits one question in two so each half sits in the layer that can answer
/// it. The action walk is rule semantics and lives here: which actions are
/// appearance actions, which of those are scoped to an animation event, and
/// which param carries it — all read from the descriptor rather than from a
/// list of type ids that would drift the day a fourth event-scoped action is
/// registered. Whether a given event path can be driven per window is animation
/// taxonomy, which the compositor knows, so the caller supplies it.
///
/// An action declaring no `animationEvent` param is not event-scoped at all (a
/// border, an opacity, a layer) and is live without consulting @p eventIsLive.
/// A null @p eventIsLive treats every event-scoped action as live.
///
/// A compositor's window filter uses this to stop force-animating a window past
/// the user's own size and exclusion settings on behalf of a rule that could
/// not have changed anything.
PHOSPHORENGINERULES_EXPORT bool ruleHasLiveEffectAction(const QList<PhosphorRules::RuleAction>& actions,
                                                        const std::function<bool(const QString& event)>& eventIsLive);

} // namespace PhosphorEngineRules
