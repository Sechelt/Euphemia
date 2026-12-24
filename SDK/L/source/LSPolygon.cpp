/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "LSPolygon.h"

#include "SSettings.h"

/****************************************************************
 * LSPolygon
 ****************************************************************/
LSPolygon::LSPolygon()
{
}

void LSPolygon::setFillRule( Qt::FillRule t )
{
    if ( t == nFillRule ) return;
    nFillRule = t;
    emit signalChanged();
}

void LSPolygon::setSelected( Qt::FillRule t )
{
    if ( t == nFillRule ) return;
    nFillRule = t;
    emit signalSync();
}

QWidget *LSPolygon::getToolBar( QWidget *pParent )
{
    return new LSPolygonToolBar( pParent );
}

QWidget *LSPolygon::getPanel( QWidget *pParent )
{
    return new LSPolygonPanel( pParent );
}

QWidget *LSPolygon::getAdditionalPanels( QWidget *pParent )
{
    SSetting *pPen         = g_SSettings->getSetting( "SPen" );         Q_ASSERT( pPen );
    SSetting *pBrush       = g_SSettings->getSetting( "SBrush" );       Q_ASSERT( pBrush );
    SSetting *pTextFormat  = g_SSettings->getSetting( "SText" );        Q_ASSERT( pTextFormat );
    SSetting *pTextContent = g_SSettings->getSetting( "STextContent" ); Q_ASSERT( pTextFormat );
    SSetting *pRender      = g_SSettings->getSetting( "LSRender" );     Q_ASSERT( pRender );

    QToolBox *p = new QToolBox( pParent );
    p->addItem( pTextFormat->getPanel( p ), QIcon(), "Text Format" );
    p->addItem( pTextContent->getPanel( p ), QIcon(), "Text Content" );
    p->addItem( pPen->getPanel( p ), QIcon(), "Pen" );
    p->addItem( pBrush->getPanel( p ), QIcon(), "Brush" );
    p->addItem( pRender->getPanel( p ), QIcon(), "Render" );
    return p;
}

void LSPolygon::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Polygon"), getPanelDialog( nullptr ) );
    dialog.exec();
}

void LSPolygon::doSave( QDomDocument *pdomDoc, QDomElement *pdomElem )
{
    QDomElement domElem = pdomDoc->createElement( "LSPolygon" );

    domElem.setAttribute( "FillRule", nFillRule );

    pdomElem->appendChild( domElem );
}

void LSPolygon::doLoad( QDomElement *pdomElem )
{
    nFillRule = Qt::FillRule(pdomElem->attribute( "FillRule", QString::number( nFillRule ) ).toInt());
}

/****************************************************************
 * LSPolygonToolBar
 ****************************************************************/
