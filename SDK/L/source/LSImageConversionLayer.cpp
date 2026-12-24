/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "LSImageConversionLayer.h"

#include "SSettings.h"

/****************************************************************
 * LSImageConversionLayer
 ****************************************************************/
LSImageConversionLayer::LSImageConversionLayer()
{
}

void LSImageConversionLayer::setImageColorMode( Qt::ImageConversionFlag t )
{
    if ( t == nColorMode ) return;
    nColorMode = t;
    emit signalChanged();
}

void LSImageConversionLayer::setImageAlphaDither( Qt::ImageConversionFlag t )
{
    if ( t == nAlphaDither ) return;
    nAlphaDither = t;
    emit signalChanged();
}

void LSImageConversionLayer::setImageDither( Qt::ImageConversionFlag t )
{
    if ( t == nDither ) return;
    nDither = t;
    emit signalChanged();
}

void LSImageConversionLayer::setImageDitherMode( Qt::ImageConversionFlag t )
{
    if ( t == nDitherMode ) return;
    nDitherMode = t;
    emit signalChanged();
}

void LSImageConversionLayer::setSelected( Qt::ImageConversionFlag nColorMode, Qt::ImageConversionFlag nAlphaDither, Qt::ImageConversionFlag nDither, Qt::ImageConversionFlag nDitherMode )
{
    this->nColorMode    = nColorMode;
    this->nAlphaDither  = nAlphaDither;
    this->nDither       = nDither;
    this->nDitherMode   = nDitherMode;
    emit signalSync();
}

QWidget *LSImageConversionLayer::getToolBar( QWidget *pParent )
{
    return new LSImageConversionLayerWidget( pParent, Qt::Horizontal );
}

QWidget *LSImageConversionLayer::getPanel( QWidget *pParent )
{
    return new LSImageConversionLayerWidget( pParent, Qt::Vertical );
}

void LSImageConversionLayer::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Image"), getPanelDialog( nullptr ) );
    dialog.exec();
}

void LSImageConversionLayer::doSave( QDomDocument *pdomDoc, QDomElement *pdomElem )
{
    QDomElement domElem = pdomDoc->createElement( "LSImageConversionLayer" );

    domElem.setAttribute( "ColorMode", nColorMode );
    domElem.setAttribute( "AlphaDither", nAlphaDither );
    domElem.setAttribute( "Dither", nDither );
    domElem.setAttribute( "DitherMode", nDitherMode );

    pdomElem->appendChild( domElem );
}

void LSImageConversionLayer::doLoad( QDomElement *pdomElem )
{
    nColorMode      = Qt::ImageConversionFlag(pdomElem->attribute( "ColorMode", QString::number( int(nColorMode) ) ).toInt());
    nAlphaDither    = Qt::ImageConversionFlag(pdomElem->attribute( "AlphaDither", QString::number( int(nAlphaDither) ) ).toInt());
    nDither         = Qt::ImageConversionFlag(pdomElem->attribute( "Dither", QString::number( int(nDither) ) ).toInt());
    nDitherMode     = Qt::ImageConversionFlag(pdomElem->attribute( "DitherMode", QString::number( int(nDitherMode) ) ).toInt());
}

/****************************************************************
 * LSImageConversionLayerWidget
 ****************************************************************/
