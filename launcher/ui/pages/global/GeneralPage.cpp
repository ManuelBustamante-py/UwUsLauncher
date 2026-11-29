// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - página "General" de los ajustes
 *
 *  Reúne lo que antes estaba en Idioma y en la parte de interfaz y actualizaciones de LauncherPage,
 *  más las opciones "ocultar/cerrar el launcher" que estaban en Minecraft.
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#include "GeneralPage.h"

#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QRadioButton>
#include <QSpinBox>

#include "Application.h"
#include "settings/Setting.h"
#include "settings/SettingsObject.h"
#include "translations/TranslationsModel.h"
#include "ui/widgets/SettingsUi.h"
#include "updater/ExternalUpdater.h"

GeneralPage::GeneralPage(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("generalPage"));
    auto* layout = SettingsUi::makeScrollPage(this);

    // Idioma
    SettingsUi::addSection(layout, tr("Idioma"), true);
    m_languageCombo = new QComboBox(this);
    m_languageCombo->setModel(APPLICATION->translations());
    m_languageCombo->setModelColumn(0);
    m_languageCombo->setSizeAdjustPolicy(QComboBox::AdjustToContents);
    auto* languageRow = new QHBoxLayout;
    languageRow->addWidget(m_languageCombo);
    languageRow->addStretch();
    layout->addLayout(languageRow);
    auto* languageHint = SettingsUi::hint(tr("Idioma de la interfaz. Algunos textos nuevos del launcher solo están en español."));
    languageHint->setContentsMargins(0, 0, 0, 4);
    layout->addWidget(languageHint);

    m_systemLocaleCheck = new QCheckBox(tr("Usar el formato regional del sistema"), this);
    SettingsUi::addWithHint(layout, m_systemLocaleCheck, tr("Fechas y números con el formato de Windows en vez del del idioma elegido."));

    syncLanguageCombo();
    connect(m_languageCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int row) {
        if (row < 0)
            return;
        auto translations = APPLICATION->translations();
        const QString key = translations->data(translations->index(row, 0), Qt::UserRole).toString();
        if (key.isEmpty())
            return;
        translations->selectLanguage(key);
        translations->updateLanguage(key);
    });
    connect(m_systemLocaleCheck, &QCheckBox::toggled, this,
            [](bool checked) { APPLICATION->translations()->setUseSystemLocale(checked); });
    auto languageSetting = APPLICATION->settings()->getSetting("Language");
    connect(languageSetting.get(), &Setting::SettingChanged, this, [this](const Setting&, const QVariant&) { syncLanguageCombo(); });

    // Instancias
    SettingsUi::addSection(layout, tr("Instancias"));
    auto* sortLabel = new QLabel(tr("Ordenar instancias:"), this);
    m_sortByName = new QRadioButton(tr("Por nombre"), this);
    m_sortLastLaunch = new QRadioButton(tr("Por última partida"), this);
    auto* sortGroup = new QButtonGroup(this);
    sortGroup->addButton(m_sortByName);
    sortGroup->addButton(m_sortLastLaunch);
    auto* sortRow = new QHBoxLayout;
    sortRow->addWidget(sortLabel);
    sortRow->addWidget(m_sortByName);
    sortRow->addWidget(m_sortLastLaunch);
    sortRow->addStretch();
    layout->addLayout(sortRow);

    auto* renameLabel = new QLabel(tr("Al renombrar una instancia:"), this);
    m_renameCombo = new QComboBox(this);
    m_renameCombo->addItem(tr("Preguntar cada vez"), QStringLiteral("AskEverytime"));
    m_renameCombo->addItem(tr("Renombrar también la carpeta"), QStringLiteral("PhysicalDir"));
    m_renameCombo->addItem(tr("No tocar la carpeta"), QStringLiteral("MetadataOnly"));
    auto* renameRow = new QHBoxLayout;
    renameRow->addWidget(renameLabel);
    renameRow->addWidget(m_renameCombo);
    renameRow->addStretch();
    layout->addLayout(renameRow);
    auto* renameHint = SettingsUi::hint(tr("Decide si la carpeta en disco cambia junto con el nombre."));
    renameHint->setContentsMargins(0, 0, 0, 4);
    layout->addWidget(renameHint);

    // Interfaz
    SettingsUi::addSection(layout, tr("Interfaz"));
    m_menuBarCheck = new QCheckBox(tr("Usar barra de menús en lugar de barra de herramientas"), this);
    SettingsUi::addWithHint(layout, m_menuBarCheck, tr("Más cómodo si usas mucho el teclado."));
    m_closeAfterLaunchCheck = new QCheckBox(tr("Ocultar el launcher al abrir el juego"), this);
    layout->addWidget(m_closeAfterLaunchCheck);
    m_quitAfterGameStopCheck = new QCheckBox(tr("Cerrar el launcher al cerrar el juego"), this);
    layout->addWidget(m_quitAfterGameStopCheck);

    // Actualizaciones
    if (APPLICATION->updater()) {
        SettingsUi::addSection(layout, tr("Actualizaciones"));
        m_autoUpdateCheck = new QCheckBox(tr("Buscar actualizaciones automáticamente"), this);
        m_updateIntervalSpin = new QSpinBox(this);
        m_updateIntervalSpin->setRange(0, 168);
        m_updateIntervalSpin->setSuffix(tr(" h"));
        auto* updateRow = new QHBoxLayout;
        updateRow->addWidget(m_autoUpdateCheck);
        updateRow->addWidget(new QLabel(tr("cada"), this));
        updateRow->addWidget(m_updateIntervalSpin);
        updateRow->addStretch();
        layout->addLayout(updateRow);
        auto* updateHint = SettingsUi::hint(tr("Con 0 h solo se comprueba al abrir el launcher."));
        updateHint->setContentsMargins(24, 0, 0, 4);
        layout->addWidget(updateHint);
        connect(m_autoUpdateCheck, &QCheckBox::toggled, m_updateIntervalSpin, &QWidget::setEnabled);
    }

    layout->addStretch();
    loadSettings();
}

