/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "DRLine.h"

#include <LGraphicsObject.h>
#include <LGraphicsView.h>

#include "DRDraw.h"

DRLine::DRLine( DRDraw *pCanvas, const QPointF &pointPos )
    : DRObject( pCanvas, pointPos )
{
    nHandlesAlloc = 3;

    if ( pointPos.isNull() )
        lineEnds.pointBegin = lineEnds.pointEnd = QPointF( 0, 0 );
    else
        lineEnds.pointBegin = lineEnds.pointEnd = pointPos;

    pSettingLine = (LSLine*)g_SSettings->getSetting( "LSLine" ); Q_ASSERT( pSettingLine );
    slotRefreshLine();
}

DRLine::~DRLine()
{
}

QPainterPath DRLine::shape() const
{
    QPolygonF polygon;
    polygon << lineEnds.pointBegin << lineEnds.pointEnd;
    // draw our line into a path (perhaps make the path reusable to speed up code in the future)
    QPainterPath path;
    path.addPolygon( polygon );
    // use a stroker to increase the width a bit to make the line easier to click on
    QPainterPathStroker stroker;
    stroker.setWidth( pen.width() + 10 );
    // return the, now slightly fatter, line
    return stroker.createStroke( path );
}

QPixmap DRLine::getIcon()
{
    return QPixmap( ":DR/Line" );
}

/*!
 * \brief Return a copy of the CURRENT SHAPE.
 *  
 * This is done by getting doDraw to draw on an empty, temp, canvas and then 
 * copying from that canvas. 
 *  
 * \author pharvey (2/6/23)
 * 
 * \return QImage 
 */
QImage DRLine::getImage()
{
#ifdef CBD_TODO
printf( "[PAH][%s][%s][%d]\n", __FILE__, __FUNCTION__, __LINE__ );
#endif
/*
    QRect r;                                                              
    r.setTopLeft( pointBegin );                                           
    r.setBottomRight( pointEnd );                                         
                                                                          
    QImage image( pCanvas->getImageRef()->size(), QImage::Format_ARGB32 );
    image.fill( Qt::transparent );                                        
    QPainter painter( &image );                                           
    painter.setRenderHint( QPainter::Antialiasing );                      
    painter.setRenderHint( QPainter::SmoothPixmapTransform );             
    doDraw( &painter );                                                   
                                                                          
    return image.copy( r );                                               
*/
    return QImage();
}

LHandle *DRLine::getGrab( const QPointF &pointPos, bool bSizing )
{
    if ( bSizing ) 
    {
        if ( nSelectionState != SelectionStateStandard ) return nullptr;
        return vectorHandles.at( nIndexHandleEnd );
    }

    return DRObject::getGrab( pointPos ); 
}

void DRLine::doMoveBy( const QPointF &pointOffset )
{
    getGraphics()->doPrepareGeometryChange();
    lineEnds.pointBegin += pointOffset;
    lineEnds.pointEnd += pointOffset;
    if ( vectorHandles.count() ) doSyncHandles();
}

