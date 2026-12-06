// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#include <PhosphorEngineRules/LiveEffect.h>

#include <PhosphorEngineRules/ActionParams.h>
#include <PhosphorEngineRules/Tags.h>

namespace PhosphorEngineRules {

bool ruleHasLiveEffectAction(const QList<PhosphorRules::RuleAction>& actions,
                             const std::function<bool(const QString& event)>& eventIsLive)
{
    const PhosphorRules::ActionRegistry& registry = PhosphorRules::ActionRegistry::instance();
    for (const PhosphorRules::RuleAction& action : actions) {
        if (!registry.hasTag(action.type, Tag::Effect)) {
            continue;
        }
        const QString eventKey = registry.paramKeyOfKind(action.type, ParamKind::AnimationEvent);
        if (eventKey.isEmpty() || !eventIsLive) {
            return true;
        }
        if (eventIsLive(action.params.value(eventKey).toString())) {
            return true;
        }
    }
    return false;
}

} // namespace PhosphorEngineRules
