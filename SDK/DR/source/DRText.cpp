/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "DRText.h"

#include <LGraphicsObject.h>
#include <LGraphicsScene.h>
#include <LGraphicsView.h>

#include "DRDraw.h"

DRText::DRText( DRDraw *pCanvas, const QPointF &pointPos )
    : DRRectangleBase( pCanvas, pointPos )
{
    // We want to use the single global DRSText - not a local instantiation.
    pSettingText = (DRSText*)g_SSettings->getSetting( "DRSText" ); Q_ASSERT( pSettingText );

    bBind = false; // never bind - settings will also avoid presenting this
}

QPixmap DRText::getIcon()
{
    return QPixmap( ":DR/Text" );
}

void DRText::doDraw( QPainter *pPainter )
{
    // draw rect for manipulation
    if ( nSelectionState == SelectionStateStandard )
    {
        pPainter->setPen( QPen( Qt::white ) );
        pPainter->drawRect( getRect() );                         

        pPainter->setPen( QPen( Qt::DashLine ) );
        pPainter->drawRect( getRect() );                         
    }

    bool bHasText = doDrawText( pPainter );

    // draw outline as selected
    if ( nSelectionState == SelectionStateMinimal )
    {
        pPainter->setBrush( Qt::NoBrush );
        pPainter->setPen( QPen( Qt::white ) );
        pPainter->drawRect( getRect() );                         

        pPainter->setPen( QPen( Qt::DashLine ) );
        pPainter->drawRect( getRect() );                         
    }
    else if ( !bHasText )
    {
        pPainter->setBrush( Qt::NoBrush );
        pPainter->setPen( QPen( Qt::white ) );
        pPainter->drawRect( getRect() );                         

        pPainter->setPen( QPen( Qt::DashDotLine ) );
        pPainter->drawRect( getRect() );                         
    }
}

void DRText::doConnectSettings()
{
    // skip DRRectangleBase
    DRObject::doConnectSettings();
}

void DRText::doDisconnectSettings()
{
    // skip DRRectangleBase
    DRObject::doDisconnectSettings();
}

void DRText::slotRefreshRectangle()
{
    // we do not factor in things like; radius or bind - so nothing to do here
}

DRSText::DRSText()
{
    pText        = (SText*)g_SSettings->getSetting( "SText" ); Q_ASSERT( pText );
    pTextContent = (STextContent*)g_SSettings->getSetting( "STextContent" ); Q_ASSERT( pText );
}

QWidget *DRSText::getButton( QWidget *pParent )
{
    return pText->getButton( pParent );
}

QWidget *DRSText::getToolBar( QWidget *pParent )
{
    return new DRSTextToolBar( pParent );
}

QWidget *DRSText::getPanel( QWidget *pParent )
{
    return pTextContent->getPanel( pParent );
}

QWidget *DRSText::getAdditionalPanels( QWidget *pParent )
{
    QToolBox *p = new QToolBox( pParent );
    p->addItem( pText->getPanel( p ), QIcon(), "Format" );
    return p;
}

void DRSText::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Text"), getPanelDialog( nullptr ) );
    dialog.exec();
}

void DRSText::doSave( QDomDocument *pdomDoc, QDomElement *pdomElem )
{
    Q_UNUSED( pdomDoc );
    Q_UNUSED( pdomElem );
}

void DRSText::doLoad( QDomElement *pdomElem )
{
    Q_UNUSED( pdomElem );
}

DRSTextToolBar::DRSTextToolBar( QWidget *pParent )
    : STextContentToolBar( pParent )
{
    setObjectName( "DRSTextToolBar" );
}

void DRSTextToolBar::slotMore()
{
    DRSText *pSetting = (DRSText*)g_SSettings->getSetting( "DRSText" ); Q_ASSERT( pSetting );
    pSetting->doDialog( this );
}


