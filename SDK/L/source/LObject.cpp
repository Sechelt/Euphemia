/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "LObject.h"

#include <SSettings.h>

#include "LGraphicsScene.h"
#include "LGraphicsObject.h"
#include "LLayer.h"

LObject::LObject( LLayer *pParent, const QString &stringName )
    : AWObject( pParent, stringName )
{
    // settings...
    // We want to use the single global LSObject - not a local instantiation.
    pSettingObject = (LSObject*)g_SSettings->getSetting( "LSObject" ); Q_ASSERT( pSettingObject );
    slotRefreshRender();
    slotRefreshPen();
    slotRefreshBrush();
    slotRefreshTextFormat();
    slotRefreshTextContent();
}

LObject::~LObject()
{
    if ( pGraphics ) doGraphicsDelete();
}

QRectF LObject::boundingRect() const
{
    return shape().boundingRect();
}

void LObject::setPen( const QPen &t )
{
    if ( pen == t ) return;
    pen = t;
    if ( g_Transaction->isLoad() ) return;
    setModified();
}

void LObject::setBrush( const QBrush &t )
{
    if ( brush == t ) return;
    brush = t;
    if ( g_Transaction->isLoad() ) return;
    setModified();
}

void LObject::setTextFormat( const CBD::CBDText &t )
{
    if ( text == t ) return;
    text = t;
    if ( g_Transaction->isLoad() ) return;
    setModified();
}

void LObject::setTextDisplayCode( bool t )
{
    if ( bDisplayCode == t ) return;
    bDisplayCode = t;
    if ( g_Transaction->isLoad() ) return;
    setModified();
}

void LObject::setTextDisplayName( bool t )
{
    if ( bDisplayName == t ) return;
    bDisplayName = t;
    if ( g_Transaction->isLoad() ) return;
    setModified();
}

void LObject::setTextDisplayComment( bool t )
{
    if ( bDisplayComment == t ) return;
    bDisplayComment = t;
    if ( g_Transaction->isLoad() ) return;
    setModified();
}

LGraphicsObject *LObject::getGraphics() 
{ 
    return pGraphics; 
}

LGraphicsScene *LObject::getScene()
{
    if ( !getGraphics() ) return nullptr;
    return (LGraphicsScene*)getGraphics()->scene();
}

LGraphicsView *LObject::getView()
{
    if ( !getScene() ) return nullptr;
    if ( !getScene()->views().count() ) return nullptr;
    return (LGraphicsView *)getScene()->views().first();
}


/*!
 * \brief Creates a graphics object. 
 *  
 * This creates a LGraphicsObject by default.
 * Could, if needed, override to return something derived from LGraphicsObject.
 * ie to introduce QWidget to the scene (can not use QGraphicsWidget because it is not based upon LGraphicsObject).
 * 
 * \author pharvey (4/7/23)
 * 
 * \param pParent 
 */
void LObject::doGraphicsCreate( LGraphicsLayer *pParent )
{
    Q_ASSERT( pParent );
    Q_ASSERT( !pGraphics );

    pGraphics = new LGraphicsObject( this, pParent ); // not a top-level so it will auto-magically be added to scene

    QList<LObject*> l = findChildren<LObject*>( QString(), Qt::FindDirectChildrenOnly );
    foreach( LObject *pObject, l )
    {
        pObject->doGraphicsCreate( pGraphics );
    }
}

QDomElement LObject::doSave( QDomDocument *pdomDoc, QDomElement *pdomElemParent )
{
    QDomElement domElemThis = AWObject::doSave( pdomDoc, pdomElemParent );

    return domElemThis;
}

bool LObject::doLoad( QDomElement *pdomElemThis )                              
{ 
    AWObject::doLoad( pdomElemThis );
    return true;
}                                                                               

void LObject::doGraphicsCreate( LGraphicsObject *pParent )
{
    Q_ASSERT( pParent );
    Q_ASSERT( !pGraphics );

    pGraphics = new LGraphicsObject( this, pParent ); // not a top-level so it will auto-magically be added to scene

    QList<LObject*> l = findChildren<LObject*>( QString(), Qt::FindDirectChildrenOnly );
    foreach( LObject *pObject, l )
    {
        pObject->doGraphicsCreate( pGraphics );
    }
}

