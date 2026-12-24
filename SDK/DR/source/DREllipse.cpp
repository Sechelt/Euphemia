/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "DREllipse.h"

#include <LGraphicsObject.h>
#include <LGraphicsScene.h>
#include <LGraphicsView.h>

#include "DRDraw.h"

DREllipse::DREllipse( DRDraw *pCanvas, const QPointF &pointPos )
    : DRRectangleBase( pCanvas, pointPos )
{
    pSettingEllipse = (LSEllipse*)g_SSettings->getSetting( "LSEllipse" ); Q_ASSERT( pSettingEllipse );
    slotRefreshEllipse();
}

QPixmap DREllipse::getIcon()
{
    return QPixmap( ":DR/Ellipse" );
}

void DREllipse::doDraw( QPainter *pPainter )
{
    // apply context
    pPainter->setPen( pen );
    pPainter->setBrush( brush );

    // draw shape
    pPainter->drawEllipse( r );                         
    doDrawText( pPainter );

    // draw outline as selected
    if ( nSelectionState == SelectionStateMinimal )
    {
        pPainter->setBrush( Qt::NoBrush );
        pPainter->setPen( QPen( Qt::white ) );
        pPainter->drawEllipse( r );                         

        pPainter->setPen( QPen( Qt::DashLine ) );
        pPainter->drawEllipse( r );                         
    }
}

void DREllipse::doConnectSettings()
{
    DRObject::doConnectSettings();
    pSettingEllipse->setSelected( bBind );
    connect( pSettingEllipse, SIGNAL(signalChanged()), this, SLOT(slotRefreshEllipse()) );
}

void DREllipse::doDisconnectSettings()
{
    DRObject::doDisconnectSettings();
    disconnect( pSettingEllipse, SIGNAL(signalChanged()), this, SLOT(slotRefreshEllipse()) );
}

void DREllipse::slotRefreshRectangle()
{
    // ignore LSRectangle
}

void DREllipse::slotRefreshEllipse()
{
    bBind = pSettingEllipse->property( "bBind" ).toInt();
}

