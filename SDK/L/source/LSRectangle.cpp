/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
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

QWidget *LSRectangle::getAdditionalPanels( QWidget *pParent )
{
    // do NOT include our own panel
    QToolBox *p = new QToolBox( pParent );

    // could just instantiate the setting editor classes but 
    // lets get them from the global setting instance for better code resiliency
    SSetting *  pSettingBrush      = g_SSettings->getSetting( "SBrush" );       Q_ASSERT( pSettingBrush );
    SSetting *  pSettingPen        = g_SSettings->getSetting( "SPen" );         Q_ASSERT( pSettingPen );
    SSetting *  pSettingTextFormat = g_SSettings->getSetting( "SText" );        Q_ASSERT( pSettingTextFormat );
    SSetting *  pSettingTextContent= g_SSettings->getSetting( "STextContent" ); Q_ASSERT( pSettingTextContent );
    SSetting *  pSettingRender     = g_SSettings->getSetting( "LSRender" );     Q_ASSERT( pSettingRender );

    QWidget *pPanelBrush      = pSettingBrush->getPanel( p ); 
    QWidget *pPanelPen        = pSettingPen->getPanel( p ); 
    QWidget *pPanelTextFormat = pSettingTextFormat->getPanel( p ); 
    QWidget *pPanelTextContent= pSettingTextContent->getPanel( p ); 
    QWidget *pPanelRender     = pSettingRender->getPanel( p );

    if ( pPanelBrush )          p->addItem( pPanelBrush, QIcon(), "Brush" );                else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );
    if ( pPanelPen )            p->addItem( pPanelPen, QIcon(), "Pen" );                    else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );
    if ( pPanelTextFormat )     p->addItem( pPanelTextFormat, QIcon(), "Text Format" );     else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );
    if ( pPanelTextContent )    p->addItem( pPanelTextContent, QIcon(), "Text Content" );   else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );
    if ( pPanelRender )         p->addItem( pPanelRender, QIcon(), "Render" );              else qWarning( "[%s][%s][%d] WARNING: expected a panel but got a nullptr.\n", __FILE__, __FUNCTION__, __LINE__ );

    return p;
}

void LSRectangle::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Rectangle"), getPanelDialog( nullptr ) );
    dialog.exec();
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
    pSetting->doDialog( this );
}

/****************************************************************
 * LSRectanglePanel
 ****************************************************************/
LSRectanglePanel::LSRectanglePanel( QWidget *p )
    : QWidget( p )
{
    setObjectName( "LSRectanglePanel" );
    setWindowTitle( tr("Rectangle") );

    pSetting = (LSRectangle*)g_SSettings->getSetting( "LSRectangle" ); Q_ASSERT( pSetting );

    pBind = new QCheckBox( this );
    pBind->setTristate( false );
    pBind->setToolTip( tr("geometry: change (x/y) lengths the same amount to create a square or a circle") );
    pBind->setCheckState( pSetting->getBind() ? Qt::Checked : Qt::Unchecked );
    connect( pBind, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotBind(Qt::CheckState)) );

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

void LSRectanglePanel::slotBind( Qt::CheckState n )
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

/****************************************************************
 * LSRectangleNoFill
 ****************************************************************/
LSRectangleNoFill::LSRectangleNoFill()
{
}

QWidget *LSRectangleNoFill::getToolBar( QWidget *pParent )
{
    return new LSRectangleNoFillToolBar( pParent );
}

QWidget *LSRectangleNoFill::getAdditionalPanels( QWidget *pParent )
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

void LSRectangleNoFill::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Rectangle No Fill"), getPanelDialog( nullptr ) );
    dialog.exec();
}

/****************************************************************
 * LSRectangleNoFillToolBar
 ****************************************************************/
LSRectangleNoFillToolBar::LSRectangleNoFillToolBar( QWidget *p )
    : LSRectangleToolBar( p )
{
    // replace setting with ours
    pSetting = (LSRectangleNoFill*)g_SSettings->getSetting( "LSRectangleNoFill" ); Q_ASSERT( pSetting );
}

/*
void LSRectangleNoFillToolBar::slotMore()
{
    pSetting->doDialog( this );
}
*/
