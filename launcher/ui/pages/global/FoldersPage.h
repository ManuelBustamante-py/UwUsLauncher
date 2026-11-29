// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - página "Carpetas" de los ajustes
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#pragma once

#include <QList>
#include <QWidget>

#include "ui/pages/BasePage.h"

class QGridLayout;
class QLineEdit;

class FoldersPage : public QWidget, public BasePage {
    Q_OBJECT

   public:
    explicit FoldersPage(QWidget* parent = nullptr);
    ~FoldersPage() override = default;

    QString displayName() const override { return tr("Carpetas"); }
    QString description() const override { return tr("Dónde guarda el launcher instancias, mods, iconos y descargas."); }
    QIcon icon() const override { return QIcon::fromTheme("viewfolder"); }
    QString id() const override { return "folders-settings"; }
    QString helpPage() const override { return "Launcher-settings"; }
    bool separatorBefore() const override { return true; }
    bool apply() override;

   private:
    struct Folder {
        QString settingKey;
        QLineEdit* edit;
    };

    void addFolderRow(QGridLayout* grid, const QString& label, const QString& settingKey, const QString& hintText);
    void browseInstanceFolder(QLineEdit* edit);

    QList<Folder> m_folders;
};
