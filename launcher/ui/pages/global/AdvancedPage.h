// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - página "Avanzado" de los ajustes (una sola página con secciones plegables)
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#pragma once

#include <QList>
#include <QWidget>

#include "ui/pages/BasePage.h"

class QCheckBox;
class QSpinBox;
class QVBoxLayout;

class AdvancedPage : public QWidget, public BasePage {
    Q_OBJECT

   public:
    explicit AdvancedPage(QWidget* parent = nullptr);
    ~AdvancedPage() override = default;

    QString displayName() const override { return tr("Avanzado"); }
    QString description() const override { return tr("Opciones técnicas para casos concretos."); }
    QIcon icon() const override { return QIcon::fromTheme("custom-commands"); }
    QString id() const override { return "advanced-settings"; }
    QString helpPage() const override { return "Launcher-settings"; }
    bool apply() override;
    void retranslate() override;

   private:
    // Mete una página existente (con su propio QScrollArea) dentro de una sección plegable.
    void embedPage(QVBoxLayout* target, QWidget* page);

    QSpinBox* m_consoleMaxLinesSpin = nullptr;
    QCheckBox* m_consoleOverflowStopCheck = nullptr;
    // Páginas antiguas que ahora viven dentro de esta (APIs, herramientas externas)
    QList<BasePage*> m_embeddedPages;
};
