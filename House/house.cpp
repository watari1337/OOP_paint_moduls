#include "house.h"
#include <QPainterPath>
#include "factory.h"

static shapeRegister registerModule("House", [](const params& p){
    return std::make_unique<House>(p);
});

House::House() {}

House::House(const params &p)
{
    m_p1 = p["start"].value<QPointF>();
    m_p2 = p["end"].value<QPointF>();
    m_pen = p["pen"].value<QPen>();
    m_brush = p["brush"].value<QBrush>();
}

void House::draw(QPainter *painter) const
{
    // Calculate dimensions
    qreal x = qMin(m_p1.x(), m_p2.x());
    qreal y = qMin(m_p1.y(), m_p2.y());
    qreal width = qAbs(m_p2.x() - m_p1.x());
    qreal height = qAbs(m_p2.y() - m_p1.y());

    painter->save();
    painter->translate(x, y);
    painter->setRenderHint(QPainter::Antialiasing);

    // --- 1. THE ROOF (Triangle) ---
    // We'll place the roof above the rectangle (from y=0 upwards)
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(QColor(150, 50, 50));

    QPainterPath roof;
    roof.moveTo(0, 0);
    roof.lineTo(width / 2, -height * 0.4); // Top peak (40% of house height)
    roof.lineTo(width, 0);           // Bottom right of roof
    roof.closeSubpath();
    painter->drawPath(roof);

    // --- 2. THE BODY (Main Rect) ---
    painter->setBrush(m_brush);
    painter->drawRect(0, 0, width, height);

    // --- 3. THE WINDOWS (Conditional) ---
    // Only draw windows if the house is larger than 40x40
    if (width > 40 && height > 40) {
        painter->setBrush(QColor(180, 220, 255)); // Light blue

        int windowPadding = 10;
        int windowSize = 15;

        for (int curY = windowPadding; curY + windowSize < height - windowPadding; curY += windowSize + windowPadding) {
            // Loop to draw windows based on available width
            for (int curX = windowPadding; curX + windowSize < width; curX += windowSize + windowPadding) {
                // Draw a window if there's enough vertical space
                painter->drawRect(curX, curY, windowSize, windowSize);
            }
        }
    }

    painter->restore();
}

params House::getSerializeMap() const
{
    params p;
    p["mode"] = getType();
    p["start"] = m_p1;
    p["end"] = m_p2;
    p["brush"] = m_brush;
    p["pen"] = m_pen;
    return p;
}
