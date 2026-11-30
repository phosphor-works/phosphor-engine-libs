// SPDX-FileCopyrightText: 2026 Phosphor Works Team
// SPDX-License-Identifier: LGPL-2.1-or-later

// The settings model as a host embeds it: the host names its config
// directory and extends the schema with keys of its own, and a value saved
// by one Settings is what the next one reads.

#include <PhosphorPaths/SuiteDirectories.h>
#include <PhosphorEngineRuntime/ConfigDefaults.h>
#include <PhosphorEngineRuntime/ConfigMigration.h>
#include <PhosphorEngineRuntime/Settings.h>
#include <PhosphorEngineRuntime/SettingsSchema.h>

#include <PhosphorConfig/Schema.h>

#include <QDir>
#include <QFile>
#include <QRegularExpression>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>

#include <memory>

using namespace PhosphorEngineRuntime;

namespace {
QString hostGroup()
{
    return QStringLiteral("TestHost");
}
QString hostKey()
{
    return QStringLiteral("Flag");
}
void appendTestHostSchema(PhosphorConfig::Schema& schema)
{
    schema.groups[hostGroup()] = {{hostKey(), false, QMetaType::Bool, QStringLiteral("A test host's own flag.")}};
}
bool testHostMachineScoped(const QString& group, const QString& key)
{
    return group == hostGroup() && key == hostKey();
}
} // namespace

class TestSettingsModel : public QObject
{
    Q_OBJECT

private:
    // Each test function's own config, data, state and cache roots. The
    // functions save values and expect the defaults before they do, so they
    // need an empty config. The XDG sandbox ctest gives them lives in the
    // build directory and keeps what an earlier run saved, and run by hand
    // there is no sandbox at all.
    std::unique_ptr<QTemporaryDir> m_home;

private Q_SLOTS:
    void initTestCase()
    {
        PhosphorPaths::setAppDirectoryName(QStringLiteral("phosphor-engine-runtime-test"));
        setHostSettingsExtension({&appendTestHostSchema, &testHostMachineScoped, nullptr});
    }

    void init()
    {
        m_home = std::make_unique<QTemporaryDir>();
        QVERIFY(m_home->isValid());
        for (const char* variable : {"XDG_CONFIG_HOME", "XDG_DATA_HOME", "XDG_STATE_HOME", "XDG_CACHE_HOME"}) {
            const QString root = m_home->filePath(QString::fromLatin1(variable));
            QVERIFY(QDir().mkpath(root));
            qputenv(variable, QFile::encodeName(root));
        }
        // The guard would skip the migration that sets up the new config
        // directory, since an earlier function's Settings already ran it.
        ConfigMigration::resetMigrationGuardForTesting();
    }

    void cleanup()
    {
        m_home.reset();
    }

    void savedValueReadsBackInANewSettings()
    {
        {
            Settings settings;
            QVERIFY(!settings.workspacesEnabled());
            settings.setWorkspacesEnabled(true);
            QVERIFY(settings.save());
        }
        Settings again;
        QVERIFY(again.workspacesEnabled());
    }

    void hostKeysAreDeclaredStoredAndAnnounced()
    {
        QVERIFY(hostSchemaKeys().contains(std::pair{hostGroup(), hostKey()}));
        QVERIFY(Settings::isMachineScopedKey(hostGroup(), hostKey()));
        QVERIFY(!Settings::isMachineScopedKey(ConfigDefaults::workspacesBehaviorGroup(), ConfigDefaults::enabledKey()));

        Settings settings;
        QSignalSpy changed(&settings, &Settings::hostValueChanged);
        QVERIFY(settings.setHostValue(hostGroup(), hostKey(), true));
        QCOMPARE(changed.count(), 1);
        QVERIFY(settings.hostValue(hostGroup(), hostKey()).toBool());
        QVERIFY(!settings.setHostValue(hostGroup(), QStringLiteral("Undeclared"), true));
        QVERIFY(settings.save());

        Settings again;
        QVERIFY(again.hostValue(hostGroup(), hostKey()).toBool());
    }

    /// setValue writes any declared key as its setter does: coerced by the
    /// schema, announced by the key's own signal and settingsChanged once,
    /// and by valueChanged. An Editor.* write does not fire the reload
    /// aggregate editorSettingsChanged, as its setter does not.
    void setValueIsTheSetter()
    {
        Settings settings;
        const QString group = ConfigDefaults::editorBackgroundGroup();
        const QString key = ConfigDefaults::opacityKey();
        QSignalSpy own(&settings, &Settings::editorBackgroundOpacityChanged);
        QSignalSpy aggregate(&settings, &Settings::settingsChanged);
        QSignalSpy editorAggregate(&settings, &Settings::editorSettingsChanged);
        QSignalSpy value(&settings, &Settings::valueChanged);

        QVERIFY(settings.setValue(group, key, 1.7));
        QCOMPARE(settings.editorBackgroundOpacity(), ConfigDefaults::editorBackgroundOpacityMax());
        QCOMPARE(settings.value(group, key).toDouble(), ConfigDefaults::editorBackgroundOpacityMax());
        QCOMPARE(own.count(), 1);
        QCOMPARE(aggregate.count(), 1);
        QCOMPARE(editorAggregate.count(), 0);
        QCOMPARE(value.count(), 1);
        QCOMPARE(value.first(), (QVariantList{group, key}));

        // The same value again moves nothing and announces nothing.
        QVERIFY(!settings.setValue(group, key, 1.7));
        QCOMPARE(own.count(), 1);
        QCOMPARE(aggregate.count(), 1);
    }

    void setValueRefusesAnUndeclaredKey()
    {
        Settings settings;
        QTest::ignoreMessage(QtWarningMsg, QRegularExpression(QStringLiteral("does not declare")));
        QVERIFY(!settings.setValue(QStringLiteral("Nope"), QStringLiteral("Missing"), 1));
        QVERIFY(!settings.value(QStringLiteral("Nope"), QStringLiteral("Missing")).isValid());
    }

    /// A host key keeps its own announcement.
    void setValueOnAHostKeyIsSetHostValue()
    {
        Settings settings;
        QSignalSpy host(&settings, &Settings::hostValueChanged);
        QVERIFY(settings.setValue(hostGroup(), hostKey(), true));
        QCOMPARE(host.count(), 1);
        QVERIFY(settings.hostValue(hostGroup(), hostKey()).toBool());
    }

    /// A reload writes no key, so it announces each key that it moved.
    void reloadAnnouncesTheKeysThatMoved()
    {
        Settings settings;
        settings.setEditorBackgroundOpacity(0.4);
        QSignalSpy value(&settings, &Settings::valueChanged);
        settings.load();
        QCOMPARE(settings.editorBackgroundOpacity(), ConfigDefaults::editorBackgroundOpacity());
        QVERIFY(value.contains(QVariantList{ConfigDefaults::editorBackgroundGroup(), ConfigDefaults::opacityKey()}));
    }

    /// The range of a clamped key is data in the schema.
    void schemaGivesTheRangeOfAKey()
    {
        Settings settings;
        const auto range =
            settings.schema().rangeFor(ConfigDefaults::editorSnappingGroup(), ConfigDefaults::intervalXKey());
        QVERIFY(range.has_value());
        QCOMPARE(range->minimum.toDouble(), ConfigDefaults::editorSnapIntervalMin());
        QCOMPARE(range->maximum.toDouble(), ConfigDefaults::editorSnapIntervalMax());
    }
};

QTEST_MAIN(TestSettingsModel)
#include "test_settings_model.moc"
