// SPDX-License-Identifier: GPL-3.0-only
/*
 *  Prism Launcher - Minecraft Launcher
 *  Copyright (c) 2022 Jamie Mansfield <jmansfield@cadixdev.org>
 *  Copyright (C) 2022 Sefa Eyeoglu <contact@scrumplex.net>
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * This file incorporates work covered by the following copyright and
 * permission notice:
 *
 *      Copyright 2013-2021 MultiMC Contributors
 *
 *      Licensed under the Apache License, Version 2.0 (the "License");
 *      you may not use this file except in compliance with the License.
 *      You may obtain a copy of the License at
 *
 *          http://www.apache.org/licenses/LICENSE-2.0
 *
 *      Unless required by applicable law or agreed to in writing, software
 *      distributed under the License is distributed on an "AS IS" BASIS,
 *      WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *      See the License for the specific language governing permissions and
 *      limitations under the License.
 */

#include "ProxyPage.h"
#include "ui_ProxyPage.h"

#include <QComboBox>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QSpinBox>

#include "Application.h"
#include "settings/SettingsObject.h"

ProxyPage::ProxyPage(QWidget* parent) : QWidget(parent), ui(new Ui::ProxyPage)
{
    ui->setupUi(this);

    // UwUs: grupo "Descargas" (antes en LauncherPage), antes del espaciador final
    auto* downloadsBox = new QGroupBox(tr("Descargas"), this);
    auto* downloadsLayout = new QFormLayout(downloadsBox);
    auto makeSpin = [downloadsBox](int min, int max, const QString& suffix) {
        auto* spin = new QSpinBox(downloadsBox);
        spin->setRange(min, max);
        spin->setSuffix(suffix);
        return spin;
    };
    m_concurrentDownloadsSpin = makeSpin(1, 99, QString());
    m_concurrentTasksSpin = makeSpin(1, 99, QString());
    m_retriesSpin = makeSpin(0, 99, QString());
    m_timeoutSpin = makeSpin(0, 9999, tr(" s"));
    downloadsLayout->addRow(tr("Descargas simultáneas:"), m_concurrentDownloadsSpin);
    downloadsLayout->addRow(tr("Tareas simultáneas:"), m_concurrentTasksSpin);
    downloadsLayout->addRow(tr("Reintentos:"), m_retriesSpin);
    downloadsLayout->addRow(tr("Tiempo de espera:"), m_timeoutSpin);
    auto* downloadsHint = new QLabel(tr("Bájalos si tu conexión es lenta o inestable."), downloadsBox);
    downloadsHint->setProperty("hint", true);
    downloadsHint->setWordWrap(true);
    downloadsLayout->addRow(downloadsHint);
    ui->verticalLayout_2->insertWidget(ui->verticalLayout_2->count() - 1, downloadsBox);

    loadSettings();
    updateCheckboxStuff();

    connect(ui->proxyTypeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &ProxyPage::proxyTypeChanged);
}

ProxyPage::~ProxyPage()
{
    delete ui;
}

bool ProxyPage::apply()
{
    applySettings();
    return true;
}

void ProxyPage::updateCheckboxStuff()
{
    // 0 = Sistema, 1 = Ninguno, 2 = SOCKS5, 3 = HTTP
    const int index = ui->proxyTypeComboBox->currentIndex();
    const bool enableEditing = index == 2 || index == 3;
    ui->proxyAddrBox->setVisible(enableEditing);
    ui->proxyAuthBox->setVisible(enableEditing);
}

void ProxyPage::proxyTypeChanged([[maybe_unused]] int index)
{
    updateCheckboxStuff();
}

void ProxyPage::applySettings()
{
    auto s = APPLICATION->settings();

    // Proxy
    QString proxyType = "None";
    switch (ui->proxyTypeComboBox->currentIndex()) {
        case 0:
            proxyType = "Default";
            break;
        case 2:
            proxyType = "SOCKS5";
            break;
        case 3:
            proxyType = "HTTP";
            break;
        default:
            proxyType = "None";
            break;
    }

    s->set("ProxyType", proxyType);
    s->set("ProxyAddr", ui->proxyAddrEdit->text());
    s->set("ProxyPort", ui->proxyPortEdit->value());
    s->set("ProxyUser", ui->proxyUserEdit->text());
    s->set("ProxyPass", ui->proxyPassEdit->text());

    s->set("NumberOfConcurrentDownloads", m_concurrentDownloadsSpin->value());
    s->set("NumberOfConcurrentTasks", m_concurrentTasksSpin->value());
    s->set("NumberOfManualRetries", m_retriesSpin->value());
    s->set("RequestTimeout", m_timeoutSpin->value());

    APPLICATION->updateProxySettings(proxyType, ui->proxyAddrEdit->text(), ui->proxyPortEdit->value(), ui->proxyUserEdit->text(),
                                     ui->proxyPassEdit->text());
}
void ProxyPage::loadSettings()
{
    auto s = APPLICATION->settings();
    // Proxy
    QString proxyType = s->get("ProxyType").toString();
    if (proxyType == "Default")
        ui->proxyTypeComboBox->setCurrentIndex(0);
    else if (proxyType == "None")
        ui->proxyTypeComboBox->setCurrentIndex(1);
    else if (proxyType == "SOCKS5")
        ui->proxyTypeComboBox->setCurrentIndex(2);
    else if (proxyType == "HTTP")
        ui->proxyTypeComboBox->setCurrentIndex(3);

    ui->proxyAddrEdit->setText(s->get("ProxyAddr").toString());
    ui->proxyPortEdit->setValue(s->get("ProxyPort").value<uint16_t>());
    ui->proxyUserEdit->setText(s->get("ProxyUser").toString());
    ui->proxyPassEdit->setText(s->get("ProxyPass").toString());

    m_concurrentDownloadsSpin->setValue(s->get("NumberOfConcurrentDownloads").toInt());
    m_concurrentTasksSpin->setValue(s->get("NumberOfConcurrentTasks").toInt());
    m_retriesSpin->setValue(s->get("NumberOfManualRetries").toInt());
    m_timeoutSpin->setValue(s->get("RequestTimeout").toInt());
}

void ProxyPage::retranslate()
{
    ui->retranslateUi(this);
}
