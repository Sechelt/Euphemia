/*
 * Copyright (c) 2020-2027, Peter Harvey <pharvey@codebydesign.com>
 * License: GPLv3 or Commercial. 
 *
 * This file is part of the Blue codebase.
 * [placeholder]
 *
 */

#include "LibInfo.h"
#include "LSImage.h"

#include "SSettings.h"

/****************************************************************
 * LSImage
 ****************************************************************/
LSImage::LSImage()
{
}

void LSImage::setPixmap( const QPixmap &t )
{
    if ( t.toImage() == pixmap.toImage() ) return;
    pixmap = t;
    emit signalChanged();
}

void LSImage::setPlacement( W::WImagePlacements n )
{
    if ( n == nPlacement ) return;
    nPlacement = n;
    emit signalChanged();
}

void LSImage::setImageColorMode( Qt::ImageConversionFlag t )
{
    if ( t == nColorMode ) return;
    nColorMode = t;
    emit signalChanged();
}

void LSImage::setImageAlphaDither( Qt::ImageConversionFlag t )
{
    if ( t == nAlphaDither ) return;
    nAlphaDither = t;
    emit signalChanged();
}

void LSImage::setImageDither( Qt::ImageConversionFlag t )
{
    if ( t == nDither ) return;
    nDither = t;
    emit signalChanged();
}

void LSImage::setImageDitherMode( Qt::ImageConversionFlag t )
{
    if ( t == nDitherMode ) return;
    nDitherMode = t;
    emit signalChanged();
}

void LSImage::setSelected( const QPixmap &t, W::WImagePlacements n )
{
    if ( t.toImage() == pixmap.toImage() && n == nPlacement ) return;
    pixmap = t;
    nPlacement = n;
    emit signalSync();
}

void LSImage::setSelected( Qt::ImageConversionFlag nColorMode, Qt::ImageConversionFlag nAlphaDither, Qt::ImageConversionFlag nDither, Qt::ImageConversionFlag nDitherMode )
{
    this->nColorMode    = nColorMode;
    this->nAlphaDither  = nAlphaDither;
    this->nDither       = nDither;
    this->nDitherMode   = nDitherMode;
    emit signalSync();
}

QWidget *LSImage::getButton( QWidget *pParent )
{
    return new LSImageButton( pParent );
}

QWidget *LSImage::getToolBar( QWidget *pParent )
{
    return new LSImageToolBar( pParent );
}

QWidget *LSImage::getPanel( QWidget *pParent )
{
    return new LSImagePanel( pParent );
}

QWidget *LSImage::getSwatch( QWidget *pParent )
{
    return new LSImageSwatch( pParent );
}

QWidget *LSImage::getAdditionalPanels( QWidget *pParent )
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

void LSImage::doDialog( QWidget *pParent )
{
    SDialog dialog( pParent, metaObject()->className(), tr("Image"), getPanelDialog( nullptr ) );
    dialog.exec();
}

void LSImage::doSave( QDomDocument *pdomDoc, QDomElement *pdomElem )
{
    QDomElement domElem = pdomDoc->createElement( "LSImage" );

    domElem.setAttribute( "ColorMode", nColorMode );
    domElem.setAttribute( "AlphaDither", nAlphaDither );
    domElem.setAttribute( "Dither", nDither );
    domElem.setAttribute( "DitherMode", nDitherMode );

    ulong nBytesCompressed = 0;
    QString stringEncodedImage = CBDPersistUtility::getEncodedImage( pixmap.toImage(), &nBytesCompressed );
    domElem.setAttribute( "ImageSize", QString::number( nBytesCompressed ) );
    domElem.setAttribute( "ImageData", stringEncodedImage );

    pdomElem->appendChild( domElem );
}

void LSImage::doLoad( QDomElement *pdomElem )
{
    nColorMode      = Qt::ImageConversionFlag(pdomElem->attribute( "ColorMode", QString::number( int(nColorMode) ) ).toInt());
    nAlphaDither    = Qt::ImageConversionFlag(pdomElem->attribute( "AlphaDither", QString::number( int(nAlphaDither) ) ).toInt());
    nDither         = Qt::ImageConversionFlag(pdomElem->attribute( "Dither", QString::number( int(nDither) ) ).toInt());
    nDitherMode     = Qt::ImageConversionFlag(pdomElem->attribute( "DitherMode", QString::number( int(nDitherMode) ) ).toInt());

    ulong nBytesCompressed = pdomElem->attribute( "ImageSize", "0" ).toULong();
    if ( nBytesCompressed )
    { 
        QString stringAttribute = pdomElem->attribute( "ImageData" );
        if ( !stringAttribute.isEmpty() )
            pixmap = QPixmap::fromImage( CBDPersistUtility::getDecodedImage( stringAttribute, nBytesCompressed ) );
    }
}

/****************************************************************
 * DRSImageButton
 ****************************************************************/
