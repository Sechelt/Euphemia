/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "PASPolygonFilled.h"

#include "SSettings.h"

/****************************************************************
 * PASPolygonFilled
 ****************************************************************/
PASPolygonFilled::PASPolygonFilled()
{
}

void PASPolygonFilled::setFillRule( Qt::FillRule t )
{
    if ( t == nFillRule ) return;
    nFillRule = t;
    emit signalChanged();
}

void PASPolygonFilled::setSelected( Qt::FillRule t )
{
    if ( t == nFillRule ) return;
    nFillRule = t;
    emit signalSync();
}

QWidget *PASPolygonFilled::getToolBar( QWidget *pParent )
{
    return new PASPolygonFilledToolBar( pParent );
}

QWidget *PASPolygonFilled::getPanel( QWidget *pParent )
{
    return new PASPolygonFilledPanel( pParent );
}

QWidget *PASPolygonFilled::getAdditionalPanels( QWidget *pParent )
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

void PASPolygonFilled::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Polygon Filled"), getPanelDialog( nullptr ) );
    dialog.exec();
}

void PASPolygonFilled::doSave( QDomDocument *pdomDoc, QDomElement *pdomElem )
{
    QDomElement domElem = pdomDoc->createElement( "PASPolygonFilled" );

    domElem.setAttribute( "FillRule", nFillRule );

    pdomElem->appendChild( domElem );
}

void PASPolygonFilled::doLoad( QDomElement *pdomElem )
{
    nFillRule = Qt::FillRule(pdomElem->attribute( "FillRule", QString::number( nFillRule ) ).toInt());
}

/****************************************************************
 * PASPolygonFilledToolBar
 ****************************************************************/
PASPolygonFilledToolBar::PASPolygonFilledToolBar( QWidget *p )
    : QWidget( p )
{
    pSetting = (PASPolygonFilled*)g_SSettings->getSetting( "PASPolygonFilled" );
    if ( !pSetting )
    {
        qInfo() << "[" << __FILE__ << "][" << __FUNCTION__ << "][" << __LINE__ << "] Could not load [PASPolygonFilled].";
        return;
    }

    QHBoxLayout *pLayout = new QHBoxLayout( this );
    pFillRule = new QComboBox( this );
    pFillRule->addItem( "Odd/Even Fill", Qt::OddEvenFill );
    pFillRule->addItem( "Winding Fill", Qt::WindingFill );
    pFillRule->setCurrentIndex( pFillRule->findData( pSetting->getFillRule() ) );
    pLayout->addWidget( pFillRule );
    connect( pFillRule, SIGNAL(activated(int)), SLOT(slotFillRule(int)) );

    pLayout->addStretch( 10 );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void PASPolygonFilledToolBar::slotRefresh()
{
    pFillRule->setCurrentIndex( pFillRule->findData( pSetting->getFillRule() ) );
}

void PASPolygonFilledToolBar::slotFillRule( int n )
{
    pSetting->setFillRule( (Qt::FillRule)pFillRule->itemData( n ).toInt() );
}

/****************************************************************
 * PASPolygonFilledPanel
 ****************************************************************/
PASPolygonFilledPanel::PASPolygonFilledPanel( QWidget *p )
    : QWidget( p )
{
    pSetting = (PASPolygonFilled*)g_SSettings->getSetting( "PASPolygonFilled" );
    if ( !pSetting )
    {
        qInfo() << "[" << __FILE__ << "][" << __FUNCTION__ << "][" << __LINE__ << "] Could not load [PASPolygonFilled].";
        return;
    }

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

void PASPolygonFilledPanel::slotRefresh()
{
    pFillRule->setCurrentIndex( pFillRule->findData( pSetting->getFillRule() ) );
}

void PASPolygonFilledPanel::slotFillRule( int n )
{
    pSetting->setFillRule( (Qt::FillRule)pFillRule->itemData( n ).toInt() );
}

