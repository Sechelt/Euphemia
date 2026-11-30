/*
 * Copyright 2020-2026, Peter Harvey <pharvey@codebydesign.com>
 * All rights reserved.
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "LSRectangle.h"

#include "SSettings.h"

/****************************************************************
 * LSRectangle
 ****************************************************************/
LSRectangle::LSRectangle()
{
}

void LSRectangle::setBind( bool t )
{
    if ( t == bBind ) return;
    bBind = t;
    bBind2 = t;
    emit signalChanged();
}

void LSRectangle::setSizeMode( Qt::SizeMode t )     
{
    if ( t == nSizeMode ) return;
    nSizeMode = t;
    nSizeMode2 = t;
    emit signalChanged();
}

void LSRectangle::setXRadius( qreal t )      
{
    if ( t == nXRadius ) return;
    nXRadius = t;
    nXRadius2 = t;
    emit signalChanged();
}

void LSRectangle::setYRadius( qreal t )      
{
    if ( t == nYRadius ) return;
    nYRadius = t;
    nYRadius2 = t;
    emit signalChanged();
}

void LSRectangle::setSelected( bool bBind )
{
    this->bBind     = bBind;
    emit signalSync();
}

void LSRectangle::setSelected( Qt::SizeMode nSizeMode, qreal nXRadius, qreal nYRadius )
{
    this->nSizeMode = nSizeMode;
    this->nXRadius  = nXRadius;
    this->nYRadius  = nYRadius;
    emit signalSync();
}

QWidget *LSRectangle::getToolBar( QWidget *pParent )
{
    return new LSRectangleToolBar( pParent );
}

QWidget *LSRectangle::getPanel( QWidget *pParent )
{
    return new LSRectanglePanel( pParent );
}

QWidget *LSRectangle::getPanelMax( QWidget *pParent )
{
    QToolBox *pToolBox = new QToolBox( pParent );

    SSetting *pSettingPen           = g_SSettings->getSetting( "SPen" ); Q_ASSERT( pSettingPen );
    SSetting *pSettingBrush         = g_SSettings->getSetting( "SBrush" ); Q_ASSERT( pSettingBrush );
    SSetting *pSettingTextFormat    = g_SSettings->getSetting( "SText" ); Q_ASSERT( pSettingTextFormat );
    SSetting *pSettingTextContent   = g_SSettings->getSetting( "STextContent" ); Q_ASSERT( pSettingTextContent );

    pToolBox->addItem( pSettingBrush->getPanel( pToolBox ), QIcon(), "Brush" );
    pToolBox->addItem( pSettingPen->getPanel( pToolBox ), QIcon(), "Pen" );
    pToolBox->addItem( pSettingTextFormat->getPanel( pToolBox ), QIcon(), "Text Format" );
    pToolBox->addItem( pSettingTextContent->getPanel( pToolBox ), QIcon(), "Text Content" );
    pToolBox->addItem( getPanel( pToolBox ), QIcon(), "Rectangle" );

    return pToolBox;
}

void LSRectangle::doReset()
{
    bBind       = bBind2;     
    nSizeMode   = nSizeMode2; 
    nXRadius    = nXRadius2;  
    nYRadius    = nYRadius2;  

    emit signalSync();
}

void LSRectangle::doSave( QDomDocument *pdomDoc, QDomElement *pdomElem )
{
    QDomElement domElem = pdomDoc->createElement( "LSRectangle" );

    domElem.setAttribute( "Bind", bBind );
    domElem.setAttribute( "SizeMode", (int)nSizeMode );
    domElem.setAttribute( "XRadius", nXRadius );
    domElem.setAttribute( "YRadius", nYRadius );

    pdomElem->appendChild( domElem );
}

void LSRectangle::doLoad( QDomElement *pdomElem )
{
    bBind  = pdomElem->attribute( "Bind", QString::number( bBind ) ).toInt();
    nSizeMode       = (Qt::SizeMode)pdomElem->attribute( "SizeMode", QString::number( nSizeMode ) ).toInt();
    nXRadius        = pdomElem->attribute( "XRadius", QString::number( nXRadius ) ).toInt();
    nYRadius        = pdomElem->attribute( "YRadius", QString::number( nYRadius ) ).toInt();
}

