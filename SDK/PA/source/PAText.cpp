/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "PAText.h"

// #include <SSettings.h>

#include "PAPaint.h"

PAText::PAText( PAPaint *pLayer )
    : PARectangle( pLayer )
{
    // set these here; do not adopt from settings
    // this is overriding PARectangle behaviour
    bBind       = false;
    nSizeMode   = Qt::RelativeSize;
    nXRadius    = 0;
    nYRadius    = 0;
}

// this removes the auto commit
void PAText::doRelease( PMouseEvent *pEvent )
{
    Q_UNUSED( pEvent );

    if ( pEvent->button() != Qt::LeftButton ) return;

    switch ( nState )
    {
    case StateIdle:
        break;
    case StateDraw:
        doManipulateState();
        break;
    case StateManipulate:
        pHandle = nullptr;
        break;
    }
}

// paint - but without the rect
void PAText::doCommit()
{
    Q_ASSERT( nState == StateDraw || nState == StateManipulate );

    emit signalPreCommit();

    QPainter painter( pLayer->getImageRef());
    painter.setRenderHint( QPainter::Antialiasing, nAntialiasing );    
    painter.setRenderHint( QPainter::TextAntialiasing, nTextAntialiasing );    
    painter.setRenderHint( QPainter::SmoothPixmapTransform, nSmoothPixmapTransform );    
    painter.setRenderHint( QPainter::LosslessImageRendering, nLosslessImageRendering );    

    doPaintText( &painter );

    emit signalCommitted();

    //
    doIdleState();
}

void PAText::doPaint( QPainter *pPainter, bool )
{
    if ( nState == StateIdle ) return;

    // temp outline of rect area
    {
        pPainter->setPen( QPen( Qt::white ) );
        pPainter->drawRect( r.normalized() );                         

        pPainter->setPen( QPen( Qt::DashLine ) );
        pPainter->drawRect( r.normalized() );                         
    }

    doPaintText( pPainter );
}

void PAText::slotRefreshRectangle()
{
    // noop as we do not care about changing LSRectangle stuff

}