void GeneralPage::syncLanguageCombo()
{
    const QModelIndex index = APPLICATION->translations()->selectedIndex();
    m_languageCombo->blockSignals(true);
    m_languageCombo->setCurrentIndex(index.isValid() ? index.row() : -1);
    m_languageCombo->blockSignals(false);
}

void GeneralPage::loadSettings()
{
    auto s = APPLICATION->settings();

    m_systemLocaleCheck->blockSignals(true);
    m_systemLocaleCheck->setChecked(s->get("UseSystemLocale").toBool());
    m_systemLocaleCheck->blockSignals(false);

    if (s->get("InstSortMode").toString() == "LastLaunch")
        m_sortLastLaunch->setChecked(true);
    else
        m_sortByName->setChecked(true);

    const int renameIndex = m_renameCombo->findData(s->get("InstRenamingMode").toString());
    m_renameCombo->setCurrentIndex(renameIndex >= 0 ? renameIndex : 0);

    m_menuBarCheck->setChecked(s->get("MenuBarInsteadOfToolBar").toBool());
    m_closeAfterLaunchCheck->setChecked(s->get("CloseAfterLaunch").toBool());
    m_quitAfterGameStopCheck->setChecked(s->get("QuitAfterGameStop").toBool());

    if (APPLICATION->updater() && m_autoUpdateCheck) {
        m_autoUpdateCheck->setChecked(APPLICATION->updater()->getAutomaticallyChecksForUpdates());
        m_updateIntervalSpin->setValue(static_cast<int>(APPLICATION->updater()->getUpdateCheckInterval() / 3600));
        m_updateIntervalSpin->setEnabled(m_autoUpdateCheck->isChecked());
    }
}

bool GeneralPage::apply()
{
    auto s = APPLICATION->settings();

    // El idioma se aplica al momento al elegirlo; aquí solo se guarda.
    const QModelIndex languageIndex = APPLICATION->translations()->index(m_languageCombo->currentIndex(), 0);
    const QString key = APPLICATION->translations()->data(languageIndex, Qt::UserRole).toString();
    if (!key.isEmpty())
        s->set("Language", key);

    s->set("InstSortMode", m_sortLastLaunch->isChecked() ? "LastLaunch" : "Name");
    s->set("InstRenamingMode", m_renameCombo->currentData().toString());
    s->set("MenuBarInsteadOfToolBar", m_menuBarCheck->isChecked());
    s->set("CloseAfterLaunch", m_closeAfterLaunchCheck->isChecked());
    s->set("QuitAfterGameStop", m_quitAfterGameStopCheck->isChecked());

    if (APPLICATION->updater() && m_autoUpdateCheck) {
        APPLICATION->updater()->setAutomaticallyChecksForUpdates(m_autoUpdateCheck->isChecked());
        APPLICATION->updater()->setUpdateCheckInterval(m_updateIntervalSpin->value() * 3600);
    }
    return true;
}
