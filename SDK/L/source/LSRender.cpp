/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "LSRender.h"

#include "SSettings.h"

/****************************************************************
 * LSRender
 ****************************************************************/
LSRender::LSRender()
{
}

void LSRender::setRenderAntialiasing( int t )
{
    if ( t == nAntialiasing ) return;
    nAntialiasing = t;
    emit signalChanged();
}

void LSRender::setRenderTextAntialiasing( int t )
{
    if ( t == nTextAntialiasing ) return;
    nTextAntialiasing = t;
    emit signalChanged();
}

void LSRender::setRenderSmoothPixmapTransform( int t )
{
    if ( t == nSmoothPixmapTransform ) return;
    nSmoothPixmapTransform = t;
    emit signalChanged();
}

void LSRender::setRenderLosslessImageRendering( int t )
{
    if ( t == nLosslessImageRendering ) return;
    nLosslessImageRendering = t;
    emit signalChanged();
}

void LSRender::setSelected( int nAntialiasing, int nTextAntialiasing, int nSmoothPixmapTransform, int nLosslessImageRendering )
{
    this->nAntialiasing             = nAntialiasing;
    this->nTextAntialiasing         = nTextAntialiasing;
    this->nSmoothPixmapTransform    = nSmoothPixmapTransform;
    this->nLosslessImageRendering   = nLosslessImageRendering;
    emit signalSync();
}

QWidget *LSRender::getToolBar( QWidget *pParent )
{
    return new LSRenderToolBar( pParent );
}

QWidget *LSRender::getPanel( QWidget *pParent )
{
    return new LSRenderPanel( pParent );
}

void LSRender::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Render"), getPanelDialog( nullptr ) );
    dialog.exec();
}

void LSRender::doSave( QDomDocument *pdomDoc, QDomElement *pdomElem )
{
    QDomElement domElem = pdomDoc->createElement( "LSRender" );

    domElem.setAttribute( "Antialiasing", nAntialiasing );
    domElem.setAttribute( "TextAntialiasing", nTextAntialiasing );
    domElem.setAttribute( "SmoothPixmapTransform", nSmoothPixmapTransform );
    domElem.setAttribute( "LosslessImageRendering", nLosslessImageRendering );

    pdomElem->appendChild( domElem );
}

void LSRender::doLoad( QDomElement *pdomElem )
{
    nAntialiasing           = pdomElem->attribute( "Antialiasing", QString::number( nAntialiasing ) ).toInt();
    nTextAntialiasing       = pdomElem->attribute( "TextAntialiasing", QString::number( nTextAntialiasing ) ).toInt();
    nSmoothPixmapTransform  = pdomElem->attribute( "SmoothPixmapTransform", QString::number( nSmoothPixmapTransform ) ).toInt();
    nLosslessImageRendering = pdomElem->attribute( "LosslessImageRendering", QString::number( nLosslessImageRendering ) ).toInt();
}

LSRenderToolBar::LSRenderToolBar( QWidget *p )
    : QWidget( p )
{
    setObjectName( "LSRenderToolBar" );
    setWindowTitle( tr("Render") );

    pSetting = (LSRender*)g_SSettings->getSetting( "LSRender" ); Q_ASSERT( pSetting );

    // nRenderHint
    pAntialiasing = new QCheckBox( this );
    pAntialiasing->setTristate( false );
    pAntialiasing->setToolTip( tr("Indicates that the engine should antialias edges of primitives if possible.") );
    pAntialiasing->setChecked( pSetting->getRenderAntialiasing() );
    connect( pAntialiasing, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotRenderAntialiasing(Qt::CheckState)) );


    pTextAntialiasing = new QCheckBox( this );
    pTextAntialiasing->setTristate( false );
    pTextAntialiasing->setToolTip( tr("Indicates that the engine should antialias text if possible.") );
    pTextAntialiasing->setChecked( pSetting->getRenderTextAntialiasing() );
    connect( pTextAntialiasing, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotRenderTextAntialiasing(Qt::CheckState)) );

    pSmoothPixmapTransform = new QCheckBox( this );
    pSmoothPixmapTransform->setTristate( false );
    pSmoothPixmapTransform->setToolTip( tr("Indicates that the engine should use a smooth pixmap\ntransformation algorithm (such as bilinear) rather than nearest neighbor.") );
    pSmoothPixmapTransform->setChecked( pSetting->getRenderSmoothPixmapTransform() );
    connect( pSmoothPixmapTransform, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotRenderSmoothPixmapTransform(Qt::CheckState)) );

    pLosslessImageRendering = new QCheckBox( this );
    pLosslessImageRendering->setTristate( false );
    pLosslessImageRendering->setToolTip( tr("Encode images using a lossless compression algorithm instead of lossy JPEG compression.") );
    pLosslessImageRendering->setChecked( pSetting->getRenderLosslessImageRendering() );
    connect( pLosslessImageRendering, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotRenderLosslessImageRendering(Qt::CheckState)) );

    pAntialiasing->setText( tr("Antialiasing") );
    pTextAntialiasing->setText( tr("TextAntialiasing") );
    pSmoothPixmapTransform->setText( tr("SmoothPixmapTransform") );
    pLosslessImageRendering->setText( tr("LosslessImageRendering") );

    QHBoxLayout *pLayout = new QHBoxLayout( this );
    pLayout->addWidget( pAntialiasing );
    pLayout->addWidget( pTextAntialiasing );
    pLayout->addWidget( pSmoothPixmapTransform );
    pLayout->addWidget( pLosslessImageRendering );
    pLayout->addStretch( 10 );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSRenderToolBar::slotRefresh()
{
    pAntialiasing->setChecked( pSetting->getRenderAntialiasing() );
    pTextAntialiasing->setChecked( pSetting->getRenderTextAntialiasing() );
    pSmoothPixmapTransform->setChecked( pSetting->getRenderSmoothPixmapTransform() );
    pLosslessImageRendering->setChecked( pSetting->getRenderLosslessImageRendering() );
}