void DRLine::doMove( LHandle *pHandle, const QPointF &pointPos )
{
    Q_ASSERT( pHandle );

    pGraphics->doPrepareGeometryChange();

    // adjust our geometry
    if ( pHandle == vectorHandles[nIndexHandleBegin] )
    {
        // move the begin 
        lineEnds.pointBegin = pointPos;
    }
    else if ( pHandle == vectorHandles[nIndexHandleMove] )
    {
        // get diff
        QRectF r( lineEnds.pointBegin, lineEnds.pointEnd );
        r = r.normalized();
        QPointF pointDiff = pointPos - r.center();
        // update points
        lineEnds.pointBegin += pointDiff;
        lineEnds.pointEnd += pointDiff;
    }
    else if ( pHandle == vectorHandles[nIndexHandleEnd] )
    {
        // move the end 
        lineEnds.pointEnd = pointPos;
    }

    // adjust handles
    QPointF  pointViewBegin  = getView()->mapFromScene( lineEnds.pointBegin );
    QPointF  pointViewPos    = getView()->mapFromScene( pointPos );
    QPointF  pointViewEnd    = getView()->mapFromScene( lineEnds.pointEnd );

    if ( pHandle == vectorHandles[nIndexHandleBegin] )
    {
        pHandle->setCenter( pointViewBegin );
        // get center
        QRectF r;
        r.setTopLeft( pointViewBegin );
        r.setBottomRight( pointViewEnd );
        // adjust move handle
        vectorHandles[nIndexHandleMove]->setCenter( r.center() );
    }
    else if ( pHandle == vectorHandles[nIndexHandleMove] )
    {
        vectorHandles[nIndexHandleBegin]->setCenter( pointViewBegin );
        vectorHandles[nIndexHandleMove]->setCenter( pointViewPos );
        vectorHandles[nIndexHandleEnd]->setCenter( pointViewEnd );
    }
    else if ( pHandle == vectorHandles[nIndexHandleEnd] )
    {
        pHandle->setCenter( pointViewEnd );
        // get center
        QRectF r;
        r.setTopLeft( pointViewBegin );
        r.setBottomRight( pointViewEnd );
        // adjust move handle
        vectorHandles[nIndexHandleMove]->setCenter( r.center() );
    }
    // update();
}

void DRLine::doDrop( LHandle *pHandle, const QPointF &point )
{
    if ( point.isNull() ) return;
    doMove( pHandle, point );
}

QDomElement DRLine::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )
{
    QDomElement domElemThis = DRObject::doSave( pdomDoc, pdomElemParent );

    // begin
    domElemThis.setAttribute( "x1", lineEnds.pointBegin.x() );
    domElemThis.setAttribute( "y1", lineEnds.pointBegin.y() );
    // end
    domElemThis.setAttribute( "x2", lineEnds.pointEnd.x() );
    domElemThis.setAttribute( "y2", lineEnds.pointEnd.y() );
    // line ends
    domElemThis.setAttribute( "BeginStyle", lineEnds.nBeginStyle );
    domElemThis.setAttribute( "EndStyle", lineEnds.nEndStyle );
    domElemThis.setAttribute( "BeginSize", lineEnds.nBeginSize );
    domElemThis.setAttribute( "EndSize", lineEnds.nEndSize );

    return domElemThis;
}

bool DRLine::doLoad( QDomElement *pdomElemThis )
{
    DRObject::doLoad( pdomElemThis );

    // begin
    lineEnds.pointBegin.setX( pdomElemThis->attribute( "x1", "0" ).toDouble() ); 
    lineEnds.pointBegin.setY( pdomElemThis->attribute( "y1", "0" ).toDouble() ); 
    // end
    lineEnds.pointEnd.setX( pdomElemThis->attribute( "x2", "0" ).toDouble() ); 
    lineEnds.pointEnd.setY( pdomElemThis->attribute( "y2", "0" ).toDouble() ); 
    // line-ends
    lineEnds.nBeginStyle = LLineEnds::LineEndStyles(pdomElemThis->attribute( "BeginStyle", QString::number( int(lineEnds.nBeginStyle) ) ).toInt());
    lineEnds.nEndStyle   = LLineEnds::LineEndStyles(pdomElemThis->attribute( "EndStyle", QString::number( int(lineEnds.nEndStyle) ) ).toInt());
    lineEnds.nBeginSize  = pdomElemThis->attribute( "BeginSize", "5" ).toDouble(); 
    lineEnds.nEndSize    = pdomElemThis->attribute( "EndSize", "5" ).toDouble(); 

    return true;
}

void DRLine::doDraw( QPainter *pPainter )
{
    // apply context
    pPainter->setPen( pen );
    pPainter->setBrush( brush );

    // draw shape (could be fat line)
    pPainter->drawLine( lineEnds.pointBegin, lineEnds.pointEnd );                         

    // draw as selected (thin line)
    if ( nSelectionState == SelectionStateMinimal )
    {
        pPainter->setBrush( Qt::NoBrush );
        pPainter->setPen( QPen( Qt::white ) );
        pPainter->drawLine( lineEnds.pointBegin, lineEnds.pointEnd );                         

        pPainter->setPen( QPen( Qt::DashLine ) );
        pPainter->drawLine( lineEnds.pointBegin, lineEnds.pointEnd );                         
    }

    // draw line ends (if any)
    doDrawLineEnds( pPainter );
}