void LObject::doGraphicsDelete()
{
    Q_ASSERT( pGraphics );
    QList<LObject*> l = findChildren<LObject*>( QString(), Qt::FindDirectChildrenOnly );
    foreach( LObject *pObject, l )
    {
        pObject->doGraphicsDelete();
    }
    delete pGraphics; // will be auto-magically removed from scene
    pGraphics = nullptr;
}

void LObject::slotRefreshRender()
{
    nAntialiasing           = pSettingObject->pRender->property( "nAntialiasing" ).toBool();
    nTextAntialiasing       = pSettingObject->pRender->property( "nTextAntialiasing" ).toBool();
    nSmoothPixmapTransform  = pSettingObject->pRender->property( "nSmoothPixmapTransform" ).toBool();
    nLosslessImageRendering = pSettingObject->pRender->property( "nLosslessImageRendering" ).toBool();
    if ( pGraphics ) pGraphics->update();
}

void LObject::slotRefreshPen()
{
    pen = pSettingObject->pPen->property( "pen" ).value<QPen>();
    if ( pGraphics ) pGraphics->update();
}

void LObject::slotRefreshBrush()
{
    brush = pSettingObject->pBrush->property( "brush" ).value<QBrush>();
    if ( pGraphics ) pGraphics->update();
}

void LObject::slotRefreshTextFormat()
{
    text = pSettingObject->pTextFormat->getValue();
    if ( pGraphics ) pGraphics->update();
}

void LObject::slotRefreshTextContent()
{
    setCode( pSettingObject->pTextContent->getCode() );
    setName( pSettingObject->pTextContent->getName() );
    setComment( pSettingObject->pTextContent->getComment() );
    setTextDisplayCode( pSettingObject->pTextContent->getDisplayCode() );
    setTextDisplayName( pSettingObject->pTextContent->getDisplayName() );
    setTextDisplayComment( pSettingObject->pTextContent->getDisplayComment() );
    if ( pGraphics ) pGraphics->update();
}

void LObject::doConnectSettings()
{
    pSettingObject->pRender->setSelected( nAntialiasing, nTextAntialiasing, nSmoothPixmapTransform, nLosslessImageRendering );
    pSettingObject->pPen->setSelected( pen );
    pSettingObject->pBrush->setSelected( brush );
    pSettingObject->pTextFormat->setSelected( text );
    pSettingObject->pTextContent->setSelectedCode( getCode() );
    pSettingObject->pTextContent->setSelectedName( getName() );
    pSettingObject->pTextContent->setSelectedComment( getComment() );
    pSettingObject->pTextContent->setSelectedDisplayCode( getTextDisplayCode() );
    pSettingObject->pTextContent->setSelectedDisplayName( getTextDisplayName() );
    pSettingObject->pTextContent->setSelectedDisplayComment( getTextDisplayComment() );
    connect( pSettingObject->pRender, SIGNAL(signalChanged()), this, SLOT(slotRefreshRender()) );
    connect( pSettingObject->pPen, SIGNAL(signalChanged()), this, SLOT(slotRefreshPen()) );
    connect( pSettingObject->pBrush, SIGNAL(signalChanged()), this, SLOT(slotRefreshBrush()) );
    connect( pSettingObject->pTextFormat, SIGNAL(signalChanged()), this, SLOT(slotRefreshTextFormat()) );
    connect( pSettingObject->pTextContent, SIGNAL(signalChanged()), this, SLOT(slotRefreshTextContent()) );
}

void LObject::doDisconnectSettings()
{
    disconnect( pSettingObject->pRender, SIGNAL(signalChanged()), this, SLOT(slotRefreshRender()) );
    disconnect( pSettingObject->pPen, SIGNAL(signalChanged()), this, SLOT(slotRefreshPen()) );
    disconnect( pSettingObject->pBrush, SIGNAL(signalChanged()), this, SLOT(slotRefreshBrush()) );
    disconnect( pSettingObject->pTextFormat, SIGNAL(signalChanged()), this, SLOT(slotRefreshTextFormat()) );
    disconnect( pSettingObject->pTextContent, SIGNAL(signalChanged()), this, SLOT(slotRefreshTextContent()) );
}