void LSRenderToolBar::slotRenderAntialiasing( Qt::CheckState t )
{
    pSetting->setRenderAntialiasing( t );
}

void LSRenderToolBar::slotRenderTextAntialiasing( Qt::CheckState t )
{
    pSetting->setRenderTextAntialiasing( t );
}

void LSRenderToolBar::slotRenderSmoothPixmapTransform( Qt::CheckState t )
{
    pSetting->setRenderSmoothPixmapTransform( t );
}

void LSRenderToolBar::slotRenderLosslessImageRendering( Qt::CheckState t )
{
    pSetting->setRenderLosslessImageRendering( t );
}


/****************************************************************
 * LSRenderPanel
 ****************************************************************/
LSRenderPanel::LSRenderPanel( QWidget *p )
    : QWidget( p )
{
    setObjectName( "LSRenderPanel" );
    setWindowTitle( tr("Render") );

    pSetting = (LSRender*)g_SSettings->getSetting( "LSRender" ); Q_ASSERT( pSetting );

    // nRenderHint
    pAntialiasing = new QCheckBox( this );
    pAntialiasing->setTristate( false );
    pAntialiasing->setToolTip( tr("Indicates that the engine should antialias edges of primitives if possible.") );
    pAntialiasing->setChecked( pSetting->getRenderAntialiasing() );
    connect( pAntialiasing, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotRenderAntialiasing(Qt::CheckState)) );


    pTextAntialiasing = new QCheckBox( this );
    pTextAntialiasing->setTristate( false );
    pTextAntialiasing->setToolTip( tr("Indicates that the engine should antialias text if possible.") );
    pTextAntialiasing->setChecked( pSetting->getRenderTextAntialiasing() );
    connect( pTextAntialiasing, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotRenderTextAntialiasing(Qt::CheckState)) );

    pSmoothPixmapTransform = new QCheckBox( this );
    pSmoothPixmapTransform->setTristate( false );
    pSmoothPixmapTransform->setToolTip( tr("Indicates that the engine should use a smooth pixmap\ntransformation algorithm (such as bilinear) rather than nearest neighbor.") );
    pSmoothPixmapTransform->setChecked( pSetting->getRenderSmoothPixmapTransform() );
    connect( pSmoothPixmapTransform, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotRenderSmoothPixmapTransform(Qt::CheckState)) );

    pLosslessImageRendering = new QCheckBox( this );
    pLosslessImageRendering->setTristate( false );
    pLosslessImageRendering->setToolTip( tr("Encode images using a lossless compression algorithm instead of lossy JPEG compression.") );
    pLosslessImageRendering->setChecked( pSetting->getRenderLosslessImageRendering() );
    connect( pLosslessImageRendering, SIGNAL(checkStateChanged(Qt::CheckState)), SLOT(slotRenderLosslessImageRendering(Qt::CheckState)) );

    QHBoxLayout *pLayout = new QHBoxLayout( this );
    {
        QGroupBox *pGroupBox = new QGroupBox( tr("Render Hint") );
        QFormLayout *pForm = new QFormLayout();
        pGroupBox->setLayout( pForm );
        pForm->addRow( tr("Antialiasing"), pAntialiasing );
        pForm->addRow( tr("TextAntialiasing"), pTextAntialiasing );
        pForm->addRow( tr("SmoothPixmapTransform"), pSmoothPixmapTransform );
        pForm->addRow( tr("LosslessImageRendering"), pLosslessImageRendering );
        pLayout->addWidget( pGroupBox, 10 );
    }
    pLayout->addStretch( 10 );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSRenderPanel::slotRefresh()
{
    pAntialiasing->setChecked( pSetting->getRenderAntialiasing() );
    pTextAntialiasing->setChecked( pSetting->getRenderTextAntialiasing() );
    pSmoothPixmapTransform->setChecked( pSetting->getRenderSmoothPixmapTransform() );
    pLosslessImageRendering->setChecked( pSetting->getRenderLosslessImageRendering() );
}

void LSRenderPanel::slotRenderAntialiasing( Qt::CheckState t )
{
    pSetting->setRenderAntialiasing( t );
}

void LSRenderPanel::slotRenderTextAntialiasing( Qt::CheckState t )
{
    pSetting->setRenderTextAntialiasing( t );
}

void LSRenderPanel::slotRenderSmoothPixmapTransform( Qt::CheckState t )
{
    pSetting->setRenderSmoothPixmapTransform( t );
}

void LSRenderPanel::slotRenderLosslessImageRendering( Qt::CheckState t )
{
    pSetting->setRenderLosslessImageRendering( t );
}


