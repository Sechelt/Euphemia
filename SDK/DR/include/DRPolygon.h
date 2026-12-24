/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_DRPolygon
#define H_DRPolygon

#include "DRPolyline.h"

class DRPolygon : public DRPolyline
{
    Q_OBJECT
public:
    DRPolygon( DRDraw *pCanvas, const QPointF &pointPos = QPointF() );

    virtual QPixmap getIcon() override;

protected:
    virtual void doDraw( QPainter * ) override;
};

#endif