/****************************************************************
 * LSRectangleToolBar
 ****************************************************************/
LSRectangleToolBar::LSRectangleToolBar( QWidget *p )
    : QWidget( p )
{
    pSetting = (LSRectangle*)g_SSettings->getSetting( "LSRectangle" ); Q_ASSERT( pSetting );

    QHBoxLayout *pLayout = new QHBoxLayout( this );

    pBind = new QCheckBox( tr("Bind (x/y)"), this );
    pBind->setTristate( false );
    pBind->setToolTip( tr("geometry: change (x/y) lengths the same amount to create a square or a circle") );
    pBind->setCheckState( pSetting->getBind() ? Qt::Checked : Qt::Unchecked );
    pLayout->addWidget( pBind );
    connect( pBind, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotBind(Qt::CheckState)) );

    pXRadius = new QDoubleSpinBox( this );
    pXRadius->setToolTip( tr("corner: X radius") );
    pXRadius->setMinimum( 0 );
    pXRadius->setValue( pSetting->getXRadius() );
    pLayout->addWidget( pXRadius );
    connect( pXRadius, SIGNAL(valueChanged(double)), SLOT(slotXRadius(qreal)) );

    pYRadius = new QDoubleSpinBox( this );
    pYRadius->setToolTip( tr("corner: Y radius") );
    pYRadius->setMinimum( 0 );
    pYRadius->setValue( pSetting->getYRadius() );
    pLayout->addWidget( pYRadius );
    connect( pYRadius, SIGNAL(valueChanged(double)), SLOT(slotYRadius(qreal)) );

    if ( pSetting->getSizeMode() == Qt::RelativeSize ) 
    {
        pXRadius->setMaximum( 100 );
        pYRadius->setMaximum( 100 );
    }
    else
    {
        pXRadius->setMaximum( 30000 );
        pYRadius->setMaximum( 30000 );
    }

    pMode = new QComboBox( this );
    pMode->setToolTip( tr("corner: mode") );
    pMode->addItem( tr("Absolute Size"), Qt::AbsoluteSize );
    pMode->addItem( tr("Relative Size"), Qt::RelativeSize );
    pMode->setCurrentIndex( pMode->findData( pSetting->getSizeMode() ) );
    pLayout->addWidget( pMode );
    connect( pMode, SIGNAL(currentIndexChanged(int)), SLOT(slotMode(int)) );

    {
        pMore = new QToolButton( this );
        pMore->setToolTip( tr("more") );
        pMore->setText( ":" );
        connect( pMore, SIGNAL(clicked()), SLOT(slotMore()) );

        // add popup arrow to invoke panel as a popup window
        QMenu *pMenu = new QMenu( pMore );
        QWidgetAction *pWidgetAction = new QWidgetAction( pMenu );
        pWidgetAction->setDefaultWidget( pSetting->getPanel( pMenu ) );
        pMenu->addAction( pWidgetAction );
        pMore->setMenu( pMenu );
        pMore->setPopupMode( QToolButton::MenuButtonPopup );

        pLayout->addWidget( pMore );
    }

    pLayout->addStretch( 10 );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSRectangleToolBar::slotRefresh()
{
    pBind->setCheckState( pSetting->getBind() ? Qt::Checked : Qt::Unchecked );
    pMode->setCurrentIndex( pMode->findData( pSetting->getSizeMode() ) );
    if ( pSetting->getSizeMode() == Qt::RelativeSize ) 
    {
        pXRadius->setMaximum( 100 );
        pYRadius->setMaximum( 100 );
    }
    else
    {
        pXRadius->setMaximum( 30000 );
        pYRadius->setMaximum( 30000 );
    }

    pXRadius->setValue( pSetting->getXRadius() );
    pYRadius->setValue( pSetting->getYRadius() );
}

void LSRectangleToolBar::slotBind( Qt::CheckState n )
{
    pSetting->setBind( n );
}

void LSRectangleToolBar::slotMode( int )
{
    pSetting->setSizeMode( (Qt::SizeMode)pMode->currentData().toInt() );
}

void LSRectangleToolBar::slotXRadius( qreal n )
{
    pSetting->setXRadius( n );
}

void LSRectangleToolBar::slotYRadius( qreal n )
{
    pSetting->setYRadius( n );
}