LSImageConversionLayerWidget::LSImageConversionLayerWidget( QWidget *p, Qt::Orientation n )
    : QWidget( p )
{
    setObjectName( "LSImageConversionLayerWidget" );
    setWindowTitle( tr("Image") );

    pSetting = (LSImageConversionLayer*)g_SSettings->getSetting( "LSImageConversionLayer" ); Q_ASSERT( pSetting );

    // nImageConversion
    pColorMode = new QComboBox( this );
    pColorMode->addItem( "AutoColor", Qt::AutoColor );
    pColorMode->addItem( "ColorOnly", Qt::ColorOnly );
    pColorMode->addItem( "MonoOnly", Qt::MonoOnly );
    pColorMode->setToolTip( tr("Color/Mono preference.") );
    pColorMode->setCurrentIndex( pColorMode->findData( pSetting->getImageColorMode() ) );
    connect( pColorMode, SIGNAL(currentIndexChanged(int)), SLOT(slotImageColorMode(int)) );

    pDither = new QComboBox( this );
    pDither->addItem( "DiffuseDither", Qt::DiffuseDither );
    pDither->addItem( "OrderedDither", Qt::OrderedDither );
    pDither->addItem( "ThresholdDither", Qt::ThresholdDither );
    pDither->setToolTip( tr("Dither mode preference.") );
    pDither->setCurrentIndex( pDither->findData( pSetting->getImageDither() ) );
    connect( pDither, SIGNAL(currentIndexChanged(int)), SLOT(slotImageDither(int)) );

    pAlphaDither = new QComboBox( this );
    pAlphaDither->addItem( "ThresholdAlphaDither", Qt::ThresholdAlphaDither );
    pAlphaDither->addItem( "OrderedAlphaDither", Qt::OrderedAlphaDither );
    pAlphaDither->addItem( "DiffuseAlphaDither", Qt::DiffuseAlphaDither );
    pAlphaDither->setToolTip( tr("Dither mode preference for 1-bit alpha masks.") );
    pAlphaDither->setCurrentIndex( pAlphaDither->findData( pSetting->getImageAlphaDither() ) );
    connect( pAlphaDither, SIGNAL(currentIndexChanged(int)), SLOT(slotImageAlphaDither(int)) );

    pDitherMode = new QComboBox( this );
    pDitherMode->addItem( "AutoDither", Qt::AutoDither );
    pDitherMode->addItem( "PreferDither", Qt::PreferDither );
    pDitherMode->addItem( "AvoidDither", Qt::AvoidDither );
    pDitherMode->addItem( "NoOpaqueDetection", Qt::DiffuseAlphaDither );
    pDitherMode->setToolTip( tr("Color matching versus dithering preference.") );
    pDitherMode->setCurrentIndex( pDitherMode->findData( pSetting->getImageDitherMode() ) );
    connect( pDitherMode, SIGNAL(currentIndexChanged(int)), SLOT(slotImageDitherMode(int)) );

    if ( n == Qt::Horizontal )
    {
        QHBoxLayout *pLayout = new QHBoxLayout( this );
        pLayout->addWidget( pColorMode );
        pLayout->addWidget( pDither );
        pLayout->addWidget( pAlphaDither );
        pLayout->addWidget( pDitherMode );
        pLayout->addStretch( 10 );
    }
    else
    {
        QHBoxLayout *pLayout = new QHBoxLayout( this );
        {
            QGroupBox *pGroupBox = new QGroupBox( tr("Image Conversion") );
            QFormLayout *pForm = new QFormLayout();
            pGroupBox->setLayout( pForm );
            pForm->addRow( tr("ColorMono"), pColorMode );
            pForm->addRow( tr("Dither"), pDither );
            pForm->addRow( tr("DitherMask"), pAlphaDither );
            pForm->addRow( tr("ColorMatching"), pDitherMode );
            pLayout->addWidget( pGroupBox );
        }
        pLayout->addStretch( 10 );
    }

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSImageConversionLayerWidget::slotRefresh()
{
    pColorMode->setCurrentIndex( pColorMode->findData( pSetting->getImageColorMode() ) );
    pDither->setCurrentIndex( pDither->findData( pSetting->getImageDither() ) );
    pAlphaDither->setCurrentIndex( pAlphaDither->findData( pSetting->getImageAlphaDither() ) );
    pDitherMode->setCurrentIndex( pDitherMode->findData( pSetting->getImageDitherMode() ) );
}

void LSImageConversionLayerWidget::slotImageColorMode( int )
{
    pSetting->setImageColorMode( Qt::ImageConversionFlag(pColorMode->currentData().toInt()) );
}

void LSImageConversionLayerWidget::slotImageAlphaDither( int )
{
    pSetting->setImageAlphaDither( Qt::ImageConversionFlag(pAlphaDither->currentData().toInt()) );
}

void LSImageConversionLayerWidget::slotImageDither( int )
{
    pSetting->setImageDither( Qt::ImageConversionFlag(pDither->currentData().toInt()) );
}

void LSImageConversionLayerWidget::slotImageDitherMode( int )
{
    pSetting->setImageDitherMode( Qt::ImageConversionFlag(pDitherMode->currentData().toInt()) );
}