LSImageButton::LSImageButton( QWidget *pParent )
    : QToolButton( pParent )
{
    setObjectName( "LSImageButton" );
    setWindowTitle( tr("Image Button") );

    pSetting = (LSImage*)g_SSettings->getSetting( "LSImage" ); Q_ASSERT( pSetting );

printf( "[PAH][%s][%s][%d] ToDo: change to L icon\n", __FILE__, __FUNCTION__, __LINE__ );
    setIcon( QPixmap( ":DR/Image" ) );
    setToolTip( tr("image") );
    setText( ":" );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
    connect( this, SIGNAL(clicked()), SLOT(slotClicked()) );
}

void LSImageButton::slotRefresh()
{
    // leave icon as default
}

void LSImageButton::slotClicked()
{
    QFileDialog fileDialog( nullptr );
    fileDialog.setAcceptMode( QFileDialog::AcceptOpen );
    fileDialog.setNameFilter("Bitmap files (*.png *.xpm *.jpg)");
    fileDialog.setWindowTitle(tr("Select Bitmap..."));

    if ( fileDialog.exec() != QDialog::Accepted ) return;

    QString stringFileName = fileDialog.selectedFiles().constFirst();
    QPixmap pixmap;
    bool b = pixmap.load( stringFileName );
    if ( !b ) 
    {
        QMessageBox::warning( this, tr("Image Load..."), tr("Failed to load the image file.") );
        return;
    }

    pSetting->setPixmap( pixmap );
}

/****************************************************************
 * LSImageToolBar
 ****************************************************************/