LSPolygonToolBar::LSPolygonToolBar( QWidget *p )
    : QWidget( p )
{
    pSetting = (LSPolygon*)g_SSettings->getSetting( "LSPolygon" ); Q_ASSERT(pSetting);

    QHBoxLayout *pLayout = new QHBoxLayout( this );
    pFillRule = new QComboBox( this );
    pFillRule->addItem( "Odd/Even Fill", Qt::OddEvenFill );
    pFillRule->addItem( "Winding Fill", Qt::WindingFill );
    pFillRule->setCurrentIndex( pFillRule->findData( pSetting->getFillRule() ) );
    pLayout->addWidget( pFillRule );
    connect( pFillRule, SIGNAL(activated(int)), SLOT(slotFillRule(int)) );

    {
        pMore = new QToolButton( this );
        pMore->setToolTip( tr("more") );
        pMore->setText( ":" );
        connect( pMore, SIGNAL(clicked()), SLOT(slotMore()) );

        // add popup arrow to invoke panel as a popup window
        QMenu *pMenu = new QMenu( pMore );
        QWidget *pPopUp = pSetting->getPanelPopUp( pMenu );
        if ( pPopUp )
        {
            QWidgetAction *pWidgetAction = new QWidgetAction( pMenu );
            pWidgetAction->setDefaultWidget( pPopUp );
            pMenu->addAction( pWidgetAction );
            pMore->setMenu( pMenu );
            pMore->setPopupMode( QToolButton::MenuButtonPopup );
        }
        else
            delete pMenu;
        pLayout->addWidget( pMore );
    }

    pLayout->addStretch( 10 );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSPolygonToolBar::slotRefresh()
{
    pFillRule->setCurrentIndex( pFillRule->findData( pSetting->getFillRule() ) );
}

void LSPolygonToolBar::slotFillRule( int n )
{
    pSetting->setFillRule( (Qt::FillRule)pFillRule->itemData( n ).toInt() );
}

void LSPolygonToolBar::slotMore()
{
    pSetting->doDialog( this );
}

/****************************************************************
 * LSPolygonPanel
 ****************************************************************/
LSPolygonPanel::LSPolygonPanel( QWidget *p )
    : QWidget( p )
{
    pSetting = (LSPolygon*)g_SSettings->getSetting( "LSPolygon" ); Q_ASSERT(pSetting);

    pFillRule = new QComboBox( this );
    pFillRule->addItem( "Odd/Even Fill", Qt::OddEvenFill );
    pFillRule->addItem( "Winding Fill", Qt::WindingFill );
    pFillRule->setCurrentIndex( pFillRule->findData( pSetting->getFillRule() ) );
    connect( pFillRule, SIGNAL(activated(int)), SLOT(slotFillRule(int)) );

    QFormLayout *pLayout = new QFormLayout( this );
    pLayout->addRow( tr("Fill Rule"), pFillRule );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSPolygonPanel::slotRefresh()
{
    pFillRule->setCurrentIndex( pFillRule->findData( pSetting->getFillRule() ) );
}

void LSPolygonPanel::slotFillRule( int n )
{
    pSetting->setFillRule( (Qt::FillRule)pFillRule->itemData( n ).toInt() );
}

/****************************************************************
 * LSPolygonNoFill
 ****************************************************************/
LSPolygonNoFill::LSPolygonNoFill()
{
}

QWidget *LSPolygonNoFill::getToolBar( QWidget *pParent )
{
    return new LSPolygonNoFillToolBar( pParent );
}

QWidget *LSPolygonNoFill::getAdditionalPanels( QWidget *pParent )
{
    // do NOT include our own panel
    QToolBox *p = new QToolBox( pParent );

    // could just instantiate the setting editor classes but 
    // lets get them from the global setting instance for better code resiliency
    SSetting *  pSettingPen        = g_SSettings->getSetting( "SPen" );         Q_ASSERT( pSettingPen );
    SSetting *  pSettingTextFormat = g_SSettings->getSetting( "SText" );        Q_ASSERT( pSettingTextFormat );
    SSetting *  pSettingTextContent= g_SSettings->getSetting( "STextContent" ); Q_ASSERT( pSettingTextContent );
    SSetting *  pSettingRender     = g_SSettings->getSetting( "LSRender" );     Q_ASSERT( pSettingRender );

    QWidget *pPanelPen        = pSettingPen->getPanel( p ); 
    QWidget *pPanelTextFormat = pSettingTextFormat->getPanel( p ); 
    QWidget *pPanelTextContent= pSettingTextContent->getPanel( p ); 
    QWidget *pPanelRender     = pSettingRender->getPanel( p );

    if ( pPanelPen )            p->addItem( pPanelPen, QIcon(), "Pen" );                    else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );
    if ( pPanelTextFormat )     p->addItem( pPanelTextFormat, QIcon(), "Text Format" );     else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );
    if ( pPanelTextContent )    p->addItem( pPanelTextContent, QIcon(), "Text Content" );   else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );
    if ( pPanelRender )         p->addItem( pPanelRender, QIcon(), "Render" );              else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );

    return p;
}

void LSPolygonNoFill::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Polygon No Fill"), getPanelDialog( nullptr ) );
    dialog.exec();
}

LSPolygonNoFillToolBar::LSPolygonNoFillToolBar( QWidget *p )
    : LSPolygonToolBar( p )
{
    pSetting = (LSPolygonNoFill*)g_SSettings->getSetting( "LSPolygonNoFill" ); Q_ASSERT(pSetting);
}