void LSRectangleToolBar::slotMore()
{
    SDialog dialog( this, "LSRectangle", "Rectangle" );
    dialog.exec();
}

/****************************************************************
 * LSRectanglePanel
 ****************************************************************/
LSRectanglePanel::LSRectanglePanel( QWidget *p )
    : QWidget( p )
{
    pSetting = (LSRectangle*)g_SSettings->getSetting( "LSRectangle" );
    if ( !pSetting )
    {
        qInfo() << "[" << __FILE__ << "][" << __FUNCTION__ << "][" << __LINE__ << "] Could not load [LSRectangle].";
        return;
    }

    pBind = new QCheckBox( this );
    pBind->setTristate( false );
    pBind->setToolTip( tr("geometry: change (x/y) lengths the same amount to create a square or a circle") );
    pBind->setCheckState( pSetting->getBind() ? Qt::Checked : Qt::Unchecked );
#if (QT_VERSION >= QT_VERSION_CHECK(6, 7, 0))
    connect( pBind, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotBind(Qt::CheckState)) );
#else
    connect( pBind, SIGNAL(stateChanged(int)), SLOT(slotBind(int)) );
#endif

    pXRadius = new QDoubleSpinBox( this );
    pXRadius->setToolTip( tr("corner: X radius") );
    pXRadius->setMinimum( 0 );
    pXRadius->setValue( pSetting->getXRadius() );
    connect( pXRadius, SIGNAL(valueChanged(double)), SLOT(slotXRadius(qreal)) );

    pYRadius = new QDoubleSpinBox( this );
    pYRadius->setToolTip( tr("corner: Y radius") );
    pYRadius->setMinimum( 0 );
    pYRadius->setValue( pSetting->getYRadius() );
    connect( pYRadius, SIGNAL(valueChanged(double)), SLOT(slotYRadius(qreal)) );

    if ( pSetting->getSizeMode() == Qt::RelativeSize ) 
    {
        pXRadius->setMaximum( 100 );
        pYRadius->setMaximum( 100 );
    }
    else
    {
        pXRadius->setMaximum( 30000 );
        pYRadius->setMaximum( 30000 );
    }

    pMode = new QComboBox( this );
    pMode->setToolTip( tr("corner: mode") );
    pMode->addItem( tr("Absolute Size"), Qt::AbsoluteSize );
    pMode->addItem( tr("Relative Size"), Qt::RelativeSize );
    pMode->setCurrentIndex( pMode->findData( pSetting->getSizeMode() ) );
    connect( pMode, SIGNAL(currentIndexChanged(int)), SLOT(slotMode(int)) );

    QFormLayout *pLayout = new QFormLayout( this );
    pLayout->addRow( tr("Bind (x/y)"), pBind );
    pLayout->addRow( tr("XRadius"), pXRadius );
    pLayout->addRow( tr("YRadius"), pYRadius );
    pLayout->addRow( tr("Mode"), pMode );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSRectanglePanel::slotRefresh()
{
    pBind->setCheckState( pSetting->getBind() ? Qt::Checked : Qt::Unchecked );
    pMode->setCurrentIndex( pMode->findData( pSetting->getSizeMode() ) );
    pXRadius->setValue( pSetting->getXRadius() );
    pYRadius->setValue( pSetting->getYRadius() );
    if ( pSetting->getSizeMode() == Qt::RelativeSize ) 
    {
        pXRadius->setMaximum( 100 );
        pYRadius->setMaximum( 100 );
    }
    else
    {
        pXRadius->setMaximum( 30000 );
        pYRadius->setMaximum( 30000 );
    }
}

#if (QT_VERSION >= QT_VERSION_CHECK(6, 7, 0))
void LSRectanglePanel::slotBind( Qt::CheckState n )
#else
void LSRectanglePanel::slotBind( int n )
#endif
{
    pSetting->setBind( n );
}

void LSRectanglePanel::slotMode( int )
{
    pSetting->setSizeMode( (Qt::SizeMode)pMode->currentData().toInt() );
}

void LSRectanglePanel::slotXRadius( qreal n )
{
    pSetting->setXRadius( n );
}

void LSRectanglePanel::slotYRadius( qreal n )
{
    pSetting->setYRadius( n );
}


