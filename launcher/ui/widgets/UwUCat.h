// SPDX-License-Identifier: GPL-3.0-only
/*
 *  UwUs Launcher - gatito decorativo dibujado con QPainter (gato gris durmiendo, estrellas celestes).
 */
#pragma once

#include <QColor>
#include <QPainter>
#include <QPainterPath>
#include <QPixmap>
#include <QPointF>
#include <QPolygonF>
#include <QRectF>
#include <QSize>
#include <QString>
#include <QWidget>
#include <QtGlobal>

namespace UwUCat {

// Dibuja una estrella de cuatro puntas centrada en c con radio r.
inline void paintSparkle(QPainter& p, const QPointF& c, qreal r)
{
    QPolygonF star;
    star << QPointF(c.x(), c.y() - r) << QPointF(c.x() + r * 0.25, c.y() - r * 0.25) << QPointF(c.x() + r, c.y())
         << QPointF(c.x() + r * 0.25, c.y() + r * 0.25) << QPointF(c.x(), c.y() + r) << QPointF(c.x() - r * 0.25, c.y() + r * 0.25)
         << QPointF(c.x() - r, c.y()) << QPointF(c.x() - r * 0.25, c.y() - r * 0.25);
    p.drawPolygon(star);
}

// Dibuja un gatito durmiendo dentro de rect (proporcion 64x36).
inline void paint(QPainter& p, const QRectF& rect)
{
    const QColor fur(138, 151, 171);
    const QColor furDark(58, 74, 99);
    const QColor sky(159, 211, 230);

    p.save();
    p.setRenderHint(QPainter::Antialiasing, true);
    p.translate(rect.topLeft());
    const qreal scale = qMin(rect.width() / 64.0, rect.height() / 36.0);
    p.scale(scale, scale);

    // cola enroscada
    QPainterPath tail;
    tail.moveTo(8, 30);
    tail.cubicTo(-2, 30, -2, 20, 6, 21);
    p.setPen(QPen(furDark, 4.5, Qt::SolidLine, Qt::RoundCap));
    p.setBrush(Qt::NoBrush);
    p.drawPath(tail);
    p.setPen(QPen(fur, 3, Qt::SolidLine, Qt::RoundCap));
    p.drawPath(tail);

    // cuerpo y cabeza
    p.setPen(QPen(furDark, 1.2));
    p.setBrush(fur);
    p.drawEllipse(QRectF(5, 17, 44, 17));

    QPolygonF earLeft;
    earLeft << QPointF(41.5, 20) << QPointF(42.5, 8) << QPointF(50, 16);
    QPolygonF earRight;
    earRight << QPointF(50, 16) << QPointF(57.5, 8) << QPointF(58.5, 20);
    p.drawPolygon(earLeft);
    p.drawPolygon(earRight);
    p.drawEllipse(QRectF(40, 14, 20, 19));

    // ojos cerrados y naricita
    p.setBrush(Qt::NoBrush);
    p.setPen(QPen(furDark, 1.4, Qt::SolidLine, Qt::RoundCap));
    p.drawArc(QRectF(43.5, 21.5, 5, 4), 180 * 16, 180 * 16);
    p.drawArc(QRectF(51.5, 21.5, 5, 4), 180 * 16, 180 * 16);
    p.setPen(Qt::NoPen);
    p.setBrush(sky);
    p.drawEllipse(QRectF(49, 26, 2, 1.6));

    // estrellitas celestes
    paintSparkle(p, QPointF(18, 7), 3.2);
    paintSparkle(p, QPointF(30, 12), 2.0);
    paintSparkle(p, QPointF(60, 3.5), 2.2);

    p.restore();
}

// Pinta un estado vacio: gatito centrado encima de un texto corto en gris, dentro de bounds.
inline void paintEmptyState(QPainter& p, const QRect& bounds, const QString& text, const QColor& textColor)
{
    p.save();
    p.setRenderHint(QPainter::Antialiasing, true);
    const QRect inner = bounds.adjusted(10, 10, -10, -10);
    const QRect textBounds = p.fontMetrics().boundingRect(inner, Qt::AlignHCenter | Qt::TextWordWrap, text);
    QRect textRect = textBounds;
    textRect.moveCenter(bounds.center());
    const QRect catRect(textRect.center().x() - 32, textRect.top() - 44, 64, 36);
    if (catRect.top() >= 0) {
        paint(p, QRectF(catRect));
    }
    p.setPen(textColor);
    p.drawText(textRect, Qt::AlignHCenter | Qt::TextWordWrap, text);
    p.restore();
}

// Devuelve el gatito como pixmap de size (con soporte de pantallas de alta densidad).
inline QPixmap pixmap(const QSize& size, qreal devicePixelRatio = 1.0)
{
    QPixmap pm(QSize(qRound(size.width() * devicePixelRatio), qRound(size.height() * devicePixelRatio)));
    pm.setDevicePixelRatio(devicePixelRatio);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    paint(p, QRectF(QPointF(0, 0), QSizeF(size)));
    p.end();
    return pm;
}

}  // namespace UwUCat

// Widget decorativo con el gatito; no interfiere con el raton.
class UwUCatWidget : public QWidget {
   public:
    explicit UwUCatWidget(QWidget* parent = nullptr) : QWidget(parent)
    {
        setFixedSize(64, 36);
        setAttribute(Qt::WA_TransparentForMouseEvents, true);
        setFocusPolicy(Qt::NoFocus);
    }

   protected:
    void paintEvent(QPaintEvent* /*event*/) override
    {
        QPainter p(this);
        UwUCat::paint(p, QRectF(rect()));
    }
};
