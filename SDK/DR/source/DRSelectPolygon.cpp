/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "DRSelectPolygon.h"

#include <LGraphicsObject.h>
#include <LGraphicsScene.h>
#include <LGraphicsView.h>

#include "DRDraw.h"

DRSelectPolygon::DRSelectPolygon( DRDraw *pCanvas, const QPointF &pointPos )
    : DRPolygon( pCanvas, pointPos )
{
    bSelectable = false;
}

QPixmap DRSelectPolygon::getIcon()
{
    return QPixmap( ":DR/SelectPolygon" );
}

void DRSelectPolygon::doMove( LHandle *pHandle, const QPointF &point )
{
    // QPointF pointDiff = point - boundingRect().center();
    QPointF pointDiff = point - getView()->mapToScene( pHandle->getCenter().toPoint() );

    // move self
    DRPolygon::doMove( pHandle, point );
    if ( bInit ) return;

    QVector<DRObject *> vectorSelected = pLayer->getSelected();

    // move selected objects
    if ( pHandle->getType() == LHandle::FunctionMove ) 
    {
        foreach( DRObject *pObject, vectorSelected )
        {
            if ( pObject != this ) pObject->doMoveBy( pointDiff );
        }
        return;
    }
}

void DRSelectPolygon::doDraw( QPainter *pPainter )
{
    if ( bInit )
    {
        // draw the polygon with proposed line segment
        QPolygonF poly = polygon;
        poly.append( pointMouse );

        // temp outline of area
        pPainter->setPen( QPen( Qt::white ) );
        pPainter->drawPolygon( poly );                         

        pPainter->setPen( QPen( Qt::DashLine ) );
        pPainter->drawPolygon( poly );                         
    }
    else
    {
        // draw the polygon
        pPainter->setPen( QPen( Qt::green ) );
        pPainter->drawPolygon( polygon );                         

        pPainter->setPen( QPen( Qt::DashLine ) );
        pPainter->drawPolygon( polygon );                         
    }
}

void DRSelectPolygon::doConnectSettings()
{
}

void DRSelectPolygon::doDisconnectSettings()
{
}



