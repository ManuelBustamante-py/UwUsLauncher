// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - página "General" de los ajustes (idioma, interfaz, actualizaciones)
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#pragma once

#include <QWidget>

#include "ui/pages/BasePage.h"

class QCheckBox;
class QComboBox;
class QRadioButton;
class QSpinBox;

class GeneralPage : public QWidget, public BasePage {
    Q_OBJECT

   public:
    explicit GeneralPage(QWidget* parent = nullptr);
    ~GeneralPage() override = default;

    QString displayName() const override { return tr("General"); }
    QString description() const override { return tr("Idioma, comportamiento del launcher y actualizaciones."); }
    QIcon icon() const override { return QIcon::fromTheme("settings"); }
    QString id() const override { return "launcher-settings"; }
    QString helpPage() const override { return "Launcher-settings"; }
    bool apply() override;

   private:
    void loadSettings();
    void syncLanguageCombo();

    QComboBox* m_languageCombo = nullptr;
    QCheckBox* m_systemLocaleCheck = nullptr;
    QRadioButton* m_sortByName = nullptr;
    QRadioButton* m_sortLastLaunch = nullptr;
    QComboBox* m_renameCombo = nullptr;
    QCheckBox* m_menuBarCheck = nullptr;
    QCheckBox* m_closeAfterLaunchCheck = nullptr;
    QCheckBox* m_quitAfterGameStopCheck = nullptr;
    QCheckBox* m_autoUpdateCheck = nullptr;
    QSpinBox* m_updateIntervalSpin = nullptr;
};
