// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - página "Juego" de los ajustes
 *
 *  Sustituye a la pestaña "General" de MinecraftSettingsWidget en los ajustes globales, sin pestañas.
 *  MinecraftSettingsWidget se sigue usando tal cual en los ajustes de cada instancia.
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#include "GamePage.h"

#include <QCheckBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QSpinBox>

#include "Application.h"
#include "settings/SettingsObject.h"
#include "ui/widgets/SettingsUi.h"

GamePage::GamePage(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("gamePage"));
    auto* layout = SettingsUi::makeScrollPage(this);

    // Ventana
    SettingsUi::addSection(layout, tr("Ventana del juego"), true);
    m_widthSpin = new QSpinBox(this);
    m_widthSpin->setRange(1, 65536);
    m_heightSpin = new QSpinBox(this);
    m_heightSpin->setRange(1, 65536);
    auto* sizeRow = new QHBoxLayout;
    sizeRow->addWidget(new QLabel(tr("Tamaño de la ventana:"), this));
    sizeRow->addWidget(m_widthSpin);
    sizeRow->addWidget(new QLabel(QStringLiteral("×"), this));
    sizeRow->addWidget(m_heightSpin);
    sizeRow->addWidget(new QLabel(tr("píxeles"), this));
    sizeRow->addStretch();
    layout->addLayout(sizeRow);
    auto* sizeHint = SettingsUi::hint(tr("Tamaño con el que se abre la ventana del juego."));
    sizeHint->setContentsMargins(0, 0, 0, 4);
    layout->addWidget(sizeHint);

    m_maximizedCheck = new QCheckBox(tr("Iniciar maximizado"), this);
    SettingsUi::addWithHint(layout, m_maximizedCheck, tr("En algunas versiones de Minecraft no funciona del todo."));

    // Consola
    SettingsUi::addSection(layout, tr("Consola"));
    m_showConsoleCheck = new QCheckBox(tr("Mostrar la consola al iniciar el juego"), this);
    layout->addWidget(m_showConsoleCheck);
    m_showConsoleOnErrorCheck = new QCheckBox(tr("Mostrar la consola si el juego se cierra con un error"), this);
    SettingsUi::addWithHint(layout, m_showConsoleOnErrorCheck, tr("Recomendado: ayuda a ver qué ha fallado."));
    m_autoCloseConsoleCheck = new QCheckBox(tr("Cerrar la consola al salir del juego"), this);
    layout->addWidget(m_autoCloseConsoleCheck);
    auto* fontHint = SettingsUi::hint(tr("La fuente de la consola se cambia en Apariencia."));
    fontHint->setContentsMargins(0, 2, 0, 4);
    layout->addWidget(fontHint);

    // Tiempo de juego
    SettingsUi::addSection(layout, tr("Tiempo de juego"));
    m_recordGameTimeCheck = new QCheckBox(tr("Registrar el tiempo de juego"), this);
    layout->addWidget(m_recordGameTimeCheck);
    m_showGameTimeCheck = new QCheckBox(tr("Mostrarlo en cada instancia"), this);
    m_showGlobalGameTimeCheck = new QCheckBox(tr("Mostrar el total de todas las instancias"), this);
    m_showGameTimeWithoutDaysCheck = new QCheckBox(tr("Mostrarlo solo en horas"), this);
    for (auto* check : { m_showGameTimeCheck, m_showGlobalGameTimeCheck, m_showGameTimeWithoutDaysCheck }) {
        auto* row = new QHBoxLayout;
        row->addSpacing(24);
        row->addWidget(check);
        layout->addLayout(row);
        connect(m_recordGameTimeCheck, &QCheckBox::toggled, check, &QWidget::setEnabled);
    }
    auto* timeHint = SettingsUi::hint(tr("Si no se registra, no hay tiempo que mostrar."));
    timeHint->setContentsMargins(24, 0, 0, 4);
    layout->addWidget(timeHint);

    layout->addStretch();
    loadSettings();
}

void GamePage::loadSettings()
{
    auto s = APPLICATION->settings();
    m_widthSpin->setValue(s->get("MinecraftWinWidth").toInt());
    m_heightSpin->setValue(s->get("MinecraftWinHeight").toInt());
    m_maximizedCheck->setChecked(s->get("LaunchMaximized").toBool());

    m_showConsoleCheck->setChecked(s->get("ShowConsole").toBool());
    m_showConsoleOnErrorCheck->setChecked(s->get("ShowConsoleOnError").toBool());
    m_autoCloseConsoleCheck->setChecked(s->get("AutoCloseConsole").toBool());

    m_recordGameTimeCheck->setChecked(s->get("RecordGameTime").toBool());
    m_showGameTimeCheck->setChecked(s->get("ShowGameTime").toBool());
    m_showGlobalGameTimeCheck->setChecked(s->get("ShowGlobalGameTime").toBool());
    m_showGameTimeWithoutDaysCheck->setChecked(s->get("ShowGameTimeWithoutDays").toBool());
    const bool record = m_recordGameTimeCheck->isChecked();
    m_showGameTimeCheck->setEnabled(record);
    m_showGlobalGameTimeCheck->setEnabled(record);
    m_showGameTimeWithoutDaysCheck->setEnabled(record);
}

bool GamePage::apply()
{
    auto s = APPLICATION->settings();
    s->set("MinecraftWinWidth", m_widthSpin->value());
    s->set("MinecraftWinHeight", m_heightSpin->value());
    s->set("LaunchMaximized", m_maximizedCheck->isChecked());

    s->set("ShowConsole", m_showConsoleCheck->isChecked());
    s->set("ShowConsoleOnError", m_showConsoleOnErrorCheck->isChecked());
    s->set("AutoCloseConsole", m_autoCloseConsoleCheck->isChecked());

    s->set("RecordGameTime", m_recordGameTimeCheck->isChecked());
    s->set("ShowGameTime", m_showGameTimeCheck->isChecked());
    s->set("ShowGlobalGameTime", m_showGlobalGameTimeCheck->isChecked());
    s->set("ShowGameTimeWithoutDays", m_showGameTimeWithoutDaysCheck->isChecked());
    return true;
}
