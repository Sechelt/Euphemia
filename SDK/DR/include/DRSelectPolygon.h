/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#ifndef H_DRSelectPolygon
#define H_DRSelectPolygon

#include "DRPolygon.h"

class DRSelectPolygon : public DRPolygon
{
    Q_OBJECT
public:
    DRSelectPolygon( DRDraw *pCanvas, const QPointF &pointPos = QPointF() );

    virtual QPixmap getIcon() override;

    virtual void doMove( LHandle *, const QPointF & ) override;

    virtual bool isSelector() override { return true; }

protected:
    virtual void doDraw( QPainter * ) override;
    virtual void doConnectSettings() override;
    virtual void doDisconnectSettings() override;
};

#endif
