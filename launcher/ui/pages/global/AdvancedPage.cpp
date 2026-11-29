// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - página "Avanzado" de los ajustes
 *
 *  Una advertencia arriba y debajo secciones plegables, todas cerradas al abrir la página:
 *  Java avanzado, comandos personalizados, variables de entorno, compatibilidad, consola del launcher,
 *  servicios y APIs, y herramientas externas.
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#include "AdvancedPage.h"

#include <QCheckBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QScrollArea>
#include <QSpinBox>

#include "Application.h"
#include "BuildConfig.h"
#include "JavaCommon.h"
#include "Json.h"
#include "settings/SettingsObject.h"
#include "ui/pages/global/APIPage.h"
#include "ui/pages/global/ExternalToolsPage.h"
#include "ui/widgets/CustomCommands.h"
#include "ui/widgets/EnvironmentVariables.h"
#include "ui/widgets/SettingsUi.h"

AdvancedPage::AdvancedPage(QWidget* parent) : QWidget(parent)
{
    setObjectName(QStringLiteral("advancedPage"));
    auto* layout = SettingsUi::makeScrollPage(this);
    auto s = APPLICATION->settings();

    auto* warning = new QLabel(tr("<span style=\"color:#ffd38f;\">Opciones técnicas. Cámbialas solo si sabes lo que haces o si te lo "
                                  "pide alguien que te ayuda con un error.</span>"),
                               this);
    warning->setWordWrap(true);
    warning->setContentsMargins(0, 0, 0, 8);
    layout->addWidget(warning);

    // Java avanzado
    {
        auto* section = new SettingsUi::CollapsibleSection(tr("Java avanzado"), this);
        auto* content = section->contentLayout();
        content->addWidget(new QLabel(tr("Argumentos de la JVM:"), section));
        m_jvmArgsEdit = new QPlainTextEdit(section);
        m_jvmArgsEdit->setMaximumHeight(90);
        m_jvmArgsEdit->setPlainText(s->get("JvmArgs").toString());
        content->addWidget(m_jvmArgsEdit);
        content->addWidget(
            SettingsUi::hint(tr("Se añaden al arrancar Java. La memoria no va aquí: se ajusta en la página Java y memoria.")));

        m_permGenSpin = new QSpinBox(section);
        m_permGenSpin->setRange(4, 1048576);
        m_permGenSpin->setSingleStep(8);
        m_permGenSpin->setSuffix(tr(" MiB"));
        m_permGenSpin->setValue(s->get("PermGen").toInt());
        auto* permRow = new QHBoxLayout;
        permRow->addWidget(new QLabel(tr("PermGen:"), section));
        permRow->addWidget(m_permGenSpin);
        permRow->addStretch();
        content->addSpacing(6);
        content->addLayout(permRow);
        content->addWidget(SettingsUi::hint(tr("Solo se usa con Java 7 o anterior (Minecraft 1.7 o anterior).")));

        m_skipCompatibilityCheck = new QCheckBox(tr("Saltar las comprobaciones de compatibilidad de Java"), section);
        m_skipCompatibilityCheck->setChecked(s->get("IgnoreJavaCompatibility").toBool());
        content->addSpacing(6);
        SettingsUi::addWithHint(content, m_skipCompatibilityCheck,
                                tr("Permite arrancar con una versión de Java que el launcher no considera adecuada."));
        m_skipWizardCheck = new QCheckBox(tr("No mostrar el asistente de Java al iniciar"), section);
        m_skipWizardCheck->setChecked(s->get("IgnoreJavaWizard").toBool());
        content->addWidget(m_skipWizardCheck);
        layout->addWidget(section);
    }

    // Comandos personalizados
    {
        auto* section = new SettingsUi::CollapsibleSection(tr("Comandos personalizados"), this);
        m_customCommands = new CustomCommands(section);
        m_customCommands->initialize(false, true, s->get("PreLaunchCommand").toString(), s->get("WrapperCommand").toString(),
                                     s->get("PostExitCommand").toString());
        section->contentLayout()->addWidget(m_customCommands);
        layout->addWidget(section);
    }

    // Variables de entorno
    {
        auto* section = new SettingsUi::CollapsibleSection(tr("Variables de entorno"), this);
        m_environmentVariables = new EnvironmentVariables(section);
        m_environmentVariables->initialize(false, true, Json::toMap(s->get("Env").toString()));
        m_environmentVariables->setMinimumHeight(220);
        section->contentLayout()->addWidget(m_environmentVariables);
        layout->addWidget(section);
    }

    // Compatibilidad
    {
        auto* section = new SettingsUi::CollapsibleSection(tr("Compatibilidad"), this);
        auto* content = section->contentLayout();

        m_onlineFixesCheck = new QCheckBox(tr("Arreglos online para versiones antiguas (experimental)"), section);
        m_onlineFixesCheck->setChecked(s->get("OnlineFixes").toBool());
        SettingsUi::addWithHint(content, m_onlineFixesCheck,
                                tr("Hace que funcionen skins, sonidos y servidores en versiones antiguas cuyos servicios ya no existen."));

        auto* form = new QFormLayout;
        m_nativeGLFWCheck = new QCheckBox(tr("Usar el GLFW del sistema"), section);
        m_nativeGLFWCheck->setChecked(s->get("UseNativeGLFW").toBool());
        m_glfwPathEdit = new QLineEdit(s->get("CustomGLFWPath").toString().trimmed(), section);
        m_nativeOpenALCheck = new QCheckBox(tr("Usar el OpenAL del sistema"), section);
        m_nativeOpenALCheck->setChecked(s->get("UseNativeOpenAL").toBool());
        m_openALPathEdit = new QLineEdit(s->get("CustomOpenALPath").toString().trimmed(), section);
#ifdef Q_OS_LINUX
        m_glfwPathEdit->setPlaceholderText(APPLICATION->m_detectedGLFWPath);
        m_openALPathEdit->setPlaceholderText(APPLICATION->m_detectedOpenALPath);
#else
        m_glfwPathEdit->setPlaceholderText(tr("Ruta al archivo de la librería %1").arg(BuildConfig.GLFW_LIBRARY_NAME));
        m_openALPathEdit->setPlaceholderText(tr("Ruta al archivo de la librería %1").arg(BuildConfig.OPENAL_LIBRARY_NAME));
#endif
        m_glfwPathEdit->setEnabled(m_nativeGLFWCheck->isChecked());
        m_openALPathEdit->setEnabled(m_nativeOpenALCheck->isChecked());
        connect(m_nativeGLFWCheck, &QCheckBox::toggled, m_glfwPathEdit, &QWidget::setEnabled);
        connect(m_nativeOpenALCheck, &QCheckBox::toggled, m_openALPathEdit, &QWidget::setEnabled);
        form->addRow(m_nativeGLFWCheck, m_glfwPathEdit);
        form->addRow(m_nativeOpenALCheck, m_openALPathEdit);
        content->addSpacing(4);
        content->addLayout(form);
        content->addWidget(SettingsUi::hint(tr("Solo si el juego no arranca con las librerías que trae Minecraft.")));

        m_gamemodeCheck = new QCheckBox(tr("Activar GameMode de Feral"), section);
        m_mangoHudCheck = new QCheckBox(tr("Activar MangoHud"), section);
        m_discreteGpuCheck = new QCheckBox(tr("Usar la tarjeta gráfica dedicada"), section);
        m_zinkCheck = new QCheckBox(tr("Usar Zink (OpenGL sobre Vulkan)"), section);
        m_gamemodeCheck->setChecked(s->get("EnableFeralGamemode").toBool());
        m_mangoHudCheck->setChecked(s->get("EnableMangoHud").toBool());
        m_discreteGpuCheck->setChecked(s->get("UseDiscreteGpu").toBool());
        m_zinkCheck->setChecked(s->get("UseZink").toBool());
#if defined(Q_OS_LINUX)
        content->addSpacing(6);
        content->addWidget(m_gamemodeCheck);
        content->addWidget(m_mangoHudCheck);
        content->addWidget(m_discreteGpuCheck);
        content->addWidget(m_zinkCheck);
        if (!(APPLICATION->capabilities() & Application::SupportsGameMode)) {
            m_gamemodeCheck->setDisabled(true);
            m_gamemodeCheck->setToolTip(tr("No se encontró GameMode de Feral Interactive en el sistema."));
        }
        if (!(APPLICATION->capabilities() & Application::SupportsMangoHud)) {
            m_mangoHudCheck->setDisabled(true);
            m_mangoHudCheck->setToolTip(tr("No se encontró MangoHud en el sistema."));
        }
#else
        // Solo existen en Linux: se crean para conservar su valor al guardar, pero no se muestran.
        for (auto* check : { m_gamemodeCheck, m_mangoHudCheck, m_discreteGpuCheck, m_zinkCheck })
            check->hide();
#endif
        layout->addWidget(section);
    }

    // Consola del launcher
    {
        auto* section = new SettingsUi::CollapsibleSection(tr("Consola del launcher"), this);
        auto* content = section->contentLayout();
        m_consoleMaxLinesSpin = new QSpinBox(section);
        m_consoleMaxLinesSpin->setRange(10000, 1000000);
        m_consoleMaxLinesSpin->setSingleStep(10000);
        m_consoleMaxLinesSpin->setSuffix(tr(" líneas"));
        m_consoleMaxLinesSpin->setValue(s->get("ConsoleMaxLines").toInt());
        auto* row = new QHBoxLayout;
        row->addWidget(new QLabel(tr("Límite de líneas del registro:"), section));
        row->addWidget(m_consoleMaxLinesSpin);
        row->addStretch();
        content->addLayout(row);
        m_consoleOverflowStopCheck = new QCheckBox(tr("Dejar de registrar si se supera el límite"), section);
        m_consoleOverflowStopCheck->setChecked(s->get("ConsoleOverflowStop").toBool());
        SettingsUi::addWithHint(content, m_consoleOverflowStopCheck,
                                tr("Si está desactivado, se borran las líneas más antiguas para dejar sitio a las nuevas."));
        layout->addWidget(section);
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
            inner->show();
        }
    }
    if (auto* basePage = dynamic_cast<BasePage*>(page))
        m_embeddedPages.append(basePage);
}

