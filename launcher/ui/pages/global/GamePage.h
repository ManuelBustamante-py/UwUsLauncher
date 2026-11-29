// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - página "Juego" de los ajustes (ventana, consola y tiempo de juego)
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#pragma once

#include <QWidget>

#include "ui/pages/BasePage.h"

class QCheckBox;
class QSpinBox;

class GamePage : public QWidget, public BasePage {
    Q_OBJECT

   public:
    explicit GamePage(QWidget* parent = nullptr);
    ~GamePage() override = default;

    QString displayName() const override { return tr("Juego"); }
    QString description() const override { return tr("Ventana del juego, consola y tiempo de juego."); }
    QIcon icon() const override { return QIcon::fromTheme("minecraft"); }
    // Se conserva el id antiguo para que los enlaces a "minecraft-settings" sigan llegando aquí.
    QString id() const override { return "minecraft-settings"; }
    QString helpPage() const override { return "Minecraft-settings"; }
    bool apply() override;

   private:
    void loadSettings();

    QSpinBox* m_widthSpin = nullptr;
    QSpinBox* m_heightSpin = nullptr;
    QCheckBox* m_maximizedCheck = nullptr;
    QCheckBox* m_showConsoleCheck = nullptr;
    QCheckBox* m_showConsoleOnErrorCheck = nullptr;
    QCheckBox* m_autoCloseConsoleCheck = nullptr;
    QCheckBox* m_recordGameTimeCheck = nullptr;
    QCheckBox* m_showGameTimeCheck = nullptr;
    QCheckBox* m_showGlobalGameTimeCheck = nullptr;
    QCheckBox* m_showGameTimeWithoutDaysCheck = nullptr;
};
