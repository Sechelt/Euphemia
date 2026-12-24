/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "PALine.h"

#include <SSettings.h>

#include "PAPaint.h"

#define PALineBegin 0
#define PALineMove 1
#define PALineEnd 2

PALine::PALine( PAPaint *pLayer )
    : PATool( pLayer )
{
    pSettingLine = g_SSettings->getSetting( "LSLine" ); Q_ASSERT( pSettingLine );
    slotRefreshLine();
    connect( pSettingLine, SIGNAL(signalChanged()), SLOT(slotRefreshLine()) );
}

PALine::~PALine()
{
    doCancel();
}

/*!
 * \brief Return a copy of the CURRENT SHAPE.
 *  
 * This is done by getting doPaint to draw on an empty, temp, canvas and then 
 * copying from that canvas. 
 *  
 * \author pharvey (2/6/23)
 * 
 * \return QImage 
 */
QImage PALine::getCopy()
{
    QRectF r;
    r.setTopLeft( lineEnds.pointBegin );
    r.setBottomRight( lineEnds.pointEnd );

    QImage image( pLayer->getImageRef()->size(), QImage::Format_ARGB32 );
    image.fill( Qt::transparent );
    QPainter painter( &image );
    painter.setRenderHint( QPainter::Antialiasing, nAntialiasing );    
    painter.setRenderHint( QPainter::TextAntialiasing, nTextAntialiasing );    
    painter.setRenderHint( QPainter::SmoothPixmapTransform, nSmoothPixmapTransform );    
    painter.setRenderHint( QPainter::LosslessImageRendering, nLosslessImageRendering );    
    doPaint( &painter );

    return image.copy( r.toRect() );
}

void PALine::doDoubleClick( PMouseEvent *pEvent )
{ 
    Q_UNUSED( pEvent );
}

void PALine::doPress( PMouseEvent *pEvent )
{
    if ( pEvent->button() != Qt::LeftButton ) return;

    switch ( nState )
    {
    case StateIdle:
        doDrawState( pEvent->pos() );
        break;
    case StateDraw:
        break;
    case StateManipulate:
        pHandle = getHandle( pEvent->pos() );
        if ( !pHandle ) doCommit();
        break;
    }
}


void PALine::doMove( PMouseEvent *pEvent ) 
{
    switch ( nState )
    {
    case StateIdle:
        break;
    case StateDraw:
        {
            lineEnds.pointEnd = pEvent->pos();
            update();
        }
        break;
    case StateManipulate:
        if ( pHandle ) doMoveHandle( pEvent->pos() );
        break;
    }
}

void PALine::doRelease( PMouseEvent *pEvent )
{
    Q_UNUSED( pEvent );

    if ( pEvent->button() != Qt::LeftButton ) return;

    switch ( nState )
    {
    case StateIdle:
        break;
    case StateDraw:
        if ( bAutoCommit ) return doCommit();
        doManipulateState();
        break;
    case StateManipulate:
        pHandle = nullptr;
        break;
    }
}

void PALine::doCommit()
{
    Q_ASSERT( nState == StateDraw || nState == StateManipulate );

    emit signalPreCommit();

    QPainter painter( pLayer->getImageRef());
    painter.setRenderHint( QPainter::Antialiasing, nAntialiasing );    
    painter.setRenderHint( QPainter::TextAntialiasing, nTextAntialiasing );    
    painter.setRenderHint( QPainter::SmoothPixmapTransform, nSmoothPixmapTransform );    
    painter.setRenderHint( QPainter::LosslessImageRendering, nLosslessImageRendering );    
    doPaint( &painter );

    emit signalCommitted();

    doIdleState();
}

void PALine::doPaint( QPainter *pPainter, bool )
{
    if ( nState == StateIdle ) return;

    // apply context
    pPainter->setPen( pen );
    pPainter->setBrush( brush );
    pPainter->setFont( text.font );
    // paint
    pPainter->drawLine( lineEnds.pointBegin, lineEnds.pointEnd );                         

    // draw line ends (if any)
    doDrawLineEnds( pPainter );
}

void PALine::doDrawLineEnds( QPainter *pPainter )
{
    lineEnds.doDrawLineEnd( pPainter, lineEnds.nBeginStyle, QLineF( lineEnds.pointBegin, lineEnds.pointEnd ) );
    // provide reversed line because doDrawLineEnd always draws at p1
    lineEnds.doDrawLineEnd( pPainter, lineEnds.nEndStyle, QLineF( lineEnds.pointEnd, lineEnds.pointBegin ) );
}

void PALine::doDrawState( const QPointF &point )
{
    Q_ASSERT( nState == StateIdle );
    lineEnds.pointBegin = lineEnds.pointEnd = point;
    nState = StateDraw;
    update();
    emit signalChanged();
}

