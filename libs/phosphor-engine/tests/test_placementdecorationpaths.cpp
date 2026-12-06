// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#include <PhosphorEngine/PlacementDecorationPaths.h>

#include <QtTest/QtTest>

using namespace PhosphorEngine;

class TestPlacementDecorationPaths : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    /// A stored decoration names these paths, so a new spelling would orphan it.
    void paths_keep_their_spelling_under_one_parent()
    {
        QCOMPARE(placementDecorationPaths(),
                 (QStringList{QStringLiteral("window.tiled"), QStringLiteral("window.snapped"),
                              QStringLiteral("window.floating")}));
        for (const QString& path : placementDecorationPaths())
            QVERIFY2(path.startsWith(QLatin1String("window.")), qPrintable(path));
    }
};

QTEST_GUILESS_MAIN(TestPlacementDecorationPaths)
#include "test_placementdecorationpaths.moc"
