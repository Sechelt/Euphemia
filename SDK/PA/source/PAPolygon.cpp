/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "PAPolygon.h"

#include "PAPaint.h"

PAPolygon::PAPolygon( PAPaint *pLayer )
    : PAPolyline( pLayer )
{
}

/*!
 * \brief Paint the polygon. 
 *  
 * \author pharvey (2/1/23)
 * 
 * \param pPainter 
 * \param polygon 
 */
void PAPolygon::doPaint( QPainter *pPainter, bool )
{
    if ( nState == StateIdle ) return;

    // apply context
    pPainter->setPen( pen );

    // paint
    if ( nState == StateDraw )
    {
        QPolygonF poly = polygon;
        poly.append( pointMouse );
        pPainter->drawPolygon( poly );                         
    }
    else
    {
        pPainter->drawPolygon( polygon );                         
    }


}


/***************************************************************************************************
 *
 ***************************************************************************************************/
PAPolygonFilled::PAPolygonFilled( PAPaint *pLayer )
    : PAPolygon( pLayer )
{
    pSettingPolygon = g_SSettings->getSetting( "LSPolygon" ); Q_ASSERT( pSettingPolygon );
    slotRefreshPolygon();
    connect( pSettingPolygon, SIGNAL(signalChanged()), SLOT(slotRefreshPolygon()) );
}

void PAPolygonFilled::doPaint( QPainter *pPainter, bool )
{
    if ( nState == StateIdle ) return;

    // apply context
    pPainter->setPen( pen );
    if ( brush.style() == Qt::NoBrush ) brush.setStyle( Qt::SolidPattern );
    pPainter->setBrush( brush );

    // paint
    QPainterPath path;

    if ( nState == StateDraw )
    {
        QPolygonF poly = polygon;
        poly.append( pointMouse );
        path.addPolygon( poly );
        pPainter->drawPolygon( poly, nFillRule );
    }
    else
    {
        path.addPolygon( polygon );
        pPainter->drawPolygon( polygon, nFillRule );
    }

    pPainter->fillPath( path, brush );
}

void PAPolygonFilled::slotRefreshPolygon()
{
    nFillRule = (Qt::FillRule)pSettingPolygon->property( "nFillRule" ).toInt();
}

