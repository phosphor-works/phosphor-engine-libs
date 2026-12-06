// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

// The rules of each desktop when KWin's desktop list changes. The rules of a
// desktop that is absent after the change stay in the rule store, so that they
// apply again when the desktop is back. A smaller desktop set at start-up must
// not delete them.

#include <PhosphorEngineRuntime/DesktopRuleRemap.h>

#include <PhosphorEngineRules/ActionTypes.h>
#include <PhosphorEngineRules/ContextRuleBridge.h>
#include <PhosphorEngineRules/Registration.h>
#include <PhosphorRules/MatchExpression.h>
#include <PhosphorRules/RuleAction.h>

#include <QTest>
#include <QUuid>

using PhosphorEngine::DesktopRemap;
using PhosphorRules::Rule;
namespace CRB = PhosphorEngineRules::ContextRuleBridge;

namespace {

const QString Screen = QStringLiteral("DP-1");

QStringList ids(const char* letters)
{
    QStringList out;
    for (const char* c = letters; *c; ++c) {
        out.append(QString(QLatin1Char(*c)));
    }
    return out;
}

/// The disable rule and the mode rule of one desktop.
QList<Rule> desktopRules(int desktop)
{
    return {
        CRB::makeDisableRule(QString(), Screen, desktop, QString(), QStringLiteral("snapping"), CRB::kContextBandBase),
        CRB::makeAssignmentRule(QString(), Screen, desktop, QString(), QStringLiteral("autotile"), QString(),
                                QStringLiteral("bsp"), CRB::kContextBandBase, QString()),
    };
}

/// A window rule that floats every window on @p desktop.
Rule floatOnDesktop(int desktop)
{
    Rule rule;
    rule.id = QUuid::createUuid();
    rule.name = QStringLiteral("Float on a desktop");
    rule.priority = 500;
    rule.match = PhosphorRules::MatchExpression::makeLeaf(PhosphorRules::Field::VirtualDesktop,
                                                          PhosphorRules::Operator::Equals, desktop);
    PhosphorRules::RuleAction action;
    action.type = QString(PhosphorEngineRules::ActionType::Float);
    rule.actions.append(action);
    return rule;
}

} // namespace

class TestDesktopRuleRemap : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase()
    {
        PhosphorEngineRules::registerAllActions(PhosphorRules::ActionRegistry::instance());
    }

    /// A session with one desktop, after a session with four (no desktop id in
    /// common): the rules of desktops 2 and 4 stay as they are.
    void smallerDesktopSetKeepsTheRulesOfAbsentDesktops()
    {
        const QList<Rule> rules = desktopRules(1) + desktopRules(2) + desktopRules(4) + QList<Rule>{floatOnDesktop(4)};
        const auto remapped =
            PhosphorEngineRuntime::renumberDesktopRules(rules, DesktopRemap::fromIds(ids("ABCD"), ids("X")));
        QVERIFY(!remapped);
    }

    /// The last desktop removed: its number is free, so its rules stay, and
    /// its window rule stays on.
    void lastDesktopRemovedKeepsItsRules()
    {
        const QList<Rule> rules = desktopRules(4) + QList<Rule>{floatOnDesktop(4)};
        QVERIFY(!PhosphorEngineRuntime::renumberDesktopRules(rules, DesktopRemap::removal(4, 4)));
    }

    /// A desktop in the middle removed: the next desktop takes its number and
    /// its rules, and the removed desktop's context rules go.
    void middleDesktopRemovedMovesTheRest()
    {
        const QList<Rule> rules = desktopRules(2) + desktopRules(4);
        const auto remapped = PhosphorEngineRuntime::renumberDesktopRules(rules, DesktopRemap::removal(2, 4));
        QVERIFY(remapped);
        QCOMPARE(remapped->size(), 2);
        for (const Rule& rule : *remapped) {
            QVERIFY(CRB::matchIsExactContext(rule.match, Screen, 3, QString()));
        }
    }

    /// Two desktops removed while the daemon was down: the first number is
    /// taken by the next desktop, the third number is free.
    void twoRemovedKeepsTheFreeNumber()
    {
        const QList<Rule> rules = desktopRules(1) + desktopRules(3);
        const auto remapped =
            PhosphorEngineRuntime::renumberDesktopRules(rules, DesktopRemap::fromIds(ids("ABCD"), ids("BD")));
        QVERIFY(remapped);
        QCOMPARE(remapped->size(), 2);
        for (const Rule& rule : *remapped) {
            QVERIFY(CRB::matchIsExactContext(rule.match, Screen, 3, QString()));
        }
    }
};

QTEST_GUILESS_MAIN(TestDesktopRuleRemap)
#include "test_desktop_rule_remap.moc"