void PALine::doManipulateState()
{
    Q_ASSERT( nState == StateDraw );
    doCreateHandles();
    nState = StateManipulate;
    emit signalChanged();
}

void PALine::doIdleState()
{
    Q_ASSERT( nState == StateDraw || nState == StateManipulate );

    if ( nState == StateDraw )
    {
        nState = StateIdle;
    }
    else if ( nState == StateManipulate )
    {
        doDeleteHandles();
        nState = StateIdle;
    }
    update();
    emit signalChanged();
}

void PALine::doCreateHandles()
{
    Q_ASSERT( vectorHandles.count() == 0 );

    // their parent will be the viewport so...
    QPointF pointViewBegin   = pLayerView->mapFromScene( lineEnds.pointBegin );
    QPointF pointViewEnd     = pLayerView->mapFromScene( lineEnds.pointEnd );

    // Order matters when handles share a position. Last handle will be found first.
    LHandle *pHandle;

    // PALineBegin
    pHandle = new LHandle( this, pLayerView, LHandle::TypeMovePoint, pointViewBegin );
    vectorHandles.append( pHandle );
    pHandle->show();

    // PALineMove
    QRectF r;
    r.setTopLeft( pointViewBegin );
    r.setBottomRight( pointViewEnd );
    r = r.normalized();

    pHandle = new LHandle( this, pLayerView, LHandle::FunctionMove, r.center() );
    vectorHandles.append( pHandle );
    pHandle->show();

    // PALineEnd
    pHandle = new LHandle( this, pLayerView, LHandle::TypeMovePoint, pointViewEnd );
    vectorHandles.append( pHandle );
    pHandle->show();
}

void PALine::doSyncHandles()
{
    QRectF rectView = pLayerView->mapFromScene( QRectF( lineEnds.pointBegin, lineEnds.pointEnd ).normalized() ).boundingRect();

    vectorHandles[PALineBegin]->setCenter( rectView.topLeft() );
    vectorHandles[PALineMove]->setCenter( rectView.center() );
    vectorHandles[PALineEnd]->setCenter( rectView.bottomRight() );
}

void PALine::doMoveHandle( const QPointF &pointPos )
{
    Q_ASSERT( pHandle );

    // adjust our geometry
    if ( pHandle == vectorHandles[PALineBegin] )
    {
        // move the begin 
        lineEnds.pointBegin = pointPos;
    }
    else if ( pHandle == vectorHandles[PALineMove] )
    {
        // get diff
        QRectF r( lineEnds.pointBegin, lineEnds.pointEnd );
        r = r.normalized();
        QPointF pointDiff = pointPos - r.center();
        // update points
        lineEnds.pointBegin += pointDiff;
        lineEnds.pointEnd += pointDiff;
    }
    else if ( pHandle == vectorHandles[PALineEnd] )
    {
        // move the end 
        lineEnds.pointEnd = pointPos;
    }

    // adjust handles
    QPointF  pointViewBegin  = pLayerView->mapFromScene( lineEnds.pointBegin );
    QPointF  pointViewPos    = pLayerView->mapFromScene( pointPos );
    QPointF  pointViewEnd    = pLayerView->mapFromScene( lineEnds.pointEnd );

    if ( pHandle == vectorHandles[PALineBegin] )
    {
        pHandle->setCenter( pointViewBegin );
        // get center
        QRectF r;
        r.setTopLeft( pointViewBegin );
        r.setBottomRight( pointViewEnd );
        // adjust move handle
        vectorHandles[PALineMove]->setCenter( r.center() );
    }
    else if ( pHandle == vectorHandles[PALineMove] )
    {
        vectorHandles[PALineBegin]->setCenter( pointViewBegin );
        vectorHandles[PALineMove]->setCenter( pointViewPos );
        vectorHandles[PALineEnd]->setCenter( pointViewEnd );
    }
    else if ( pHandle == vectorHandles[PALineEnd] )
    {
        pHandle->setCenter( pointViewEnd );
        // get center
        QRectF r;
        r.setTopLeft( pointViewBegin );
        r.setBottomRight( pointViewEnd );
        // adjust move handle
        vectorHandles[PALineMove]->setCenter( r.center() );
    }
    update();
}

void PALine::slotRefreshLine()
{
    lineEnds.nBeginStyle = LLineEnds::LineEndStyles(pSettingLine->property( "BeginStyle" ).toInt());
    lineEnds.nBeginSize  = pSettingLine->property( "BeginSize" ).toReal();

    lineEnds.nEndStyle = LLineEnds::LineEndStyles(pSettingLine->property( "EndStyle" ).toInt());
    lineEnds.nEndSize  = pSettingLine->property( "EndSize" ).toReal();

    update();
}

