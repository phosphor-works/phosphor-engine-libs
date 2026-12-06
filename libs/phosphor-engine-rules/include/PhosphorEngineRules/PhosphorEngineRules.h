// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

/**
 * @file PhosphorEngineRules.h
 * @brief Umbrella header for phosphor-engine-rules: the rule action
 *        vocabulary of the placement engines and of a compositor that
 *        hosts them.
 *
 *   - ActionTypes, ActionParams, ActionSlots — the wire strings, param keys,
 *     bounds and token sets, and slot ids
 *   - Tags                — the tag strings of the actions
 *   - Registration        — registers the descriptors and the evaluator
 *                           scopes in a PhosphorRules::ActionRegistry
 *   - MatchFields         — the placement match fields (mode, zone, tiling
 *                           state, active layout) and their registration
 *   - ContextRuleBridge   — header-only context-rule helpers (zone
 *                           assignments and per-mode disables as rules)
 *   - ExclusionRules      — slicers for the exclusion actions
 *   - LiveEffect          — whether a rule's appearance actions can take
 *                           effect
 */

#include "ActionParams.h"
#include "ActionSlots.h"
#include "ActionTypes.h"
#include "ContextRuleBridge.h"
#include "ExclusionRules.h"
#include "LiveEffect.h"
#include "MatchFields.h"
#include "Registration.h"
#include "Tags.h"
