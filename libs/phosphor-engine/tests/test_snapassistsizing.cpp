// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

#include <PhosphorEngine/SnapAssistSizing.h>

#include <QtTest/QtTest>

#include <limits>

using namespace PhosphorEngine::SnapAssist;

class TestSnapAssistSizing : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void box_follows_the_card_icon_size()
    {
        // One candidate in a 400 px zone at scale 1: 400 * 0.35 * 0.6 = 84
        // logical px, times the headroom 1.25 = 105.
        QCOMPARE(thumbnailBoxPx(400, 1, 1.0), 105);
        // Four candidates halve the card scale: 42 logical px, 52.5 -> 53.
        QCOMPARE(thumbnailBoxPx(400, 4, 1.0), 53);
        // The output scale multiplies the device size.
        QCOMPARE(thumbnailBoxPx(400, 1, 2.0), 210);
    }

    void box_has_the_minimum_icon_size_as_its_floor()
    {
        // A tiny zone draws the minimum icon: 16 * 1.25 = 20.
        QCOMPARE(thumbnailBoxPx(10, 1, 1.0), 20);
        // A negative axis, no candidates and a scale below 1 read as the smallest values.
        QCOMPARE(thumbnailBoxPx(-50, 0, 0.5), 20);
    }

    void box_never_exceeds_what_the_daemon_accepts()
    {
        const int max = PhosphorProtocol::Service::SnapAssistThumbnailMaxDimension;
        QCOMPARE(thumbnailBoxPx(100000, 1, 4.0), max);
        QCOMPARE(thumbnailBoxPx(400, 1, std::numeric_limits<double>::infinity()), max);
    }
};

QTEST_GUILESS_MAIN(TestSnapAssistSizing)
#include "test_snapassistsizing.moc"
