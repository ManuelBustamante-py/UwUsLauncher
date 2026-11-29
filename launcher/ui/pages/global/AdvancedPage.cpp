// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - página "Avanzado" de los ajustes
 *
 *  Una advertencia arriba y debajo secciones plegables, todas cerradas al abrir la página.
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#include "AdvancedPage.h"

#include <QCheckBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QSpinBox>

#include "Application.h"
#include "settings/SettingsObject.h"
#include "ui/pages/global/APIPage.h"
#include "ui/pages/global/ExternalToolsPage.h"
#include "ui/widgets/SettingsUi.h"

AdvancedPage::AdvancedPage(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("advancedPage"));
    auto* layout = SettingsUi::makeScrollPage(this);

    auto* warning = new QLabel(tr("<span style=\"color:#ffd38f;\">Opciones técnicas. Cámbialas solo si sabes lo que haces o si te lo "
                                  "pide alguien que te ayuda con un error.</span>"),
                               this);
    warning->setWordWrap(true);
    warning->setContentsMargins(0, 0, 0, 8);
    layout->addWidget(warning);

    // Consola del launcher
    {
        auto* section = new SettingsUi::CollapsibleSection(tr("Consola del launcher"), this);
        auto* content = section->contentLayout();
        m_consoleMaxLinesSpin = new QSpinBox(section);
        m_consoleMaxLinesSpin->setRange(10000, 1000000);
        m_consoleMaxLinesSpin->setSingleStep(10000);
        m_consoleMaxLinesSpin->setSuffix(tr(" líneas"));
        auto* row = new QHBoxLayout;
        row->addWidget(new QLabel(tr("Límite de líneas del registro:"), section));
        row->addWidget(m_consoleMaxLinesSpin);
        row->addStretch();
        content->addLayout(row);
        m_consoleOverflowStopCheck = new QCheckBox(tr("Dejar de registrar si se supera el límite"), section);
        SettingsUi::addWithHint(content, m_consoleOverflowStopCheck,
                                tr("Si está desactivado, se borran las líneas más antiguas para dejar sitio a las nuevas."));
        layout->addWidget(section);

        auto s = APPLICATION->settings();
        m_consoleMaxLinesSpin->setValue(s->get("ConsoleMaxLines").toInt());
        m_consoleOverflowStopCheck->setChecked(s->get("ConsoleOverflowStop").toBool());
    }

    // Servicios y APIs
    {
        auto* section = new SettingsUi::CollapsibleSection(tr("Servicios y APIs"), this);
        embedPage(section->contentLayout(), new APIPage(this));
        layout->addWidget(section);
    }

    // Herramientas externas
    {
        auto* section = new SettingsUi::CollapsibleSection(tr("Herramientas externas"), this);
        embedPage(section->contentLayout(), new ExternalToolsPage(this));
        layout->addWidget(section);
    }

    layout->addStretch();
}

void AdvancedPage::embedPage(QVBoxLayout* target, QWidget* page)
{
    // La página antigua sigue existiendo (oculta) para conservar su lógica de carga y guardado;
    // solo su contenido se mueve a la sección, sin el QScrollArea propio, para no anidar scrolls.
    page->hide();
    if (auto* scroll = page->findChild<QScrollArea*>(QStringLiteral("scrollArea"))) {
        if (QWidget* inner = scroll->takeWidget()) {
            inner->setParent(this);
            target->addWidget(inner);
        }
    }
    if (auto* basePage = dynamic_cast<BasePage*>(page))
        m_embeddedPages.append(basePage);
}

bool AdvancedPage::apply()
{
    auto s = APPLICATION->settings();
    s->set("ConsoleMaxLines", m_consoleMaxLinesSpin->value());
    s->set("ConsoleOverflowStop", m_consoleOverflowStopCheck->isChecked());

    for (auto* page : m_embeddedPages) {
        if (!page->apply())
            return false;
    }
    return true;
}

void AdvancedPage::retranslate()
{
    for (auto* page : m_embeddedPages)
        page->retranslate();
}