bool AdvancedPage::apply()
{
    auto s = APPLICATION->settings();

    // Java avanzado
    s->set("JvmArgs", m_jvmArgsEdit->toPlainText().replace('\n', ' '));
    s->set("PermGen", m_permGenSpin->value());
    s->set("IgnoreJavaCompatibility", m_skipCompatibilityCheck->isChecked());
    s->set("IgnoreJavaWizard", m_skipWizardCheck->isChecked());
    JavaCommon::checkJVMArgs(s->get("JvmArgs").toString(), this);

    // Comandos y variables
    s->set("PreLaunchCommand", m_customCommands->prelaunchCommand());
    s->set("WrapperCommand", m_customCommands->wrapperCommand());
    s->set("PostExitCommand", m_customCommands->postexitCommand());
    s->set("Env", Json::fromMap(m_environmentVariables->value()));

    // Compatibilidad
    s->set("OnlineFixes", m_onlineFixesCheck->isChecked());
    s->set("UseNativeGLFW", m_nativeGLFWCheck->isChecked());
    s->set("CustomGLFWPath", m_glfwPathEdit->text());
    s->set("UseNativeOpenAL", m_nativeOpenALCheck->isChecked());
    s->set("CustomOpenALPath", m_openALPathEdit->text());
    s->set("EnableFeralGamemode", m_gamemodeCheck->isChecked());
    s->set("EnableMangoHud", m_mangoHudCheck->isChecked());
    s->set("UseDiscreteGpu", m_discreteGpuCheck->isChecked());
    s->set("UseZink", m_zinkCheck->isChecked());

    // Consola del launcher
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
    m_customCommands->retranslate();
    m_environmentVariables->retranslate();
    for (auto* page : m_embeddedPages)
        page->retranslate();
}
