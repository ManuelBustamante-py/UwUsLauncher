// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - página "Carpetas" de los ajustes
 *
 *  Las seis rutas que estaban en LauncherPage, cada una con "Examinar" y "Abrir".
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#include "FoldersPage.h"

#include <QDir>
#include <QFileDialog>
#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>

#include <FileSystem.h>
#include "Application.h"
#include "BuildConfig.h"
#include "DesktopServices.h"
#include "settings/SettingsObject.h"
#include "ui/widgets/SettingsUi.h"

FoldersPage::FoldersPage(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("foldersPage"));
    auto* layout = SettingsUi::makeScrollPage(this);

    layout->addWidget(SettingsUi::hint(tr("Cambiar una carpeta no mueve los archivos que ya hay en la anterior. Las rutas relativas "
                                          "parten de la carpeta de datos del launcher.")));
    layout->addSpacing(6);

    auto* grid = new QGridLayout;
    grid->setColumnStretch(1, 1);
    grid->setVerticalSpacing(2);
    layout->addLayout(grid);

    addFolderRow(grid, tr("Instancias:"), "InstanceDir", tr("Cada instancia es una subcarpeta con su propio .minecraft."));
    addFolderRow(grid, tr("Mods centrales:"), "CentralModsDir", tr("Caché compartida de mods descargados."));
    addFolderRow(grid, tr("Iconos:"), "IconsDir", tr("Iconos personalizados de las instancias."));
    addFolderRow(grid, tr("Java:"), "JavaDir", tr("Donde se guardan las versiones de Java que descarga el launcher."));
    addFolderRow(grid, tr("Skins:"), "SkinsDir", tr("Skins guardadas de tus cuentas."));
    addFolderRow(grid, tr("Descargas:"), "DownloadsDir", tr("Donde se buscan los mods bloqueados que descargas a mano."));

    layout->addStretch();
}

void FoldersPage::addFolderRow(QGridLayout* grid, const QString& label, const QString& settingKey, const QString& hintText)
{
    const int row = grid->rowCount();
    auto* edit = new QLineEdit(this);
    edit->setText(APPLICATION->settings()->get(settingKey).toString());

    auto* browse = new QPushButton(tr("Examinar…"), this);
    auto* open = new QPushButton(tr("Abrir"), this);

    grid->addWidget(new QLabel(label, this), row, 0);
    grid->addWidget(edit, row, 1);
    grid->addWidget(browse, row, 2);
    grid->addWidget(open, row, 3);
    auto* hintLabel = SettingsUi::hint(hintText);
    hintLabel->setContentsMargins(0, 0, 0, 6);
    grid->addWidget(hintLabel, row + 1, 1, 1, 3);

    const QString title = label.endsWith(':') ? label.chopped(1) : label;
    connect(browse, &QPushButton::clicked, this, [this, edit, settingKey, title]() {
        if (settingKey == "InstanceDir") {
            browseInstanceFolder(edit);
            return;
        }
        const QString rawDir = QFileDialog::getExistingDirectory(this, title, edit->text());
        // no se permite la carpeta actual ni carpetas que no existen
        if (!rawDir.isEmpty() && QDir(rawDir).exists())
            edit->setText(FS::NormalizePath(rawDir));
    });
    connect(open, &QPushButton::clicked, this, [edit]() { DesktopServices::openPath(edit->text(), true); });

    m_folders.append(Folder{ settingKey, edit });
}

void FoldersPage::browseInstanceFolder(QLineEdit* edit)
{
    const QString rawDir = QFileDialog::getExistingDirectory(this, tr("Carpeta de instancias"), edit->text());
    if (rawDir.isEmpty() || !QDir(rawDir).exists())
        return;

    const QString cookedDir = FS::NormalizePath(rawDir);
    if (FS::checkProblemticPathJava(QDir(cookedDir))) {
        QMessageBox warning;
        warning.setText(tr("La ruta de la carpeta de instancias contiene al menos un \"!\". Java da problemas con esas rutas y es "
                           "probable que las instancias no arranquen."));
        warning.setInformativeText(tr("¿Quieres usar esta ruta igualmente?"));
        warning.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        if (warning.exec() != QMessageBox::Ok)
            return;
    } else if (DesktopServices::isFlatpak() && rawDir.startsWith("/run/user")) {
        QMessageBox warning;
        warning.setText(tr("Flatpak solo ha dado acceso temporal a esta carpeta. Al reiniciar, el launcher podría perder el acceso.\n\n"
                           "Se recomienda dar acceso permanente a %1 con Flatseal.")
                            .arg(BuildConfig.LAUNCHER_DISPLAYNAME));
        warning.setInformativeText(tr("¿Quieres continuar igualmente?"));
        warning.setStandardButtons(QMessageBox::Ok | QMessageBox::Cancel);
        if (warning.exec() != QMessageBox::Ok)
            return;
    }
    edit->setText(cookedDir);
}

bool FoldersPage::apply()
{
    auto s = APPLICATION->settings();
    for (const auto& folder : m_folders)
        s->set(folder.settingKey, folder.edit->text());
    return true;
}
