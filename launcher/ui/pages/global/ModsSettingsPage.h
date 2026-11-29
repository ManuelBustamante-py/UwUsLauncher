// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - página "Mods y descargas" de los ajustes
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#pragma once

#include <QWidget>

#include "ui/pages/BasePage.h"

class QCheckBox;
class QLabel;

class ModsSettingsPage : public QWidget, public BasePage {
    Q_OBJECT

   public:
    explicit ModsSettingsPage(QWidget* parent = nullptr);
    ~ModsSettingsPage() override = default;

    QString displayName() const override { return tr("Mods y descargas"); }
    QString description() const override { return tr("Cómo se instalan y actualizan los mods y los modpacks."); }
    QIcon icon() const override { return QIcon::fromTheme("loadermods"); }
    QString id() const override { return "mods-settings"; }
    QString helpPage() const override { return "Launcher-settings"; }
    bool apply() override;

   private:
    void loadSettings();

    QCheckBox* m_dependenciesCheck = nullptr;
    QCheckBox* m_metadataCheck = nullptr;
    QLabel* m_metadataWarning = nullptr;
    QCheckBox* m_incompatCheck = nullptr;
    QCheckBox* m_modpackUpdatePromptCheck = nullptr;
    QCheckBox* m_legacyPlatformsCheck = nullptr;
    QCheckBox* m_watchRecursiveCheck = nullptr;
    QCheckBox* m_moveFromDownloadsCheck = nullptr;
    QCheckBox* m_modrinthFallbackCheck = nullptr;
};