void DRLine::doDrawLineEnds( QPainter *pPainter )
{
    lineEnds.doDrawLineEnd( pPainter, lineEnds.nBeginStyle, QLineF( lineEnds.pointBegin, lineEnds.pointEnd ) );
    // provide reversed line because doDrawLineEnd always draws at p1
    lineEnds.doDrawLineEnd( pPainter, lineEnds.nEndStyle, QLineF( lineEnds.pointEnd, lineEnds.pointBegin ) );
}

void DRLine::doConnectSettings()
{
    DRObject::doConnectSettings();
    pSettingLine->setSelected( lineEnds.nBeginStyle, lineEnds.nEndStyle, lineEnds.nBeginSize, lineEnds.nEndSize );
    connect( pSettingLine, SIGNAL(signalChanged()), this, SLOT(slotRefreshLine()) );
}

void DRLine::doDisconnectSettings()
{
    DRObject::doDisconnectSettings();
    disconnect( pSettingLine, SIGNAL(signalChanged()), this, SLOT(slotRefreshLine()) );
}

void DRLine::doCreateHandlesStandard()
{
    // sanity checks
    Q_ASSERT( nSelectionState == SelectionStateStandard );
    Q_ASSERT( vectorHandles.count() >= 3 );
    LGraphicsView *pView = getView();
    Q_ASSERT( pView );

    QPointF pointViewMove   = pView->mapFromScene( boundingRect().center() );
    QPointF pointViewBegin  = pView->mapFromScene( lineEnds.pointBegin );
    QPointF pointViewEnd    = pView->mapFromScene( lineEnds.pointEnd );

    // Order matters when handles share a position. Last handle will be found first.
    vectorHandles.resize( nHandlesAlloc );
    vectorHandles[nIndexHandleMove] = new LHandle( this, pView, LHandle::FunctionMove, pointViewMove );
    vectorHandles[nIndexHandleBegin]= new LHandle( this, pView, LHandle::TypeMovePoint, pointViewBegin );
    vectorHandles[nIndexHandleEnd]  = new LHandle( this, pView, LHandle::TypeMovePoint, pointViewEnd );

    vectorHandles[nIndexHandleMove]->setToolTip( tr("move") );
    vectorHandles[nIndexHandleBegin]->setToolTip( tr("begin") );
    vectorHandles[nIndexHandleEnd]->setToolTip( tr("end") );

    vectorHandles[nIndexHandleMove]->show();
    vectorHandles[nIndexHandleBegin]->show();
    vectorHandles[nIndexHandleEnd]->show();
}

void DRLine::doSyncHandlesStandard()
{
    // sanity checks
    Q_ASSERT( vectorHandles.count() >= 3 );

    LGraphicsView *pView = getView();
    QPointF pointViewMove   = pView->mapFromScene( boundingRect().center() );
    QPointF pointViewBegin  = pView->mapFromScene( lineEnds.pointBegin );
    QPointF pointViewEnd    = pView->mapFromScene( lineEnds.pointEnd );

    vectorHandles[nIndexHandleMove]->setCenter( pointViewMove );
    vectorHandles[nIndexHandleBegin]->setCenter( pointViewBegin );
    vectorHandles[nIndexHandleEnd]->setCenter( pointViewEnd );
}

void DRLine::slotRefreshLine()
{
    lineEnds.nBeginStyle = LLineEnds::LineEndStyles(pSettingLine->property( "BeginStyle" ).toInt());
    lineEnds.nBeginSize  = pSettingLine->property( "BeginSize" ).toReal();

    lineEnds.nEndStyle = LLineEnds::LineEndStyles(pSettingLine->property( "EndStyle" ).toInt());
    lineEnds.nEndSize  = pSettingLine->property( "EndSize" ).toReal();

    if ( pGraphics ) pGraphics->update();
}


