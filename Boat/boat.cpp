#include "boat.h"
#include <QPainterPath>
#include "factory.h"

static shapeRegister registerModule("Boat", [](const params& p){
    return std::make_unique<Boat>(p);
});

Boat::Boat():
    Move() {}

Boat::Boat(const params &p):
    Move(p["end"].value<QPointF>().x(),
        p["end"].value<QPointF>().y())
{
    m_brush = p["brush"].value<QBrush>();
}

void Boat::draw(QPainter *painter) const
{
    painter->save();

    // Перемещаем кисть в начальную точку
    painter->translate(m_x, m_y);
    painter->setRenderHint(QPainter::Antialiasing);

    // --- КОРПУС (Нижняя часть) ---
    painter->setPen(QPen(Qt::black, 2));
    painter->setBrush(m_brush); // Используем основной цвет из настроек

    QPainterPath hull;
    hull.moveTo(0, 0);          // Корма (левый верхний угол палубы)
    hull.lineTo(100, 0);        // Нос (начало заострения)
    hull.lineTo(130, 20);       // Самый кончик носа
    hull.lineTo(110, 40);       // Нижняя часть носа
    hull.lineTo(0, 40);         // Днище
    hull.closeSubpath();
    painter->drawPath(hull);

    // --- КАБИНА (Верхняя часть катера) ---
    painter->setBrush(Qt::white);
    QPainterPath cabin;
    cabin.moveTo(20, 0);        // Начало кабины
    cabin.lineTo(30, -20);      // Подъем лобового стекла
    cabin.lineTo(80, -20);      // Крыша
    cabin.lineTo(90, 0);        // Спуск к палубе
    cabin.closeSubpath();
    painter->drawPath(cabin);

    // --- СТЕКЛО ---
    painter->setBrush(QColor(135, 206, 250, 200)); // Полупрозрачное голубое
    QPolygonF window;
    window << QPointF(35, -15) << QPointF(75, -15)
           << QPointF(82, -3) << QPointF(30, -3);
    painter->drawPolygon(window);

    // --- ДЕТАЛИ: Иллюминаторы ---
    painter->setBrush(Qt::white);
    painter->drawEllipse(20, 15, 10, 10);
    painter->drawEllipse(45, 15, 10, 10);
    painter->drawEllipse(70, 15, 10, 10);

    // --- ДЕТАЛИ: Спасательный круг ---
    painter->setPen(QPen(Qt::red, 2));
    painter->setBrush(Qt::white);
    painter->drawEllipse(100, 15, 12, 12);
    // Маленькая точка в центре круга
    painter->setBrush(Qt::red);
    painter->drawEllipse(104, 19, 4, 4);

    // --- ДЕТАЛИ: Антенна ---
    painter->setPen(QPen(Qt::black, 1));
    painter->drawLine(40, -20, 35, -35);

    painter->restore();
}

params Boat::getSerializeMap() const
{
    params p;
    p["mode"] = getType();
    p["end"] = QPointF(m_x, m_y);
    p["brush"] = m_brush;
    p["speed"] = m_speed;
    return p;
}
