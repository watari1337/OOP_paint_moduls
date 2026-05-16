#ifndef BOAT_H
#define BOAT_H

#include "Boat_global.h"
#include "moving.h"

class BOAT_EXPORT Boat: public Move
{
    Q_OBJECT
    Q_INTERFACES(shape)
    Q_PLUGIN_METADATA(IID "watari.oop/1.0")
public:
    Boat();
    Boat(const params& p);

    void draw(QPainter *painter) const override;
    params getSerializeMap() const override;
    QString getType() const override {return "Boat";};
private:
    QPointF m_p1, m_p2;
    QPen m_pen;
    QBrush m_brush;
};

#endif // BOAT_H