LSImageToolBar::LSImageToolBar( QWidget *pParent )
    : QWidget( pParent )
{
    setObjectName( "LSImageToolBar" );
    setWindowTitle( tr("Image") );

    pSetting = (LSImage*)g_SSettings->getSetting( "LSImage" ); Q_ASSERT( pSetting );

    QHBoxLayout *pLayout = new QHBoxLayout( this );

    pImageButton = new LSImageButton( this ); // will catch its own click event
    pLayout->addWidget( pImageButton );

    pPlacement = new QComboBox( this );
    pPlacement->addItem( "Normal", (int)W::WImagePlacementNormal );
    pPlacement->addItem( "Tiled", (int)W::WImagePlacementTiled );
    pPlacement->addItem( "Scaled", (int)W::WImagePlacementScaled );
    WSetComboBox( pPlacement, pSetting->getPlacement() );
    pLayout->addWidget( pPlacement );

    {
        // button to invoke dialog + panelmax
        pMore = new QToolButton( this );
        pMore->setText( ":" );
        pMore->setToolTip( tr("more") );
        connect( pMore, SIGNAL(clicked()), SLOT(slotMore()) );

        // add popup arrow to invoke panel as a popup window
/*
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
*/
        pLayout->addWidget( pMore );
    }

    pLayout->addStretch( 10 );

    connect( pPlacement, SIGNAL(currentIndexChanged(int)), SLOT(slotChangedPlacement(int)) );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSImageToolBar::slotRefresh()
{
    WSetComboBox( pPlacement, pSetting->getPlacement() );
}

void LSImageToolBar::slotChangedPlacement( int nIndex )
{
    pSetting->setPlacement( W::WImagePlacements(pPlacement->itemData( nIndex ).toInt()) );
}

void LSImageToolBar::slotMore()
{
    pSetting->doDialog( this );
}

/****************************************************************
 * LSImagePanel
 ****************************************************************/
LSImagePanel::LSImagePanel( QWidget *p )
    : QWidget( p )
{
    setObjectName( "LSImagePanel" );
    setWindowTitle( tr("Image") );

    pSetting = (LSImage*)g_SSettings->getSetting( "LSImage" ); Q_ASSERT( pSetting );

    QVBoxLayout *pLayoutTop = new QVBoxLayout( this );

    // image
    {
        QHBoxLayout *pLayout = new QHBoxLayout();
        pImageButton = new LSImageButton( this ); // will catch its own click event
        pLayout->addWidget( pImageButton );

        pPlacement = new QComboBox( this );
        pPlacement->addItem( "Normal", (int)W::WImagePlacementNormal );
        pPlacement->addItem( "Tiled", (int)W::WImagePlacementTiled );
        pPlacement->addItem( "Scaled", (int)W::WImagePlacementScaled );
        WSetComboBox( pPlacement, pSetting->getPlacement() );
        connect( pPlacement, SIGNAL(currentIndexChanged(int)), SLOT(slotChangedPlacement(int)) );
        pLayout->addWidget( pPlacement );

        pLayoutTop->addLayout( pLayout );

        pLayoutTop->addWidget( new LSImageSwatch( this ), 20 );
    }

    // nImageConversion
    {
        QGroupBox *pGroupBox = new QGroupBox( tr("Image Conversion") );
        QFormLayout *pForm = new QFormLayout();
        pGroupBox->setLayout( pForm );

        pColorMode = new QComboBox( this );
        pColorMode->addItem( "AutoColor", Qt::AutoColor );
        pColorMode->addItem( "ColorOnly", Qt::ColorOnly );
        pColorMode->addItem( "MonoOnly", Qt::MonoOnly );
        pColorMode->setToolTip( tr("Color/Mono preference.") );
        pColorMode->setCurrentIndex( pColorMode->findData( pSetting->getImageColorMode() ) );
        connect( pColorMode, SIGNAL(currentIndexChanged(int)), SLOT(slotImageColorMode(int)) );
        pForm->addRow( tr("ColorMono"), pColorMode );

        pDither = new QComboBox( this );
        pDither->addItem( "DiffuseDither", Qt::DiffuseDither );
        pDither->addItem( "OrderedDither", Qt::OrderedDither );
        pDither->addItem( "ThresholdDither", Qt::ThresholdDither );
        pDither->setToolTip( tr("Dither mode preference.") );
        pDither->setCurrentIndex( pDither->findData( pSetting->getImageDither() ) );
        connect( pDither, SIGNAL(currentIndexChanged(int)), SLOT(slotImageDither(int)) );
        pForm->addRow( tr("Dither"), pDither );

        pAlphaDither = new QComboBox( this );
        pAlphaDither->addItem( "ThresholdAlphaDither", Qt::ThresholdAlphaDither );
        pAlphaDither->addItem( "OrderedAlphaDither", Qt::OrderedAlphaDither );
        pAlphaDither->addItem( "DiffuseAlphaDither", Qt::DiffuseAlphaDither );
        pAlphaDither->setToolTip( tr("Dither mode preference for 1-bit alpha masks.") );
        pAlphaDither->setCurrentIndex( pAlphaDither->findData( pSetting->getImageAlphaDither() ) );
        connect( pAlphaDither, SIGNAL(currentIndexChanged(int)), SLOT(slotImageAlphaDither(int)) );
        pForm->addRow( tr("DitherMask"), pAlphaDither );

        pDitherMode = new QComboBox( this );
        pDitherMode->addItem( "AutoDither", Qt::AutoDither );
        pDitherMode->addItem( "PreferDither", Qt::PreferDither );
        pDitherMode->addItem( "AvoidDither", Qt::AvoidDither );
        pDitherMode->addItem( "NoOpaqueDetection", Qt::DiffuseAlphaDither );
        pDitherMode->setToolTip( tr("Color matching versus dithering preference.") );
        pDitherMode->setCurrentIndex( pDitherMode->findData( pSetting->getImageDitherMode() ) );
        connect( pDitherMode, SIGNAL(currentIndexChanged(int)), SLOT(slotImageDitherMode(int)) );
        pForm->addRow( tr("ColorMatching"), pDitherMode );

        pLayoutTop->addWidget( pGroupBox );
    }
    pLayoutTop->addStretch( 10 );

    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSImagePanel::slotRefresh()
{
    WSetComboBox( pPlacement, pSetting->getPlacement() );
    pColorMode->setCurrentIndex( pColorMode->findData( pSetting->getImageColorMode() ) );
    pDither->setCurrentIndex( pDither->findData( pSetting->getImageDither() ) );
    pAlphaDither->setCurrentIndex( pAlphaDither->findData( pSetting->getImageAlphaDither() ) );
    pDitherMode->setCurrentIndex( pDitherMode->findData( pSetting->getImageDitherMode() ) );
}

void LSImagePanel::slotChangedPlacement( int nIndex )
{
    pSetting->setPlacement( W::WImagePlacements(pPlacement->itemData( nIndex ).toInt()) );
}

void LSImagePanel::slotImageColorMode( int )
{
    pSetting->setImageColorMode( Qt::ImageConversionFlag(pColorMode->currentData().toInt()) );
}

void LSImagePanel::slotImageAlphaDither( int )
{
    pSetting->setImageAlphaDither( Qt::ImageConversionFlag(pAlphaDither->currentData().toInt()) );
}

void LSImagePanel::slotImageDither( int )
{
    pSetting->setImageDither( Qt::ImageConversionFlag(pDither->currentData().toInt()) );
}

void LSImagePanel::slotImageDitherMode( int )
{
    pSetting->setImageDitherMode( Qt::ImageConversionFlag(pDitherMode->currentData().toInt()) );
}

/****************************************************************
 * LSImageSwatch
 ****************************************************************/
LSImageSwatch::LSImageSwatch( QWidget *pParent )
    : QWidget( pParent )
{
    pSetting = (LSImage*)g_SSettings->getSetting( "LSImage" ); Q_ASSERT( pSetting );

    pixmap = pSetting->getPixmap();
    connect( pSetting, SIGNAL(signalChanged()), SLOT(slotRefresh()) );
    connect( pSetting, SIGNAL(signalSync()), SLOT(slotRefresh()) );
}

void LSImageSwatch::slotRefresh()
{
    pixmap = pSetting->getPixmap();
    update();
}

void LSImageSwatch::paintEvent( QPaintEvent *pEvent )
{
    Q_UNUSED(pEvent);

    QPainter painter(this);
    painter.drawPixmap( 0, 0, pixmap.scaled( size(), Qt::KeepAspectRatio ) );
}

QSize LSImageSwatch::sizeHint() const
{
    return QSize( 48, 48 );
}



