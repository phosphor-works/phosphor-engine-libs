// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#include <PhosphorEngineRules/Registration.h>

#include <PhosphorEngineRules/ActionTypes.h>
#include <PhosphorEngineRules/Tags.h>
#include <PhosphorRules/RuleAction.h>

#include "descriptors_p.h"

namespace PhosphorEngineRules {

using namespace PhosphorRules;

namespace {

enum class Domain {
    Shared, ///< the blanket exclusion, in every domain
    Placement,
    Context,
    Appearance,
};

/// The domain of a descriptor, read from its data: the context domain, the
/// compositor's tags and exclusions, and the rest of the window domain.
Domain domainOf(const ActionDescriptor& d)
{
    if (d.type == ActionType::Exclude) {
        return Domain::Shared;
    }
    if (d.domain == ActionDomain::Context) {
        return Domain::Context;
    }
    if (d.tags.contains(QString(Tag::Effect)) || d.tags.contains(QString(Tag::EffectVerdict))
        || d.type == ActionType::ExcludeAnimations || d.type == ActionType::ExcludeDecorations) {
        return Domain::Appearance;
    }
    return Domain::Placement;
}

QList<ActionDescriptor> allDescriptors()
{
    QList<ActionDescriptor> out;
    appendEngineDescriptors(out);
    appendAppearanceDescriptors(out);
    appendIndicatorsDescriptors(out);
    return out;
}

/// The scopes of the engine and compositor evaluators. The one definition:
/// the registration functions register them, and evaluatorScope() hands them
/// to the evaluators.
const QList<EvaluatorScope>& scopeTable()
{
    static const QList<EvaluatorScope> table{
        EvaluatorScope{
            .name = QString(Scope::All),
            .terminalTypes = {QString(ActionType::Exclude)},
            .resolvesTerminalActions = true,
        },
        EvaluatorScope{
            .name = QString(Scope::Placement),
            .terminalTypes = {QString(ActionType::Exclude), QString(ActionType::ExcludePlacement)},
            .domain = ActionDomain::Window,
            .excludeTags = {QString(Tag::Effect), QString(Tag::EffectVerdict)},
        },
        EvaluatorScope{
            .name = QString(Scope::Context),
            .terminalTypes = {QString(ActionType::Exclude)},
            .domain = ActionDomain::Context,
        },
        EvaluatorScope{
            .name = QString(Scope::Appearance),
            .terminalTypes = {QString(ActionType::Exclude), QString(ActionType::ExcludeAnimations)},
            .includeTags = {QString(Tag::Effect)},
        },
        EvaluatorScope{
            .name = QString(Scope::Verdict),
            .terminalTypes = {QString(ActionType::Exclude)},
            .includeTags = {QString(Tag::EffectVerdict)},
        },
    };
    return table;
}

void registerDomain(ActionRegistry& registry, Domain domain, std::initializer_list<QLatin1StringView> scopes)
{
    const QList<ActionDescriptor> descriptors = allDescriptors();
    for (const ActionDescriptor& d : descriptors) {
        const Domain of = domainOf(d);
        if (of == domain || of == Domain::Shared) {
            registry.registerAction(d);
        }
    }
    registry.registerEvaluatorScope(evaluatorScope(Scope::All));
    for (const QLatin1StringView name : scopes) {
        registry.registerEvaluatorScope(evaluatorScope(name));
    }
}

} // namespace

PhosphorRules::EvaluatorScope evaluatorScope(QLatin1StringView name)
{
    for (const EvaluatorScope& scope : scopeTable()) {
        if (scope.name == name) {
            return scope;
        }
    }
    return EvaluatorScope{.name = QString(name)};
}

void registerPlacementActions(ActionRegistry& registry)
{
    registerDomain(registry, Domain::Placement, {Scope::Placement});
}

void registerContextActions(ActionRegistry& registry)
{
    registerDomain(registry, Domain::Context, {Scope::Context});
}

void registerAppearanceActions(ActionRegistry& registry)
{
    registerDomain(registry, Domain::Appearance, {Scope::Appearance, Scope::Verdict});
}

void registerAllActions(ActionRegistry& registry)
{
    registerPlacementActions(registry);
    registerContextActions(registry);
    registerAppearanceActions(registry);
}

} // namespace PhosphorEngineRules
