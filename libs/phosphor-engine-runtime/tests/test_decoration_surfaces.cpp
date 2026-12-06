// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#include <PhosphorEngineRuntime/ConfigDefaults.h>
#include <PhosphorEngineRuntime/DecorationSurfaces.h>

#include <PhosphorSurface/DecorationProfileTree.h>
#include <PhosphorSurface/DecorationSurfaceRegistry.h>

#include <QtTest/QtTest>

using namespace PhosphorEngineRuntime;
using PhosphorSurfaceShaders::DecorationSurface;

class TestDecorationSurfaces : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase()
    {
        registerDecorationSurfaces();
    }

    /// The rows of a host of the engine runtime. A stored decoration names
    /// these paths, so a new spelling would orphan it.
    void the_table_names_the_placement_states_the_overlays_and_the_shell_family()
    {
        const QList<DecorationSurface> expected{
            {QStringLiteral("window.tiled")},       {QStringLiteral("window.snapped")},
            {QStringLiteral("window.floating")},    {QStringLiteral("osd")},
            {QStringLiteral("popup.snapAssist")},   {QStringLiteral("popup.zoneSelector")},
            {QStringLiteral("popup.layoutPicker")}, {QStringLiteral("popup.cheatsheet")},
            {QStringLiteral("shell"), false, true},
        };
        QCOMPARE(decorationSurfaces(), expected);
    }

    /// The settings store keeps the tree for the desktop shell, so it keeps
    /// every path of the shell family. The family stays baseline-isolated.
    void the_store_keeps_each_shell_path_and_its_isolation()
    {
        QVERIFY(PhosphorSurfaceShaders::decorationSurfaceSupported(QStringLiteral("shell.dock")));
        QVERIFY(PhosphorSurfaceShaders::decorationSurfaceSupported(QStringLiteral("shell.dock.menu")));
        QVERIFY(PhosphorSurfaceShaders::decorationPathIsBaselineIsolated(QStringLiteral("shell.dock")));
        QVERIFY(!PhosphorSurfaceShaders::decorationPathIsBaselineIsolated(decorationOsdPath()));
        QVERIFY(!PhosphorSurfaceShaders::decorationSurfaceSupported(QStringLiteral("popup.unknown")));
    }

    /// Each seed of the shipped tree is at a registered path, or the parse
    /// that every read runs would drop it and the surface would ship plain.
    void every_seed_path_survives_the_parse()
    {
        const PhosphorSurfaceShaders::DecorationProfileTree seeds = ConfigDefaults::decorationProfileTree();
        QVERIFY(!seeds.overriddenPaths().isEmpty());
        for (const QString& path : seeds.overriddenPaths())
            QVERIFY2(PhosphorSurfaceShaders::decorationSurfaceSupported(path), qPrintable(path));
        QCOMPARE(PhosphorSurfaceShaders::DecorationProfileTree::fromJson(seeds.toJson()), seeds);
    }
};

QTEST_MAIN(TestDecorationSurfaces)
#include "test_decoration_surfaces.moc"
