// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - página "Mods y descargas" de los ajustes
 *
 *  Reúne el grupo de mods de LauncherPage, las opciones de mods bloqueados de la carpeta de descargas
 *  y "Usar Modrinth si un mod está bloqueado" (antes en Servicios y APIs).
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#include "ModsSettingsPage.h"

#include <QCheckBox>
#include <QLabel>

#include "Application.h"
#include "settings/SettingsObject.h"
#include "ui/widgets/SettingsUi.h"

ModsSettingsPage::ModsSettingsPage(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("modsSettingsPage"));
    auto* layout = SettingsUi::makeScrollPage(this);

    SettingsUi::addSection(layout, tr("Mods"), true);
    m_dependenciesCheck = new QCheckBox(tr("Instalar dependencias automáticamente"), this);
    SettingsUi::addWithHint(layout, m_dependenciesCheck, tr("Descarga también las librerías que necesita cada mod."));

    m_metadataCheck = new QCheckBox(tr("Guardar metadatos de los mods"), this);
    SettingsUi::addWithHint(layout, m_metadataCheck, tr("Necesario para buscar actualizaciones de mods desde el launcher."));
    m_metadataWarning = new QLabel(
        tr("<span style=\"color:#ffd38f;\">Sin metadatos no podrás actualizar los mods desde el launcher.</span>"), this);
    m_metadataWarning->setWordWrap(true);
    m_metadataWarning->setContentsMargins(24, 0, 0, 4);
    layout->addWidget(m_metadataWarning);
    connect(m_metadataCheck, &QCheckBox::toggled, m_metadataWarning, &QWidget::setHidden);

    m_incompatCheck = new QCheckBox(tr("Mostrar incompatibilidades entre mods (experimental)"), this);
    SettingsUi::addWithHint(layout, m_incompatCheck, tr("Marca los mods que declaran no funcionar con otros de la instancia."));

    SettingsUi::addSection(layout, tr("Modpacks"));
    m_modpackUpdatePromptCheck = new QCheckBox(tr("Proponer actualizar una instancia existente al instalar un modpack"), this);
    SettingsUi::addWithHint(layout, m_modpackUpdatePromptCheck, tr("Evita duplicar instancias del mismo pack."));

    m_legacyPlatformsCheck = new QCheckBox(tr("Mostrar FTB, Technic y ATLauncher en \"Añadir instancia\""), this);
    SettingsUi::addWithHint(layout, m_legacyPlatformsCheck, tr("Están ocultas porque casi nunca se usan. Modrinth y CurseForge siempre aparecen."));

    SettingsUi::addSection(layout, tr("Mods bloqueados"));
    layout->addWidget(SettingsUi::hint(
        tr("Algunos mods de CurseForge no se pueden descargar directamente: el launcher te pide bajarlos a mano y los busca en la "
           "carpeta de descargas.")));
    m_modrinthFallbackCheck = new QCheckBox(tr("Usar Modrinth si un mod está bloqueado"), this);
    SettingsUi::addWithHint(layout, m_modrinthFallbackCheck, tr("Si el mismo mod está en Modrinth, se descarga de allí sin pedirte nada."));
    m_watchRecursiveCheck = new QCheckBox(tr("Buscar también en las subcarpetas de Descargas"), this);
    layout->addWidget(m_watchRecursiveCheck);
    m_moveFromDownloadsCheck = new QCheckBox(tr("Mover los archivos en lugar de copiarlos"), this);
    SettingsUi::addWithHint(layout, m_moveFromDownloadsCheck, tr("Así no se acumulan copias en la carpeta de descargas."));

    layout->addStretch();
    loadSettings();
}

void ModsSettingsPage::loadSettings()
{
    auto s = APPLICATION->settings();
    m_dependenciesCheck->setChecked(!s->get("ModDependenciesDisabled").toBool());
    m_metadataCheck->setChecked(!s->get("ModMetadataDisabled").toBool());
    m_metadataWarning->setHidden(m_metadataCheck->isChecked());
    m_incompatCheck->setChecked(s->get("ShowModIncompat").toBool());
    m_modpackUpdatePromptCheck->setChecked(!s->get("SkipModpackUpdatePrompt").toBool());
    m_legacyPlatformsCheck->setChecked(s->get("ShowLegacyModpackPlatforms").toBool());
    m_modrinthFallbackCheck->setChecked(s->get("FallbackMRBlockedMods").toBool());
    m_watchRecursiveCheck->setChecked(s->get("DownloadsDirWatchRecursive").toBool());
    m_moveFromDownloadsCheck->setChecked(s->get("MoveModsFromDownloadsDir").toBool());
}

bool ModsSettingsPage::apply()
{
    auto s = APPLICATION->settings();
    s->set("ModDependenciesDisabled", !m_dependenciesCheck->isChecked());
    s->set("ModMetadataDisabled", !m_metadataCheck->isChecked());
    s->set("ShowModIncompat", m_incompatCheck->isChecked());
    s->set("SkipModpackUpdatePrompt", !m_modpackUpdatePromptCheck->isChecked());
    s->set("ShowLegacyModpackPlatforms", m_legacyPlatformsCheck->isChecked());
    s->set("FallbackMRBlockedMods", m_modrinthFallbackCheck->isChecked());
    s->set("DownloadsDirWatchRecursive", m_watchRecursiveCheck->isChecked());
    s->set("MoveModsFromDownloadsDir", m_moveFromDownloadsCheck->isChecked());
    return true;
}
