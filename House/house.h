#ifndef HOUSE_H
#define HOUSE_H

#include "House_global.h"
#include "shape.h"

class HOUSE_EXPORT House: public shape
{
    Q_OBJECT
    Q_INTERFACES(shape)
    Q_PLUGIN_METADATA(IID "watari.oop/1.0")
public:
    House();
    House(const params& p);

    void draw(QPainter *painter) const override;
    params getSerializeMap() const override;
    QString getType() const override {return "House";};
private:
    QPointF m_p1, m_p2;
    QPen m_pen;
    QBrush m_brush;
};

#endif // HOUSE_H
