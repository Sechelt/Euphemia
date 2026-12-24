/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "LSEllipse.h"

#include "SSettings.h"

/****************************************************************
 * LSEllipse
 ****************************************************************/
LSEllipse::LSEllipse()
{
}

void LSEllipse::setBind( bool t )
{
    if ( t == bBind ) return;
    bBind = t;
    emit signalChanged();
}

void LSEllipse::setSelected( bool t )
{
    if ( t == bBind ) return;
    bBind = t;
    emit signalSync();
}

QWidget *LSEllipse::getToolBar( QWidget *pParent )
{
    return new LSEllipseToolBar( pParent );
}

QWidget *LSEllipse::getPanel( QWidget *pParent )
{
    return new LSEllipsePanel( pParent );
}

QWidget *LSEllipse::getAdditionalPanels( QWidget *pParent )
{
    SSetting *pSettingPen         = g_SSettings->getSetting( "SPen" );            Q_ASSERT( pSettingPen );
    SSetting *pSettingBrush       = g_SSettings->getSetting( "SBrush" );          Q_ASSERT( pSettingBrush );
    SSetting *pSettingTextFormat  = g_SSettings->getSetting( "SText" );           Q_ASSERT( pSettingTextFormat );
    SSetting *pSettingTextContent = g_SSettings->getSetting( "STextContent" );    Q_ASSERT( pSettingTextFormat );
    SSetting *pSettingRender      = g_SSettings->getSetting( "LSRender" );        Q_ASSERT( pSettingRender );

    QToolBox *p = new QToolBox( pParent );
    p->addItem( pSettingTextFormat->getPanel( p ), QIcon(), "Text Format" );
    p->addItem( pSettingTextContent->getPanel( p ), QIcon(), "Text Content" );
    p->addItem( pSettingPen->getPanel( p ), QIcon(), "Pen" );
    p->addItem( pSettingBrush->getPanel( p ), QIcon(), "Brush" );
    p->addItem( pSettingRender->getPanel( p ), QIcon(), "Render" );

    return p;
}

void LSEllipse::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Ellipse"), getPanelDialog( nullptr ) );
    dialog.exec();
}

void LSEllipse::doSave( QDomDocument *pdomDoc, QDomElement *pdomElem )
{
    QDomElement domElem = pdomDoc->createElement( "LSEllipse" );

    domElem.setAttribute( "Bind", bBind );

    pdomElem->appendChild( domElem );
}

void LSEllipse::doLoad( QDomElement *pdomElem )
{
    bBind  = pdomElem->attribute( "Bind", QString::number( bBind ) ).toInt();
}

/****************************************************************
 * LSEllipseToolBar
 ****************************************************************/
LSEllipseToolBar::LSEllipseToolBar( QWidget *pParent )
    : QWidget( pParent )
{
    pSetting = (LSEllipse*)g_SSettings->getSetting( "LSEllipse" ); Q_ASSERT( pSetting );

    QHBoxLayout *pLayout = new QHBoxLayout( this );

    pBind = new QCheckBox( tr("Bind Horiz/Vert Lengths"), this );
    pBind->setTristate( false );
    pBind->setToolTip( tr("geometry: change V/H lengths the same amount to create a square or a circle") );
    pBind->setCheckState( pSetting->getBind() ? Qt::Checked : Qt::Unchecked );
    pLayout->addWidget( pBind );
    connect( pBind, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotBind(Qt::CheckState)) );

    {
        // button to invoke dialog + panelmax
        pMore = new QToolButton( this );
        pMore->setText( ":" );
        pMore->setToolTip( tr("more") );
        connect( pMore, SIGNAL(clicked()), SLOT(slotMore()) );

        // add popup arrow to invoke panel as a popup window
        QMenu *pMenu = new QMenu( pMore );
        QWidget *pPopUp = pSetting->getPanelPopUp( pParent );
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

void LSEllipseToolBar::slotRefresh()
{
    pBind->setCheckState( pSetting->getBind() ? Qt::Checked : Qt::Unchecked );
}

void LSEllipseToolBar::slotBind( Qt::CheckState n )
{
    pSetting->setBind( n );
}

void LSEllipseToolBar::slotMore()
{
    pSetting->doDialog( this );
}

/****************************************************************
 * LSEllipsePanel
 ****************************************************************/
LSEllipsePanel::LSEllipsePanel( QWidget *p )
    : QWidget( p )
{
    setObjectName( "LSEllipsePanel" );
    setWindowTitle( tr("Ellipse") );

    pSetting = (LSEllipse*)g_SSettings->getSetting( "LSEllipse" ); Q_ASSERT( pSetting );

    QFormLayout *pLayout = new QFormLayout( this );

    pBind = new QCheckBox( this );
    pBind->setTristate( false );
    pBind->setToolTip( tr("geometry: change x/y lengths the same amount to create a circle") );
    pBind->setCheckState( pSetting->getBind() ? Qt::Checked : Qt::Unchecked );
    pLayout->addRow( tr("Bind (x/y)"), pBind );
    connect( pBind, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotBind(Qt::CheckState)) );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSEllipsePanel::slotRefresh()
{
    pBind->setCheckState( pSetting->getBind() ? Qt::Checked : Qt::Unchecked );
}

void LSEllipsePanel::slotBind( Qt::CheckState n )
{
    pSetting->setBind( (bool)n );
}

/****************************************************************
 * LSEllipseNoFill
 ****************************************************************/
LSEllipseNoFill::LSEllipseNoFill()
{
}

QWidget *LSEllipseNoFill::getToolBar( QWidget *pParent )
{
    return new LSEllipseNoFillToolBar( pParent );
}

QWidget *LSEllipseNoFill::getAdditionalPanels( QWidget *pParent )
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

void LSEllipseNoFill::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Ellipse No Fill"), getPanelDialog( nullptr ) );
    dialog.exec();
}

LSEllipseNoFillToolBar::LSEllipseNoFillToolBar( QWidget *p )
    : LSEllipseToolBar( p )
{
    pSetting = (LSEllipseNoFill*)g_SSettings->getSetting( "LSEllipseNoFill" ); Q_ASSERT( pSetting );
}


