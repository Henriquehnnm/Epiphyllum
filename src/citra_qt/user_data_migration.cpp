// Copyright 2025-2026 Citra Emulator Project / Azahar Emulator Project
// Licensed under GPLv3 or any later version
// Refer to the LICENSE.txt file included.

#include <array>
#include <QMessageBox>
#include <QPushButton>
#include <QString>
#include <QStringList>
#include <QTranslator>
#include "citra_qt/util/util.h"
#include "common/file_util.h"
#include "user_data_migration.h"

// Needs to be included at the end due to https://bugreports.qt.io/browse/QTBUG-73263
#include <filesystem>

namespace fs = std::filesystem;

UserDataMigrator::UserDataMigrator(QMainWindow* main_window) {
    // NOTE: Logging is not initialized yet, do not produce logs here.

    // Check migration if user directory does not exist
    if (!fs::is_directory(PathFromUTF8(FileUtil::GetUserPath(FileUtil::UserPath::UserDir)))) {
        ShowMigrationPrompt(main_window);
    }
}

void UserDataMigrator::ShowMigrationPrompt(QMainWindow* main_window) {
    namespace fs = std::filesystem;

    struct LegacySource {
        LegacyEmu emulator;
        QString name;
        bool found;
    };

    const std::array<LegacySource, 3> sources{{
        {LegacyEmu::Azahar, main_window->tr("Azahar"),
         fs::is_directory(
             PathFromUTF8(FileUtil::GetUserPath(FileUtil::UserPath::LegacyAzaharUserDir)))},
        {LegacyEmu::Citra, main_window->tr("Citra"),
         fs::is_directory(
             PathFromUTF8(FileUtil::GetUserPath(FileUtil::UserPath::LegacyCitraUserDir)))},
        {LegacyEmu::Lime3DS, main_window->tr("Lime3DS"),
         fs::is_directory(
             PathFromUTF8(FileUtil::GetUserPath(FileUtil::UserPath::LegacyLime3DSUserDir)))},
    }};

    QStringList found_names;
    for (const auto& source : sources) {
        if (source.found) {
            found_names.append(source.name);
        }
    }

    if (found_names.isEmpty()) {
        return;
    }

    const QString migration_prompt_message =
        main_window->tr("Would you like to migrate your data for use in Epiphyllum?\n"
                        "(This may take a while; The old data will not be deleted)");

    QMessageBox migration_prompt(main_window);
    migration_prompt.setWindowTitle(main_window->tr("Migration"));
    migration_prompt.setText(main_window->tr("Epiphyllum has detected user data for %1.\n\n")
                                 .arg(found_names.join(QStringLiteral(", "))) +
                             migration_prompt_message);
    migration_prompt.setIcon(QMessageBox::Information);
    migration_prompt.addButton(QMessageBox::No);

    std::array<const QAbstractButton*, 3> migration_buttons{};
    for (std::size_t index = 0; index < sources.size(); ++index) {
        if (sources[index].found) {
            migration_buttons[index] = migration_prompt.addButton(
                main_window->tr("Migrate from %1").arg(sources[index].name), QMessageBox::YesRole);
        }
    }

    migration_prompt.exec();

    for (std::size_t index = 0; index < sources.size(); ++index) {
        if (migration_buttons[index] != nullptr &&
            migration_prompt.clickedButton() == migration_buttons[index]) {
            MigrateUserData(main_window, sources[index].emulator);
            return;
        }
    }

    // If we're here, the user chose not to migrate
    ShowMigrationCancelledMessage(main_window);
}

void UserDataMigrator::ShowMigrationCancelledMessage(QMainWindow* main_window) {
    QMessageBox::information(
        main_window, main_window->tr("Migration"),
        main_window
            ->tr("You can manually re-trigger this prompt by deleting the "
                 "new user data directory:\n"
                 "%1")
            .arg(QString::fromStdString(FileUtil::GetUserPath(FileUtil::UserPath::UserDir))),
        QMessageBox::Ok);
}

void UserDataMigrator::MigrateUserData(QMainWindow* main_window,
                                       const LegacyEmu selected_legacy_emu) {
    namespace fs = std::filesystem;
    const auto copy_options = fs::copy_options::update_existing | fs::copy_options::recursive;

    std::string legacy_user_dir;
    std::string legacy_config_dir;
    std::string legacy_cache_dir;
    if (LegacyEmu::Azahar == selected_legacy_emu) {
        legacy_user_dir = FileUtil::GetUserPath(FileUtil::UserPath::LegacyAzaharUserDir);
        legacy_config_dir = FileUtil::GetUserPath(FileUtil::UserPath::LegacyAzaharConfigDir);
        legacy_cache_dir = FileUtil::GetUserPath(FileUtil::UserPath::LegacyAzaharCacheDir);
    } else if (LegacyEmu::Citra == selected_legacy_emu) {
        legacy_user_dir = FileUtil::GetUserPath(FileUtil::UserPath::LegacyCitraUserDir);
        legacy_config_dir = FileUtil::GetUserPath(FileUtil::UserPath::LegacyCitraConfigDir);
        legacy_cache_dir = FileUtil::GetUserPath(FileUtil::UserPath::LegacyCitraCacheDir);
    } else if (LegacyEmu::Lime3DS == selected_legacy_emu) {
        legacy_user_dir = FileUtil::GetUserPath(FileUtil::UserPath::LegacyLime3DSUserDir);
        legacy_config_dir = FileUtil::GetUserPath(FileUtil::UserPath::LegacyLime3DSConfigDir);
        legacy_cache_dir = FileUtil::GetUserPath(FileUtil::UserPath::LegacyLime3DSCacheDir);
    }

    fs::copy(PathFromUTF8(legacy_user_dir),
             PathFromUTF8(FileUtil::GetUserPath(FileUtil::UserPath::UserDir)), copy_options);

    if (fs::is_directory(PathFromUTF8(legacy_config_dir))) {
        fs::copy(PathFromUTF8(legacy_config_dir),
                 PathFromUTF8(FileUtil::GetUserPath(FileUtil::UserPath::ConfigDir)), copy_options);
    }
    if (fs::is_directory(PathFromUTF8(legacy_cache_dir))) {
        fs::copy(PathFromUTF8(legacy_cache_dir),
                 PathFromUTF8(FileUtil::GetUserPath(FileUtil::UserPath::CacheDir)), copy_options);
    }

    QMessageBox::information(
        main_window, main_window->tr("Migration"),
        main_window
            ->tr("Data was migrated successfully.\n\n"
                 "If you wish to clean up the files which were left in the old "
                 "data location, you can do so by deleting the following directory:\n"
                 "%1")
            .arg(QString::fromStdString(legacy_user_dir)),
        QMessageBox::Ok);
}
