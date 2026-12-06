// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <PhosphorRules/RuleAction.h>

#include <QLatin1StringView>

#include "phosphorenginerules_export.h"

/**
 * @file Registration.h
 * @brief Registers the engine action vocabulary and its evaluator scopes.
 *
 * phosphor-rules ships no vocabulary. The composition root of each process
 * that reads, writes or resolves rules calls these before any rule loads. A
 * process that reads only some domains can register only those: a rule action
 * of a domain that it did not register is kept as it is and written back
 * unchanged, never resolved. A process that writes the rule file, or lists
 * every action to the user, registers all of them.
 *
 * Registering twice is harmless: a descriptor or scope of the same name
 * replaces the earlier one.
 */

namespace PhosphorEngineRules {

/// The names of the evaluator scopes that the registration functions
/// register (see PhosphorRules::EvaluatorScope). A consumer gives its
/// evaluator the terminal types of its scope with
/// `RuleEvaluator::useEvaluatorScope(PhosphorEngineRules::evaluatorScope(Scope::...))`.
namespace Scope {
/// The blanket exclusion: `Exclude` stops every evaluator, so it cancels
/// every co-located action.
inline constexpr QLatin1StringView All{"all"};
/// The engine's per-window placement evaluator: honors `Exclude` and
/// `ExcludePlacement`, resolves the window-domain actions that the compositor
/// does not consume.
inline constexpr QLatin1StringView Placement{"placement"};
/// The windowless context evaluator: honors `Exclude` alone, resolves the
/// context-domain actions.
inline constexpr QLatin1StringView Context{"context"};
/// The compositor's appearance evaluator: honors `Exclude` and
/// `ExcludeAnimations`, resolves the `Tag::Effect` actions.
inline constexpr QLatin1StringView Appearance{"appearance"};
/// The compositor's verdict evaluator: honors `Exclude` alone, resolves the
/// `Tag::EffectVerdict` actions.
inline constexpr QLatin1StringView Verdict{"verdict"};
} // namespace Scope

/// The definition of the evaluator scope @p name (one of @ref Scope). The
/// registration functions register these same definitions. An unknown name
/// gives a scope with no terminal types.
PHOSPHORENGINERULES_EXPORT PhosphorRules::EvaluatorScope evaluatorScope(QLatin1StringView name);

/// The window-domain placement actions that the engine runtime reads (snap to
/// zone, route, float, restore, open-column, keep tab and drop-indicator
/// colors, `ExcludePlacement`), with the `all` and `placement` scopes.
PHOSPHORENGINERULES_EXPORT void registerPlacementActions(PhosphorRules::ActionRegistry& registry);

/// The context-domain actions (engine mode, layout, algorithm, template,
/// disable, lock, assignment, gaps, overlay, OSD, tiling and scrolling params,
/// tab and drop indicators), with the `all` and `context` scopes.
PHOSPHORENGINERULES_EXPORT void registerContextActions(PhosphorRules::ActionRegistry& registry);

/// The window-domain actions that the compositor reads (animation, decoration,
/// opacity, layer, border, tint, `ExcludeAnimations`, `ExcludeDecorations`,
/// and the verdicts open fullscreen, scroll factor and keep placement), with
/// the `all`, `appearance` and `verdict` scopes.
PHOSPHORENGINERULES_EXPORT void registerAppearanceActions(PhosphorRules::ActionRegistry& registry);

/// All three of the above.
PHOSPHORENGINERULES_EXPORT void registerAllActions(PhosphorRules::ActionRegistry& registry);

} // namespace PhosphorEngineRules
