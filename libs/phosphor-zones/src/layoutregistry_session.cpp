// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later
//
// The session layer of LayoutRegistry: the layout switches that apply until
// the process ends and are never saved. See the "Session-only layout
// switches" section of LayoutRegistry.h for the contract. The write routing
// (writeAssignment / eraseAssignment) is the one place that chooses between
// this layer and the rule store, so the assignment mutators stay unaware of
// the setting.

#include <PhosphorZones/LayoutRegistry.h>

#include "layoutregistry_rulehelpers_p.h"
#include "zoneslogging.h"

namespace PhosphorZones {

using namespace RuleHelpers;

namespace {

/// True when a session entry stored at @p key applies to the context
/// (@p screenId, @p virtualDesktop, @p activity). Desktop 0 and an empty
/// activity mean "any", as they do for a context rule.
bool keyCovers(const CombinedAssignmentKey& key, const QString& screenId, int virtualDesktop, const QString& activity)
{
    return key.screenId == screenId && (key.virtualDesktop == 0 || key.virtualDesktop == virtualDesktop)
        && (key.activity.isEmpty() || key.activity == activity);
}

} // namespace

void LayoutRegistry::setSessionOnlyLayoutSwitchProvider(std::function<bool()> provider)
{
    m_sessionOnlyLayoutSwitchProvider = std::move(provider);
}

bool LayoutRegistry::hasSessionAssignment(const QString& screenId, int virtualDesktop, const QString& activity) const
{
    return m_sessionAssignments.contains(CombinedAssignmentKey{screenId, virtualDesktop, activity});
}

bool LayoutRegistry::sessionLayoutSwitchActive() const
{
    return m_layoutSwitchDepth > 0 && m_sessionOnlyLayoutSwitchProvider && m_sessionOnlyLayoutSwitchProvider();
}

AssignmentEntry LayoutRegistry::seedEntryForWrite(const QString& screenId, int virtualDesktop,
                                                  const QString& activity) const
{
    if (sessionLayoutSwitchActive()) {
        const auto it = m_sessionAssignments.constFind(CombinedAssignmentKey{screenId, virtualDesktop, activity});
        if (it != m_sessionAssignments.constEnd()) {
            return it.value();
        }
    }
    // A wider cascade entry must not bleed its fields into a new narrower
    // entry, so only the rule that pins exactly this tuple seeds it. A session
    // write starts from it too: the session entry then carries the fields
    // that a saved write would have kept.
    if (const PhosphorRules::Rule* existing = findExactContextRule(screenId, virtualDesktop, activity)) {
        return entryFromRuleMatchActions(*existing);
    }
    return {};
}

bool LayoutRegistry::writeAssignment(const QString& screenId, int virtualDesktop, const QString& activity,
                                     const AssignmentEntry& entry)
{
    if (!sessionLayoutSwitchActive()) {
        return upsertAssignmentRule(screenId, virtualDesktop, activity, entry);
    }
    m_sessionAssignments.insert(CombinedAssignmentKey{screenId, virtualDesktop, activity}, entry);
    qCDebug(lcZonesLib) << "Session layout switch: screen=" << screenId << "desktop=" << virtualDesktop
                        << "activity=" << activity << "id=" << entry.activeLayoutId();
    return true;
}

bool LayoutRegistry::eraseAssignment(const QString& screenId, int virtualDesktop, const QString& activity)
{
    if (!sessionLayoutSwitchActive()) {
        return removeAssignmentRule(screenId, virtualDesktop, activity);
    }
    // A session switch never changes a saved assignment, so it removes only
    // its own entry. A saved rule of this tuple stays, and the session entry
    // of the wider tuple that the caller writes next hides it.
    return m_sessionAssignments.remove(CombinedAssignmentKey{screenId, virtualDesktop, activity}) > 0;
}

const AssignmentEntry* LayoutRegistry::sessionAssignmentFor(const QString& screenId, int virtualDesktop,
                                                            const QString& activity) const
{
    if (m_sessionAssignments.isEmpty()) {
        return nullptr;
    }
    // Most specific first. A key that pins a dimension the context leaves
    // open (desktop 0 or an empty activity) does not apply to it.
    const CombinedAssignmentKey candidates[] = {
        {screenId, virtualDesktop, activity},
        {screenId, virtualDesktop, QString()},
        {screenId, 0, activity},
        {screenId, 0, QString()},
    };
    for (const CombinedAssignmentKey& key : candidates) {
        if ((key.virtualDesktop != 0 && virtualDesktop == 0) || (!key.activity.isEmpty() && activity.isEmpty())) {
            continue;
        }
        const auto it = m_sessionAssignments.constFind(key);
        if (it != m_sessionAssignments.constEnd()) {
            return &it.value();
        }
    }
    return nullptr;
}

std::optional<AssignmentEntry> LayoutRegistry::applySessionAssignment(const QString& screenId, int virtualDesktop,
                                                                      const QString& activity, const ScreenShape& shape,
                                                                      std::optional<AssignmentEntry> rules) const
{
    const AssignmentEntry* session = sessionAssignmentFor(screenId, virtualDesktop, activity);
    if (!session) {
        return rules;
    }
    // The same merge as a saved rule at the top priority: the mode slot
    // always, and each layout slot that the entry fills. A rule leaves a slot
    // empty by having no action for it, so an empty field here leaves the
    // slot to the rules too.
    AssignmentEntry entry =
        rules ? *rules : resolveDefaultAssignmentEntryForContext(screenId, virtualDesktop, activity, shape);
    entry.mode = session->mode;
    if (!session->snappingLayout.isEmpty()) {
        entry.snappingLayout = session->snappingLayout;
    }
    if (!session->tilingAlgorithm.isEmpty()) {
        entry.tilingAlgorithm = session->tilingAlgorithm;
    }
    if (!session->scrollingTemplateLayout.isEmpty()) {
        entry.scrollingTemplateLayout = session->scrollingTemplateLayout;
    }
    return entry;
}

void LayoutRegistry::dropSessionAssignmentsCovering(const QString& screenId, int virtualDesktop,
                                                    const QString& activity)
{
    for (auto it = m_sessionAssignments.begin(); it != m_sessionAssignments.end();) {
        if (keyCovers(it.key(), screenId, virtualDesktop, activity)) {
            qCDebug(lcZonesLib) << "Saved assignment replaces the session switch of screen=" << it.key().screenId
                                << "desktop=" << it.key().virtualDesktop << "activity=" << it.key().activity;
            it = m_sessionAssignments.erase(it);
        } else {
            ++it;
        }
    }
}

QSet<QPair<QString, int>> LayoutRegistry::dropSessionAssignmentsNaming(const QString& layoutId)
{
    // Dropped, not rewritten to the reserved no-layout word as the saved
    // rules are: without its session entry the context goes back to its
    // saved assignment, which is a choice the user made.
    QSet<QPair<QString, int>> affected;
    for (auto it = m_sessionAssignments.begin(); it != m_sessionAssignments.end();) {
        if (it.value().snappingLayout == layoutId || it.value().scrollingTemplateLayout == layoutId) {
            affected.insert(qMakePair(it.key().screenId, it.key().virtualDesktop));
            it = m_sessionAssignments.erase(it);
        } else {
            ++it;
        }
    }
    return affected;
}

QSet<QPair<QString, int>>
LayoutRegistry::flipSessionAssignmentModes(AssignmentEntry::Mode target,
                                           const std::function<bool(const AssignmentEntry&)>& shouldFlip)
{
    QSet<QPair<QString, int>> affected;
    for (auto it = m_sessionAssignments.begin(); it != m_sessionAssignments.end(); ++it) {
        if (shouldFlip(it.value())) {
            it.value().mode = target;
            affected.insert(qMakePair(it.key().screenId, it.key().virtualDesktop));
        }
    }
    return affected;
}

} // namespace PhosphorZones
