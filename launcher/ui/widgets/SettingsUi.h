// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - piezas comunes para construir las páginas de ajustes
 *
 *  This program is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, version 3.
 */

#pragma once

#include <QCheckBox>
#include <QFrame>
#include <QLabel>
#include <QScrollArea>
#include <QToolButton>
#include <QVBoxLayout>
#include <QWidget>

namespace SettingsUi {

// Convierte la página en un área con scroll y devuelve el layout vertical donde van los controles.
inline QVBoxLayout* makeScrollPage(QWidget* page)
{
    auto* outer = new QVBoxLayout(page);
    outer->setContentsMargins(0, 0, 0, 0);

    auto* scroll = new QScrollArea(page);
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    outer->addWidget(scroll);

    auto* content = new QWidget(scroll);
    auto* layout = new QVBoxLayout(content);
    layout->setSpacing(6);
    scroll->setWidget(content);
    return layout;
}

// Texto gris pequeño bajo una opción (clase "hint" del tema).
inline QLabel* hint(const QString& text, QWidget* parent = nullptr)
{
    auto* label = new QLabel(text, parent);
    label->setProperty("hint", true);
    label->setWordWrap(true);
    return label;
}

// Título de sección (clase "section" del tema).
inline QLabel* section(const QString& text, QWidget* parent = nullptr)
{
    auto* label = new QLabel(text, parent);
    label->setProperty("section", true);
    return label;
}

// Añade un título de sección con un pequeño margen superior.
inline void addSection(QVBoxLayout* layout, const QString& text, bool first = false)
{
    if (!first)
        layout->addSpacing(10);
    layout->addWidget(section(text));
}

// Añade un widget con una descripción debajo, sangrada para alinearla con el texto de la casilla.
inline void addWithHint(QVBoxLayout* layout, QWidget* widget, const QString& text, int indent = 24)
{
    layout->addWidget(widget);
    auto* label = hint(text);
    label->setContentsMargins(indent, 0, 0, 4);
    layout->addWidget(label);
}

// Sección plegable: una cabecera con flecha que muestra u oculta su contenido.
class CollapsibleSection : public QWidget {
   public:
    explicit CollapsibleSection(const QString& title, QWidget* parent = nullptr) : QWidget(parent)
    {
        auto* layout = new QVBoxLayout(this);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);

        m_header = new QToolButton(this);
        m_header->setText(title);
        m_header->setCheckable(true);
        m_header->setChecked(false);
        m_header->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
        m_header->setArrowType(Qt::RightArrow);
        m_header->setAutoRaise(true);
        m_header->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
        m_header->setProperty("collapsibleHeader", true);
        QFont font = m_header->font();
        font.setBold(true);
        m_header->setFont(font);
        layout->addWidget(m_header);

        m_content = new QWidget(this);
        m_contentLayout = new QVBoxLayout(m_content);
        m_contentLayout->setContentsMargins(22, 4, 0, 10);
        m_content->setVisible(false);
        layout->addWidget(m_content);

        auto* line = new QFrame(this);
        line->setFrameShape(QFrame::HLine);
        line->setFrameShadow(QFrame::Sunken);
        layout->addWidget(line);

        connect(m_header, &QToolButton::toggled, this, [this](bool open) { setExpanded(open); });
    }

    void setExpanded(bool open)
    {
        m_header->blockSignals(true);
        m_header->setChecked(open);
        m_header->blockSignals(false);
        m_header->setArrowType(open ? Qt::DownArrow : Qt::RightArrow);
        m_content->setVisible(open);
    }

    QVBoxLayout* contentLayout() const { return m_contentLayout; }

   private:
    QToolButton* m_header;
    QWidget* m_content;
    QVBoxLayout* m_contentLayout;
};

}  // namespace SettingsUi
